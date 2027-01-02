#!/usr/bin/env python3
"""Check collection primitive rejection diagnostics and admitted calls."""

from __future__ import annotations

import os
import argparse
import re
import subprocess
from concurrent.futures import ThreadPoolExecutor, as_completed

PRIMITIVES = {
    "comp": {
        "diagnostic_anchor": "cljonic::comp:",
        "diagnostic_cases": {
            "throwing-copy": (
                "struct Function { Function() noexcept = default; Function(const Function&) noexcept(false) {} "
                "int operator()(int value) const noexcept { return value; } }; "
                "(void)cljonic::core::comp(Function{});",
                "nothrow copy constructible",
            ),
            "throwing-invocation": (
                "(void)cljonic::core::comp([](int value) { return value; })(1);",
                "noexcept-invocable",
            ),
            "incompatible-chain": (
                "(void)cljonic::core::comp([](std::string) noexcept { return 1; }, "
                "[](int value) noexcept { return value; })(1);",
                "composed call chain must be compatible",
            ),
        },
        "pass_cases": {
            "source-only-vector": "(void)cljonic::core::drop_last(cljonic::core::vector(1, 2));",
            "identity": "(void)cljonic::core::comp()(42);",
            "one": "(void)cljonic::core::comp([](int value) noexcept { return value + 1; })(5);",
            "two": "(void)cljonic::core::comp([](int value) noexcept { return value + 1; }, "
            "[](int value) noexcept { return value + 1; })(5);",
            "three": "(void)cljonic::core::comp([](int value) noexcept { return value + 1; }, "
            "[](int value) noexcept { return value + 1; }, "
            "[](int value) noexcept { return value + 1; })(5);",
        },
    },
    "take_while": {
        "diagnostic_anchor": "cljonic::take_while:",
        "diagnostic_cases": {
            "scalar": ("(void)cljonic::core::take_while([](int) noexcept { return true; }, 42);", "one cljonic source"),
            "array": ("(void)cljonic::core::take_while([](int) noexcept { return true; }, std::array<int, 2>{});", "one cljonic source"),
            "map-entry": ("(void)cljonic::core::take_while([](auto) noexcept { return true; }, cljonic::core::map_entry(1, 2));", "one cljonic source"),
            "throwing": ("(void)cljonic::core::take_while([](int) { return true; }, cljonic::core::vector(1));", "without throwing"),
            "throwing-copy": (
                "struct Predicate { Predicate() = default; Predicate(const Predicate&) noexcept(false) {} "
                "bool operator()(int) const noexcept { return true; } }; "
                "(void)cljonic::core::take_while(Predicate{}, cljonic::core::vector(1));",
                "without throwing",
            ),
            "not-bool": ("(void)cljonic::core::take_while([](int n) noexcept { return n; }, cljonic::core::vector(1));", "exactly bool"),
            "narrowing": ("(void)cljonic::core::take_while([](short) noexcept { return true; }, cljonic::core::vector(1L));", "safe"),
            "missing": ("(void)cljonic::core::take_while();", "a predicate and one cljonic source"),
            "extra": ("(void)cljonic::core::take_while([](int) noexcept { return true; }, cljonic::core::vector(1), cljonic::core::vector(2));", "one cljonic source"),
        },
        "pass_cases": {
            "vector": "(void)cljonic::core::take_while([](int) noexcept { return true; }, cljonic::core::vector(1, 2));",
            "captured": "(void)cljonic::core::take_while([limit = 3](int n) noexcept { return n < limit; }, cljonic::core::range(0, 4));",
            "nested": "const auto p = cljonic::core::take_while([](int n) noexcept { return n < 3; }, cljonic::core::repeat(2)); (void)cljonic::core::take_while([](auto) noexcept { return true; }, p);",
        },
    },
    "drop": {
        "diagnostic_anchor": "cljonic::drop:",
        "diagnostic_cases": {
            "scalar-source": ("(void)cljonic::core::drop(2, 42);", "exactly one cljonic source"),
            "map-entry-source": ("(void)cljonic::core::drop(2, cljonic::core::map_entry(1, 2));", "exactly one cljonic source"),
            "external-range": ("int values[]{1, 2}; (void)cljonic::core::drop(2, values);", "exactly one cljonic source"),
            "standard-array": ("(void)cljonic::core::drop(2, std::array<int, 2>{1, 2});", "exactly one cljonic source"),
            "standard-view": ("(void)cljonic::core::drop(2, std::ranges::iota_view{0, 3});", "exactly one cljonic source"),
            "bool-count": ("(void)cljonic::core::drop(true, cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "char-count": ("(void)cljonic::core::drop('a', cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "signed-char-count": ("(void)cljonic::core::drop(static_cast<signed char>(2), cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "unsigned-char-count": ("(void)cljonic::core::drop(static_cast<unsigned char>(2), cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "wide-char-count": ("(void)cljonic::core::drop(L'a', cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "utf8-char-count": ("(void)cljonic::core::drop(u8'a', cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "utf16-char-count": ("(void)cljonic::core::drop(u'a', cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "utf32-char-count": ("(void)cljonic::core::drop(U'a', cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "float-count": ("(void)cljonic::core::drop(1.5, cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "enum-count": ("enum Count { two = 2 }; (void)cljonic::core::drop(two, cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "converted-count": ("struct Count { operator int() const noexcept { return 2; } }; (void)cljonic::core::drop(Count{}, cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "missing-source": ("(void)cljonic::core::drop(2);", "exactly two arguments"),
            "missing-count": ("(void)cljonic::core::drop();", "exactly two arguments"),
            "extra-source": ("(void)cljonic::core::drop(2, cljonic::core::vector(1), cljonic::core::vector(2));", "exactly two arguments"),
            "swapped-arguments": ("(void)cljonic::core::drop(cljonic::core::vector(1, 2), 2);", "non-boolean, non-character integer"),
        },
        "pass_cases": {
            "vector": "(void)cljonic::core::drop(1, cljonic::core::vector(1, 2));",
            "map": "(void)cljonic::core::drop(1, cljonic::core::hash_map(1, 2));",
            "set": "(void)cljonic::core::drop(1, cljonic::core::hash_set(1, 2));",
            "queue": "(void)cljonic::core::drop(1, cljonic::core::queue(1, 2));",
            "string": '(void)cljonic::core::drop(1, cljonic::core::string<4>("ab"));',
            "range": "(void)cljonic::core::drop(1, cljonic::core::range(0, 3));",
            "repeat": "(void)cljonic::core::drop(1, cljonic::core::repeat(3, 7));",
            "cycle": "(void)cljonic::core::drop(1, cljonic::core::cycle(cljonic::core::vector(1, 2)));",
            "iterate": "(void)cljonic::core::drop(1, cljonic::core::iterate([](int value) noexcept { return value + 1; }, 0));",
            "repeatedly": "(void)cljonic::core::drop(1, cljonic::core::repeatedly(3, []() noexcept { return 7; }));",
            "negative-count": "(void)cljonic::core::drop(-2, cljonic::core::vector(1, 2));",
            "unsigned-count": "(void)cljonic::core::drop(std::size_t{2}, cljonic::core::vector(1, 2));",
            "zero-capacity": "(void)cljonic::core::drop(1, cljonic::Vector<int, 0>{});",
        },
    },
    "drop_last": {
        "diagnostic_anchor": "cljonic::drop_last:",
        "diagnostic_cases": {
            "scalar-source": ("(void)cljonic::core::drop_last(2, 42);", "exactly one cljonic source"),
            "map-entry-source": ("(void)cljonic::core::drop_last(2, cljonic::core::map_entry(1, 2));", "exactly one cljonic source"),
            "external-range": ("int values[]{1, 2}; (void)cljonic::core::drop_last(2, values);", "exactly one cljonic source"),
            "standard-array": ("(void)cljonic::core::drop_last(2, std::array<int, 2>{1, 2});", "exactly one cljonic source"),
            "standard-view": ("(void)cljonic::core::drop_last(2, std::ranges::iota_view{0, 3});", "exactly one cljonic source"),
            "bool-count": ("(void)cljonic::core::drop_last(true, cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "char-count": ("(void)cljonic::core::drop_last('a', cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "signed-char-count": ("(void)cljonic::core::drop_last(static_cast<signed char>(2), cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "unsigned-char-count": ("(void)cljonic::core::drop_last(static_cast<unsigned char>(2), cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "float-count": ("(void)cljonic::core::drop_last(1.5, cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "enum-count": ("enum Count { two = 2 }; (void)cljonic::core::drop_last(two, cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "converted-count": ("struct Count { operator int() const noexcept { return 2; } }; (void)cljonic::core::drop_last(Count{}, cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "missing-source": ("(void)cljonic::core::drop_last(2);", "expected exactly one cljonic source"),
            "missing-count": ("(void)cljonic::core::drop_last();", "expected (count, source) or exactly one source"),
            "extra-source": ("(void)cljonic::core::drop_last(2, cljonic::core::vector(1), cljonic::core::vector(2));", "expected (count, source) or exactly one source"),
            "swapped-arguments": ("(void)cljonic::core::drop_last(cljonic::core::vector(1, 2), 2);", "non-boolean, non-character integer"),
        },
        "pass_cases": {
            "vector": "(void)cljonic::core::drop_last(1, cljonic::core::vector(1, 2));",
            "map": "(void)cljonic::core::drop_last(1, cljonic::core::hash_map(1, 2));",
            "set": "(void)cljonic::core::drop_last(1, cljonic::core::hash_set(1, 2));",
            "queue": "(void)cljonic::core::drop_last(1, cljonic::core::queue(1, 2));",
            "string": '(void)cljonic::core::drop_last(1, cljonic::core::string<4>("ab"));',
            "range": "(void)cljonic::core::drop_last(1, cljonic::core::range(0, 3));",
            "repeat": "(void)cljonic::core::drop_last(1, cljonic::core::repeat(3, 7));",
            "cycle": "(void)cljonic::core::drop_last(1, cljonic::core::cycle(cljonic::core::vector(1, 2)));",
            "iterate": "(void)cljonic::core::drop_last(1, cljonic::core::iterate([](int value) noexcept { return value + 1; }, 0));",
            "repeatedly": "(void)cljonic::core::drop_last(1, cljonic::core::repeatedly(3, []() noexcept { return 7; }));",
            "take-while": "(void)cljonic::core::drop_last(1, cljonic::core::take_while([](int) noexcept { return true; }, cljonic::core::vector(1, 2)));",
            "drop-while": "(void)cljonic::core::drop_last(1, cljonic::core::drop_while([](int) noexcept { return true; }, cljonic::core::vector(1, 2)));",
            "negative-count": "(void)cljonic::core::drop_last(-2, cljonic::core::vector(1, 2));",
            "unsigned-count": "(void)cljonic::core::drop_last(std::size_t{2}, cljonic::core::vector(1, 2));",
            "zero-capacity": "(void)cljonic::core::drop_last(1, cljonic::Vector<int, 0>{});",
        },
    },
    "butlast": {
        "diagnostic_anchor": "cljonic::butlast:",
        "diagnostic_cases": {
            "scalar-source": ("(void)cljonic::core::butlast(42);", "exactly one cljonic source"),
            "map-entry-source": ("(void)cljonic::core::butlast(cljonic::core::map_entry(1, 2));", "exactly one cljonic source"),
            "external-range": ("int values[]{1, 2}; (void)cljonic::core::butlast(values);", "exactly one cljonic source"),
            "missing-source": ("(void)cljonic::core::butlast();", "expected exactly one cljonic source"),
            "extra-source": ("(void)cljonic::core::butlast(cljonic::core::vector(1), cljonic::core::vector(2));", "expected exactly one cljonic source"),
        },
        "pass_cases": {
            "vector": "(void)cljonic::core::butlast(cljonic::core::vector(1, 2));",
            "map": "(void)cljonic::core::butlast(cljonic::core::hash_map(1, 2));",
            "set": "(void)cljonic::core::butlast(cljonic::core::hash_set(1, 2));",
            "queue": "(void)cljonic::core::butlast(cljonic::core::queue(1, 2));",
            "string": '(void)cljonic::core::butlast(cljonic::core::string<4>("ab"));',
            "range": "(void)cljonic::core::butlast(cljonic::core::range(0, 3));",
            "repeat": "(void)cljonic::core::butlast(cljonic::core::repeat(3, 7));",
        },
    },
    "take": {
        "diagnostic_anchor": "cljonic::take:",
        "diagnostic_cases": {
            "scalar-source": ("(void)cljonic::core::take(2, 42);", "exactly one cljonic source"),
            "map-entry-source": ("(void)cljonic::core::take(2, cljonic::core::map_entry(1, 2));", "exactly one cljonic source"),
            "external-range": ("int values[]{1, 2}; (void)cljonic::core::take(2, values);", "exactly one cljonic source"),
            "standard-array": ("(void)cljonic::core::take(2, std::array<int, 2>{1, 2});", "exactly one cljonic source"),
            "standard-view": ("(void)cljonic::core::take(2, std::ranges::iota_view{0, 3});", "exactly one cljonic source"),
            "bool-count": ("(void)cljonic::core::take(true, cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "char-count": ("(void)cljonic::core::take('a', cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "signed-char-count": ("(void)cljonic::core::take(static_cast<signed char>(2), cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "unsigned-char-count": ("(void)cljonic::core::take(static_cast<unsigned char>(2), cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "wide-char-count": ("(void)cljonic::core::take(L'a', cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "utf8-char-count": ("(void)cljonic::core::take(u8'a', cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "utf16-char-count": ("(void)cljonic::core::take(u'a', cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "utf32-char-count": ("(void)cljonic::core::take(U'a', cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "float-count": ("(void)cljonic::core::take(1.5, cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "enum-count": ("enum Count { two = 2 }; (void)cljonic::core::take(two, cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "converted-count": ("struct Count { operator int() const noexcept { return 2; } }; (void)cljonic::core::take(Count{}, cljonic::core::vector(1, 2));", "non-boolean, non-character integer"),
            "missing-source": ("(void)cljonic::core::take(2);", "exactly two arguments"),
            "missing-count": ("(void)cljonic::core::take();", "exactly two arguments"),
            "extra-source": ("(void)cljonic::core::take(2, cljonic::core::vector(1), cljonic::core::vector(2));", "exactly two arguments"),
            "swapped-arguments": ("(void)cljonic::core::take(cljonic::core::vector(1, 2), 2);", "non-boolean, non-character integer"),
        },
        "pass_cases": {
            "vector": "(void)cljonic::core::take(2, cljonic::core::vector(1, 2));",
            "map": "(void)cljonic::core::take(1, cljonic::core::hash_map(1, 2));",
            "set": "(void)cljonic::core::take(1, cljonic::core::hash_set(1, 2));",
            "queue": "(void)cljonic::core::take(1, cljonic::core::queue(1, 2));",
            "string": '(void)cljonic::core::take(1, cljonic::core::string<4>("ab"));',
            "range": "(void)cljonic::core::take(1, cljonic::core::range(0, 3));",
            "repeat": "(void)cljonic::core::take(1, cljonic::core::repeat(3, 7));",
            "cycle": "(void)cljonic::core::take(1, cljonic::core::cycle(cljonic::core::vector(1, 2)));",
            "iterate": "(void)cljonic::core::take(1, cljonic::core::iterate([](int value) noexcept { return value + 1; }, 0));",
            "repeatedly": "(void)cljonic::core::take(1, cljonic::core::repeatedly(3, []() noexcept { return 7; }));",
            "negative-count": "(void)cljonic::core::take(-2, cljonic::core::vector(1, 2));",
            "unsigned-count": "(void)cljonic::core::take(std::size_t{2}, cljonic::core::vector(1, 2));",
            "zero-capacity": "(void)cljonic::core::take(1, cljonic::Vector<int, 0>{});",
        },
    },
    "get": {
        "diagnostic_anchor": "cljonic::get:",
        "diagnostic_cases": {
            "unsupported-scalar": (
                "(void)cljonic::core::get(42, 0);",
                "the first argument must be a Map, Set, Vector, or String",
            ),
            "unsupported-queue": (
                "(void)cljonic::core::get(cljonic::Queue<int, 4>{}, 0);",
                "the first argument must be a Map, Set, Vector, or String",
            ),
            "unsupported-producer": (
                "(void)cljonic::core::get(cljonic::Range<int>{0, 5}, 0U);",
                "the first argument must be a Map, Set, Vector, or String",
            ),
            "unsupported-partition-producer": (
                "(void)cljonic::core::get(cljonic::core::partition(2, cljonic::core::vector(1, 2, 3)), 0U);",
                "the first argument must be a Map, Set, Vector, or String",
            ),
            "invalid-lookup-key": (
                "(void)cljonic::core::get(cljonic::Map<int, int, 4>{}, 1.5);",
                "the key must safely convert to the Map's key type or the Set's element type",
            ),
            "invalid-index": (
                "(void)cljonic::core::get(cljonic::Vector<int, 4>{}, 1.5);",
                "a Vector or String index must be a non-boolean, non-character integer type",
            ),
            "unsafe-fallback": (
                "(void)cljonic::core::get(cljonic::Vector<int, 4>{}, 0, 1.5);",
                "the fallback must safely convert to the collection's lookup result type",
            ),
        },
        "pass_cases": {
            "string-source": '(void)cljonic::core::into(cljonic::String<4>{}, cljonic::String<4>{"ab"});',
            "vector-char-source": "(void)cljonic::core::into(cljonic::String<4>{}, cljonic::Vector<char, 2>{'a', 'b'});",
            "vector-index": "(void)cljonic::core::get(cljonic::Vector<int, 4>{1, 2}, 0U);",
            "map-key": "(void)cljonic::core::get(cljonic::Map<int, long, 4>{}, short{1}, int{2});",
            "set-value": "(void)cljonic::core::get(cljonic::Set<int, 4>{1}, short{1});",
            "string-index": "(void)cljonic::core::get(cljonic::String<4>{\"ab\"}, 0U, 'x');",
        },
    },
    "count": {
        "diagnostic_anchor": "cljonic::count:",
        "diagnostic_cases": {
            "unsupported-scalar": (
                "(void)cljonic::core::count(42);",
                "expected a cljonic collection or producer",
            ),
        },
        "pass_cases": {
            "vector-collection": "(void)cljonic::core::count(cljonic::Vector<int, 4>{1, 2});",
            "range-producer": "(void)cljonic::core::count(cljonic::Range<int>{0, 5});",
        },
    },
    "peek": {
        "diagnostic_anchor": "cljonic::peek:",
        "diagnostic_cases": {
            "unsupported-scalar": (
                "(void)cljonic::core::peek(42);",
                "the first argument must be a Vector or Queue",
            ),
            "unsupported-set": (
                "(void)cljonic::core::peek(cljonic::Set<int, 4>{1});",
                "the first argument must be a Vector or Queue",
            ),
            "unsupported-producer": (
                "(void)cljonic::core::peek(cljonic::Range<int>{0, 5});",
                "the first argument must be a Vector or Queue",
            ),
        },
        "pass_cases": {
            "vector": "(void)cljonic::core::peek(cljonic::Vector<int, 4>{1, 2});",
            "queue": "(void)cljonic::core::peek(cljonic::Queue<int, 4>{1, 2});",
            "empty-vector": "(void)cljonic::core::peek(cljonic::Vector<int, 4>{});",
            "empty-queue": "(void)cljonic::core::peek(cljonic::Queue<int, 4>{});",
            "zero-capacity-vector": "(void)cljonic::core::peek(cljonic::Vector<int, 0>{});",
            "zero-capacity-queue": "(void)cljonic::core::peek(cljonic::Queue<int, 0>{});",
        },
    },
    "pop": {
        "diagnostic_anchor": "cljonic::pop:",
        "diagnostic_cases": {
            "unsupported-scalar": (
                "(void)cljonic::core::pop(42);",
                "the argument must be a Vector or Queue collection; scalar values, producers, and other collection "
                "types are not supported",
            ),
            "unsupported-set": (
                "(void)cljonic::core::pop(cljonic::Set<int, 4>{1});",
                "the argument must be a Vector or Queue collection; scalar values, producers, and other collection "
                "types are not supported",
            ),
            "unsupported-producer": (
                "(void)cljonic::core::pop(cljonic::Range<int>{0, 5});",
                "the argument must be a Vector or Queue collection; scalar values, producers, and other collection "
                "types are not supported",
            ),
        },
        "pass_cases": {
            "queue": "(void)cljonic::core::pop(cljonic::Queue<int, 4>{1, 2});",
        },
    },
    "rest": {
        "diagnostic_anchor": "cljonic::rest:",
        "diagnostic_cases": {
            "unsupported-scalar": (
                "(void)cljonic::core::rest(42);",
                "expected a cljonic collection or producer",
            ),
            "unsupported-map-entry": (
                "(void)cljonic::core::rest(cljonic::MapEntry<int, int>{1, 2});",
                "expected a cljonic collection or producer",
            ),
            "unsupported-external-range": (
                "int values[]{1, 2}; (void)cljonic::core::rest(values);",
                "expected a cljonic collection or producer",
            ),
        },
        "pass_cases": {
            "vector": "(void)cljonic::core::rest(cljonic::Vector<int, 4>{1, 2});",
            "map": "(void)cljonic::core::rest(cljonic::Map<int, int, 4>{cljonic::MapEntry{1, 2}});",
            "set": "(void)cljonic::core::rest(cljonic::Set<int, 4>{1, 2});",
            "queue": "(void)cljonic::core::rest(cljonic::Queue<int, 4>{1, 2});",
            "string": "(void)cljonic::core::rest(cljonic::String<4>{\"AB\"});",
            "empty-vector": "(void)cljonic::core::rest(cljonic::Vector<int, 4>{});",
            "zero-capacity-vector": "(void)cljonic::core::rest(cljonic::Vector<int, 0>{});",
            "range": "(void)cljonic::core::rest(cljonic::Range<int>{0, 5});",
            "repeat": "(void)cljonic::core::rest(cljonic::core::repeat(3, 7));",
            "cycle": "(void)cljonic::core::rest(cljonic::core::cycle(cljonic::Vector<int, 3>{1, 2, 3}));",
            "iterate": "(void)cljonic::core::rest(cljonic::core::iterate([](int value) noexcept { return value + 1; }, 0));",
            "repeatedly": "(void)cljonic::core::rest(cljonic::core::repeatedly(3, []() noexcept { return 7; }));",
        },
    },
    "seq": {
        "diagnostic_anchor": "cljonic::seq:",
        "diagnostic_cases": {
            "unsupported-scalar": (
                "(void)cljonic::core::seq(42);",
                "expected a cljonic collection or producer",
            ),
            "unsupported-map-entry": (
                "(void)cljonic::core::seq(cljonic::MapEntry<int, int>{1, 2});",
                "expected a cljonic collection or producer",
            ),
            "unsupported-external-range": (
                "int values[]{1, 2}; (void)cljonic::core::seq(values);",
                "expected a cljonic collection or producer",
            ),
        },
        "pass_cases": {
            "vector": "(void)cljonic::core::seq(cljonic::Vector<int, 4>{1, 2});",
            "map": "(void)cljonic::core::seq(cljonic::Map<int, int, 4>{cljonic::MapEntry{1, 2}});",
            "set": "(void)cljonic::core::seq(cljonic::Set<int, 4>{1, 2});",
            "queue": "(void)cljonic::core::seq(cljonic::Queue<int, 4>{1, 2});",
            "string": "(void)cljonic::core::seq(cljonic::String<4>{\"AB\"});",
            "empty-vector": "(void)cljonic::core::seq(cljonic::Vector<int, 4>{});",
            "zero-capacity-vector": "(void)cljonic::core::seq(cljonic::Vector<int, 0>{});",
            "range": "(void)cljonic::core::seq(cljonic::Range<int>{0, 5});",
            "repeat": "(void)cljonic::core::seq(cljonic::core::repeat(3, 7));",
            "cycle": "(void)cljonic::core::seq(cljonic::core::cycle(cljonic::Vector<int, 3>{1, 2, 3}));",
            "iterate": "(void)cljonic::core::seq(cljonic::core::iterate([](int value) noexcept { return value + 1; }, 0));",
            "repeatedly": "(void)cljonic::core::seq(cljonic::core::repeatedly(3, []() noexcept { return 7; }));",
        },
    },
    "has_next": {
        "diagnostic_anchor": "cljonic::has_next:",
        "diagnostic_cases": {
            "unsupported-scalar": (
                "(void)cljonic::core::has_next(42);",
                "expected a cljonic collection or producer",
            ),
            "unsupported-map-entry": (
                "(void)cljonic::core::has_next(cljonic::MapEntry<int, int>{1, 2});",
                "expected a cljonic collection or producer",
            ),
            "unsupported-external-range": (
                "int values[]{1, 2}; (void)cljonic::core::has_next(values);",
                "expected a cljonic collection or producer",
            ),
        },
        "pass_cases": {
            "vector": "(void)cljonic::core::has_next(cljonic::Vector<int, 4>{1, 2});",
            "map": "(void)cljonic::core::has_next(cljonic::Map<int, int, 4>{cljonic::MapEntry{1, 2}});",
            "set": "(void)cljonic::core::has_next(cljonic::Set<int, 4>{1, 2});",
            "queue": "(void)cljonic::core::has_next(cljonic::Queue<int, 4>{1, 2});",
            "string": "(void)cljonic::core::has_next(cljonic::String<4>{\"AB\"});",
            "empty-vector": "(void)cljonic::core::has_next(cljonic::Vector<int, 4>{});",
            "zero-capacity-vector": "(void)cljonic::core::has_next(cljonic::Vector<int, 0>{});",
            "range": "(void)cljonic::core::has_next(cljonic::Range<int>{0, 5});",
            "repeat": "(void)cljonic::core::has_next(cljonic::core::repeat(3, 7));",
            "cycle": "(void)cljonic::core::has_next(cljonic::core::cycle(cljonic::Vector<int, 3>{1, 2, 3}));",
            "iterate": "(void)cljonic::core::has_next(cljonic::core::iterate([](int value) noexcept { return value + 1; }, 0));",
            "repeatedly": "(void)cljonic::core::has_next(cljonic::core::repeatedly(3, []() noexcept { return 7; }));",
            "take-while": "(void)cljonic::core::has_next(cljonic::core::take_while([](int value) noexcept { return value < 3; }, cljonic::Vector<int, 3>{1, 2, 3}));",
            "drop-while": "(void)cljonic::core::has_next(cljonic::core::drop_while([](int value) noexcept { return value < 3; }, cljonic::Vector<int, 3>{1, 2, 3}));",
        },
    },
    "has_first": {
        "diagnostic_anchor": "cljonic::has_first:",
        "diagnostic_cases": {
            "unsupported-scalar": (
                "(void)cljonic::core::has_first(42);",
                "expected a cljonic collection, producer, MapEntry",
            ),
            "unsupported-external-range": (
                "int values[]{1, 2}; (void)cljonic::core::has_first(values);",
                "expected a cljonic collection, producer, MapEntry",
            ),
            "empty-tuple": (
                "(void)cljonic::core::has_first(std::tuple<>{});",
                "expected a cljonic collection, producer, MapEntry",
            ),
        },
        "pass_cases": {
            "vector": "(void)cljonic::core::has_first(cljonic::Vector<int, 4>{1, 2});",
            "empty-vector": "(void)cljonic::core::has_first(cljonic::Vector<int, 4>{});",
            "map": "(void)cljonic::core::has_first(cljonic::Map<int, int, 4>{cljonic::MapEntry{1, 2}});",
            "set": "(void)cljonic::core::has_first(cljonic::Set<int, 4>{1, 2});",
            "queue": "(void)cljonic::core::has_first(cljonic::Queue<int, 4>{1, 2});",
            "string": "(void)cljonic::core::has_first(cljonic::String<4>{\"AB\"});",
            "map-entry": "(void)cljonic::core::has_first(cljonic::MapEntry<int, int>{1, 2});",
            "range": "(void)cljonic::core::has_first(cljonic::Range<int>{0, 5});",
            "repeat": "(void)cljonic::core::has_first(cljonic::core::repeat(3, 7));",
            "cycle": "(void)cljonic::core::has_first(cljonic::core::cycle(cljonic::Vector<int, 3>{1, 2, 3}));",
            "iterate": "(void)cljonic::core::has_first(cljonic::core::iterate([](int value) noexcept { return value + 1; }, 0));",
            "repeatedly": "(void)cljonic::core::has_first(cljonic::core::repeatedly(3, []() noexcept { return 7; }));",
            "take-while": "(void)cljonic::core::has_first(cljonic::core::take_while([](int value) noexcept { return value < 3; }, cljonic::Vector<int, 3>{1, 2, 3}));",
            "drop-while": "(void)cljonic::core::has_first(cljonic::core::drop_while([](int value) noexcept { return value < 3; }, cljonic::Vector<int, 3>{1, 2, 3}));",
            "pair": "(void)cljonic::core::has_first(std::pair<int, long>{1, 2});",
            "tuple": "(void)cljonic::core::has_first(std::tuple<int, long>{1, 2});",
        },
    },
    "has_second": {
        "diagnostic_anchor": "cljonic::has_second:",
        "diagnostic_cases": {
            "unsupported-scalar": (
                "(void)cljonic::core::has_second(42);",
                "expected a cljonic collection, producer, MapEntry",
            ),
            "empty-tuple": (
                "(void)cljonic::core::has_second(std::tuple<>{});",
                "std::tuple with at least two admitted elements",
            ),
            "one-tuple": (
                "(void)cljonic::core::has_second(std::tuple<int>{1});",
                "std::tuple with at least two admitted elements",
            ),
        },
        "pass_cases": {
            "vector": "(void)cljonic::core::has_second(cljonic::Vector<int, 4>{1, 2});",
            "singleton": "(void)cljonic::core::has_second(cljonic::Vector<int, 4>{1});",
            "map-entry": "(void)cljonic::core::has_second(cljonic::MapEntry<int, int>{1, 2});",
            "pair": "(void)cljonic::core::has_second(std::pair<int, long>{1, 2});",
            "tuple": "(void)cljonic::core::has_second(std::tuple<int, long>{1, 2});",
            "range": "(void)cljonic::core::has_second(cljonic::Range<int>{0, 5});",
            "repeat": "(void)cljonic::core::has_second(cljonic::core::repeat(3, 7));",
        },
    },
    "has_rest": {
        "diagnostic_anchor": "cljonic::has_rest:",
        "diagnostic_cases": {
            "unsupported-scalar": (
                "(void)cljonic::core::has_rest(42);",
                "expected a cljonic collection or producer",
            ),
            "unsupported-map-entry": (
                "(void)cljonic::core::has_rest(cljonic::MapEntry<int, int>{1, 2});",
                "expected a cljonic collection or producer",
            ),
            "unsupported-external-range": (
                "int values[]{1, 2}; (void)cljonic::core::has_rest(values);",
                "expected a cljonic collection or producer",
            ),
        },
        "pass_cases": {
            "vector": "(void)cljonic::core::has_rest(cljonic::Vector<int, 4>{1, 2});",
            "map": "(void)cljonic::core::has_rest(cljonic::Map<int, int, 4>{cljonic::MapEntry{1, 2}});",
            "set": "(void)cljonic::core::has_rest(cljonic::Set<int, 4>{1, 2});",
            "queue": "(void)cljonic::core::has_rest(cljonic::Queue<int, 4>{1, 2});",
            "string": "(void)cljonic::core::has_rest(cljonic::String<4>{\"AB\"});",
            "range": "(void)cljonic::core::has_rest(cljonic::Range<int>{0, 5});",
            "repeat": "(void)cljonic::core::has_rest(cljonic::core::repeat(3, 7));",
            "cycle": "(void)cljonic::core::has_rest(cljonic::core::cycle(cljonic::Vector<int, 3>{1, 2, 3}));",
            "iterate": "(void)cljonic::core::has_rest(cljonic::core::iterate([](int value) noexcept { return value + 1; }, 0));",
            "repeatedly": "(void)cljonic::core::has_rest(cljonic::core::repeatedly(3, []() noexcept { return 7; }));",
        },
    },
    "is_empty": {
        "diagnostic_anchor": "cljonic::is_empty:",
        "diagnostic_cases": {
            "unsupported-scalar": (
                "(void)cljonic::core::is_empty(42);",
                "value must be a collection or producer",
            ),
            "unsupported-external-range": (
                "int values[]{1, 2}; (void)cljonic::core::is_empty(values);",
                "value must be a collection or producer",
            ),
            "unsupported-count-shaped-type": (
                "struct CountShaped { auto count() const noexcept -> std::size_t { return 0; } }; "
                "(void)cljonic::core::is_empty(CountShaped{});",
                "value must be a collection or producer",
            ),
            "unsupported-map-entry": (
                "(void)cljonic::core::is_empty(cljonic::MapEntry<int, int>{1, 2});",
                "value must be a collection or producer",
            ),
        },
        "pass_cases": {
            "vector-empty": "(void)cljonic::core::is_empty(cljonic::Vector<int, 4>{});",
            "map-empty": "(void)cljonic::core::is_empty(cljonic::Map<int, int, 4>{});",
            "set-empty": "(void)cljonic::core::is_empty(cljonic::Set<int, 4>{});",
            "queue-empty": "(void)cljonic::core::is_empty(cljonic::Queue<int, 4>{});",
            "string-empty": "(void)cljonic::core::is_empty(cljonic::String<4>{});",
            "empty-range-producer": "(void)cljonic::core::is_empty(cljonic::Range<int>{0, 0});",
            "nonempty-range-producer": "(void)cljonic::core::is_empty(cljonic::Range<int>{0, 5});",
            "repeat-producer": "(void)cljonic::core::is_empty(cljonic::Repeat{7});",
            "cycle-producer": "(void)cljonic::core::is_empty(cljonic::core::cycle(cljonic::Vector<int, 1>{1}));",
            "iterate-producer": (
                "(void)cljonic::core::is_empty(cljonic::core::iterate([](int value) noexcept { return value + 1; }, 0));"
            ),
            "repeatedly-producer": "(void)cljonic::core::is_empty(cljonic::core::repeatedly([]() noexcept { return 7; }));",
        },
    },
    "empty": {
        "diagnostic_anchor": "cljonic::empty:",
        "diagnostic_cases": {
            "unsupported-scalar": (
                "(void)cljonic::core::empty(42);",
                "expected a cljonic collection",
            ),
            "unsupported-producer": (
                "(void)cljonic::core::empty(cljonic::Range<int>{0, 5});",
                "expected a cljonic collection",
            ),
        },
        "pass_cases": {
            "vector": "(void)cljonic::core::empty(cljonic::Vector<int, 4>{});",
            "map": "(void)cljonic::core::empty(cljonic::Map<int, int, 4>{});",
            "set": "(void)cljonic::core::empty(cljonic::Set<int, 4>{});",
            "queue": "(void)cljonic::core::empty(cljonic::Queue<int, 4>{});",
            "string": "(void)cljonic::core::empty(cljonic::String<4>{});",
        },
    },
    "not_empty": {
        "diagnostic_anchor": "cljonic::not_empty:",
        "diagnostic_cases": {
            "unsupported-scalar": (
                "(void)cljonic::core::not_empty(42);",
                "expected a cljonic collection",
            ),
            "unsupported-producer": (
                "(void)cljonic::core::not_empty(cljonic::Range<int>{0, 5});",
                "expected a cljonic collection",
            ),
            "unsupported-repeat": (
                "(void)cljonic::core::not_empty(cljonic::Repeat{1});",
                "expected a cljonic collection",
            ),
            "unsupported-cycle": (
                "(void)cljonic::core::not_empty(cljonic::core::cycle(cljonic::Vector{1}));",
                "expected a cljonic collection",
            ),
            "unsupported-iterate": (
                "(void)cljonic::core::not_empty(cljonic::core::iterate([](int x) noexcept { return x; }, 0));",
                "expected a cljonic collection",
            ),
            "unsupported-repeatedly": (
                "(void)cljonic::core::not_empty(cljonic::core::repeatedly([]() noexcept { return 1; }));",
                "expected a cljonic collection",
            ),
            "unsupported-map-entry": (
                "(void)cljonic::core::not_empty(cljonic::MapEntry{1, 2});",
                "expected a cljonic collection",
            ),
            "unsupported-external-range": (
                "int values[]{1, 2}; (void)cljonic::core::not_empty(values);",
                "expected a cljonic collection",
            ),
            "unsupported-count-shaped-type": (
                "struct CountShaped { auto count() const noexcept -> std::size_t { return 0; } }; "
                "(void)cljonic::core::not_empty(CountShaped{});",
                "expected a cljonic collection",
            ),
        },
        "pass_cases": {
            "vector": "(void)cljonic::core::not_empty(cljonic::Vector{1, 2});",
            "map": "(void)cljonic::core::not_empty(cljonic::Map{cljonic::MapEntry{1, 2}});",
            "set": "(void)cljonic::core::not_empty(cljonic::Set{1, 2});",
            "queue": "(void)cljonic::core::not_empty(cljonic::Queue{1, 2});",
            "string": "(void)cljonic::core::not_empty(cljonic::String{\"ab\"});",
            "empty": "(void)cljonic::core::not_empty(cljonic::Vector<int, 4>{});",
            "zero-capacity": "(void)cljonic::core::not_empty(cljonic::Vector<int, 0>{});",
            "nested": "(void)cljonic::core::not_empty(cljonic::Vector{cljonic::Vector{1, 2}});",
        },
    },
    "find": {
        "diagnostic_anchor": "cljonic::find:",
        "diagnostic_cases": {
            "scalar-map": ("(void)cljonic::core::find(42, 1);", "the first argument must be a Map"),
            "wrong-key-domain": ("(void)cljonic::core::find(cljonic::Map<int, int, 2>{}, 1.5);", "key must safely convert"),
            "missing-arguments": ("(void)cljonic::core::find();", "expected exactly a Map and a key"),
            "extra-argument": ("(void)cljonic::core::find(cljonic::Map<int, int, 2>{}, 1, 2);", "expected exactly a Map and a key"),
            "set-map": ("(void)cljonic::core::find(cljonic::Set<int, 2>{}, 1);", "the first argument must be a Map"),
        },
        "pass_cases": {
            "present": "static_assert(cljonic::core::find(cljonic::Map<int, int, 2>{cljonic::MapEntry<int, int>{1, 2}}, 1) == cljonic::MapEntry<int, int>{1, 2});",
            "missing": "static_assert(cljonic::core::find(cljonic::Map<int, int, 2>{}, 1) == cljonic::MapEntry<int, int>{});",
            "safe-key-widening": "(void)cljonic::core::find(cljonic::Map<long, int, 2>{}, short{1});",
        },
    },
    "try_get": {
        "diagnostic_anchor": "cljonic::try_get:",
        "diagnostic_cases": {
            "unsupported-scalar": ("(void)cljonic::core::try_get(42, 0);", "first argument must be a Map, Set, Vector, or String"),
            "unsupported-queue": ("(void)cljonic::core::try_get(cljonic::Queue<int, 4>{}, 0);", "first argument must be a Map, Set, Vector, or String"),
            "invalid-index": ("(void)cljonic::core::try_get(cljonic::Vector<int, 4>{}, 1.5);", "index must be a non-boolean, non-character integer"),
            "invalid-key": ("(void)cljonic::core::try_get(cljonic::Map<int, int, 4>{}, 1.5);", "key must safely convert"),
            "missing-arguments": ("(void)cljonic::core::try_get();", "expected exactly a Lookup or Indexed collection and a key"),
            "extra-argument": ("(void)cljonic::core::try_get(cljonic::Vector<int, 4>{}, 0, 1);", "expected exactly a Lookup or Indexed collection and a key"),
        },
        "pass_cases": {
            "present-vector": "static_assert(cljonic::core::present(cljonic::core::try_get(cljonic::core::vector(10, 20), 1)));",
            "absent-vector": "static_assert(!cljonic::core::present(cljonic::core::try_get(cljonic::core::vector(10, 20), 9)));",
            "present-map": "static_assert(cljonic::core::present(cljonic::core::try_get(cljonic::core::hash_map(1, 100), 1)));",
        },
    },
    "try_get_in": {
        "diagnostic_anchor": "cljonic::try_get_in:",
        "diagnostic_cases": {
            "unsupported-root": ("(void)cljonic::core::try_get_in(42, cljonic::core::vector(0));", "root and every intermediate shape"),
            "scalar-path": ("(void)cljonic::core::try_get_in(cljonic::core::hash_map(1, 100), 0);", "path must be exactly one cljonic::Vector"),
            "missing-arguments": ("(void)cljonic::core::try_get_in();", "expected exactly a root"),
        },
        "pass_cases": {
            "present-map-path": "static_assert(cljonic::core::present(cljonic::core::try_get_in(cljonic::core::hash_map(1, cljonic::core::hash_map(2, 42)), cljonic::core::vector(1, 2))));",
            "absent-map-path": "static_assert(!cljonic::core::present(cljonic::core::try_get_in(cljonic::core::hash_map(1, cljonic::core::hash_map(2, 42)), cljonic::core::vector(1, 9))));",
            "present-vector-path": "static_assert(cljonic::core::present(cljonic::core::try_get_in(cljonic::core::vector(cljonic::core::vector(10, 20)), cljonic::core::vector(0, 1))));",
        },
    },
    "try_peek": {
        "diagnostic_anchor": "cljonic::try_peek:",
        "diagnostic_cases": {
            "unsupported-scalar": ("(void)cljonic::core::try_peek(42);", "try_peek"),
            "unsupported-queue": ("(void)cljonic::core::try_peek(cljonic::core::range(0, 3));", "try_peek"),
            "missing-argument": ("(void)cljonic::core::try_peek();", "exactly one Vector or Queue"),
            "extra-argument": ("(void)cljonic::core::try_peek(cljonic::core::vector(1), 2);", "exactly one Vector or Queue"),
        },
        "pass_cases": {
            "present-vector": "static_assert(cljonic::core::present(cljonic::core::try_peek(cljonic::core::vector(10, 20))));",
            "present-queue": "static_assert(cljonic::core::present(cljonic::core::try_peek(cljonic::core::queue(10, 20))));",
            "empty-vector": "static_assert(!cljonic::core::present(cljonic::core::try_peek(cljonic::Vector<int, 4>{})));",
        },
    },
    "try_first": {
        "diagnostic_anchor": "cljonic::try_first:",
        "diagnostic_cases": {
            "unsupported-scalar": ("(void)cljonic::core::try_first(42);", "collection, producer, or MapEntry"),
            "external-range": ("int values[]{1, 2}; (void)cljonic::core::try_first(values);", "collection, producer, or MapEntry"),
        },
        "pass_cases": {
            "vector": "static_assert(cljonic::core::deref(cljonic::core::try_first(cljonic::core::vector(10, 20))) == 10);",
            "empty": "static_assert(!cljonic::core::present(cljonic::core::try_first(cljonic::Vector<int, 2>{})));",
            "producer": "static_assert(cljonic::core::present(cljonic::core::try_first(cljonic::core::range(7, 9))));",
        },
    },
    "try_last": {
        "diagnostic_anchor": "cljonic::try_last:",
        "diagnostic_cases": {
            "unsupported-scalar": ("(void)cljonic::core::try_last(42);", "collection, producer, or MapEntry"),
        },
        "pass_cases": {
            "vector": "static_assert(cljonic::core::deref(cljonic::core::try_last(cljonic::core::vector(10, 20))) == 20);",
            "empty": "static_assert(!cljonic::core::present(cljonic::core::try_last(cljonic::Vector<int, 2>{})));",
        },
    },
    "try_ffirst": {
        "diagnostic_anchor": "cljonic::try_ffirst:",
        "diagnostic_cases": {
            "unsupported-scalar": ("(void)cljonic::core::try_ffirst(42);", "outer collection or producer"),
        },
        "pass_cases": {
            "nested": "static_assert(cljonic::core::deref(cljonic::core::try_ffirst(cljonic::core::vector(cljonic::core::vector(10, 20)))) == 10);",
            "empty": "static_assert(!cljonic::core::present(cljonic::core::try_ffirst(cljonic::Vector<cljonic::Vector<int, 2>, 2>{})));",
        },
    },
    "try_fnext": {
        "diagnostic_anchor": "cljonic::try_fnext:",
        "diagnostic_cases": {
            "unsupported-scalar": ("(void)cljonic::core::try_fnext(42);", "cljonic collection or producer"),
        },
        "pass_cases": {
            "present": "static_assert(cljonic::core::deref(cljonic::core::try_fnext(cljonic::core::vector(10, 20))) == 20);",
            "singleton": "static_assert(!cljonic::core::present(cljonic::core::try_fnext(cljonic::core::vector(10))));",
        },
    },
    "nfirst": {
        "diagnostic_anchor": "cljonic::nfirst:",
        "diagnostic_cases": {
            "unsupported-scalar": ("(void)cljonic::core::nfirst(42);", "cljonic::nfirst"),
        },
        "pass_cases": {
            "nested": "static_assert(cljonic::core::equal(cljonic::core::nfirst(cljonic::core::vector(cljonic::core::vector(10, 20, 30)))(0), 20));",
        },
    },
    "has_nfirst": {
        "diagnostic_anchor": "cljonic::has_nfirst:",
        "diagnostic_cases": {
            "unsupported-scalar": ("(void)cljonic::core::has_nfirst(42);", "cljonic::has_nfirst"),
        },
        "pass_cases": {
            "present": "static_assert(cljonic::core::has_nfirst(cljonic::core::vector(cljonic::core::vector(10, 20, 30))));",
            "absent": "static_assert(!cljonic::core::has_nfirst(cljonic::core::vector(cljonic::core::vector(10))));",
        },
    },
    "try_nfirst": {
        "diagnostic_anchor": "cljonic::try_nfirst:",
        "diagnostic_cases": {
            "unsupported-scalar": ("(void)cljonic::core::try_nfirst(42);", "cljonic::try_nfirst"),
        },
        "pass_cases": {
            "present": "static_assert(cljonic::core::present(cljonic::core::try_nfirst(cljonic::core::vector(cljonic::core::vector(10, 20, 30)))));",
            "absent": "static_assert(!cljonic::core::present(cljonic::core::try_nfirst(cljonic::core::vector(cljonic::core::vector(10)))));",
        },
    },
    "try_some": {
        "diagnostic_anchor": "cljonic::try_some:",
        "diagnostic_cases": {
            "scalar-source": ("(void)cljonic::core::try_some([](int) noexcept { return true; }, 42);", "predicate and exactly one cljonic source"),
            "throwing-predicate": ("(void)cljonic::core::try_some([](int) { return true; }, cljonic::core::vector(1));", "predicate and exactly one cljonic source"),
            "missing-arguments": ("(void)cljonic::core::try_some();", "expected exactly a predicate"),
        },
        "pass_cases": {
            "present": "static_assert(cljonic::core::deref(cljonic::core::try_some([](int n) noexcept { return n == 2 ? n : 0; }, cljonic::core::vector(1, 2, 3))) == 2);",
        },
    },
    "try_find": {
        "diagnostic_anchor": "cljonic::try_find:",
        "diagnostic_cases": {
            "scalar-map": ("(void)cljonic::core::try_find(42, 1);", "the first argument must be a Map"),
            "wrong-key-domain": (
                "(void)cljonic::core::try_find(cljonic::Map<int, int, 2>{}, 1.5);",
                "key must safely convert",
            ),
            "missing-arguments": ("(void)cljonic::core::try_find();", "expected exactly a Map and a key"),
            "extra-argument": (
                "(void)cljonic::core::try_find(cljonic::Map<int, int, 2>{}, 1, 2);",
                "expected exactly a Map and a key",
            ),
            "set-map": ("(void)cljonic::core::try_find(cljonic::Set<int, 2>{}, 1);", "the first argument must be a Map"),
        },
        "pass_cases": {
            "present": (
                "static_assert(cljonic::core::present(cljonic::core::try_find("
                "cljonic::Map<int, int, 2>{cljonic::MapEntry<int, int>{1, 2}}, 1)));"
            ),
            "missing": (
                "static_assert(!cljonic::core::present(cljonic::core::try_find("
                "cljonic::Map<int, int, 2>{}, 1)));"
            ),
            "present-default-valued-entry": (
                "static_assert(cljonic::core::present(cljonic::core::try_find("
                "cljonic::Map<int, int, 2>{cljonic::MapEntry<int, int>{0, 0}}, 0)));"
            ),
            "explicit-fallback": (
                "static_assert(cljonic::core::deref(cljonic::core::try_find("
                "cljonic::Map<int, int, 2>{}, 1), cljonic::MapEntry<int, int>{9, 90}) "
                "== cljonic::MapEntry<int, int>{9, 90});"
            ),
            "safe-key-widening": "(void)cljonic::core::try_find(cljonic::Map<long, int, 2>{}, short{1});",
        },
    },
    "nth": {
        "diagnostic_anchor": "cljonic::nth:",
        "diagnostic_cases": {
            "scalar-source": ("(void)cljonic::core::nth(42, 0);", "a cljonic source"),
            "map-entry-source": ("(void)cljonic::core::nth(cljonic::MapEntry<int, int>{1, 2}, 0);", "a cljonic source"),
            "external-range": ("(void)cljonic::core::nth(std::array<int, 2>{1, 2}, 0);", "a cljonic source"),
            "bool-index": ("(void)cljonic::core::nth(cljonic::core::vector(1, 2), true);", "non-boolean, non-character integral index"),
            "char-index": ("(void)cljonic::core::nth(cljonic::core::vector(1, 2), 'a');", "non-boolean, non-character integral index"),
            "float-index": ("(void)cljonic::core::nth(cljonic::core::vector(1, 2), 1.5);", "non-boolean, non-character integral index"),
            "incompatible-fallback": ("(void)cljonic::core::nth(cljonic::core::vector(1, 2), 9, 1.5);", "fallback must safely convert"),
            "missing-index": ("(void)cljonic::core::nth(cljonic::core::vector(1, 2));", "integral index"),
            "missing-source": ("(void)cljonic::core::nth();", "integral index"),
            "extra-argument": ("(void)cljonic::core::nth(cljonic::core::vector(1, 2), 0, 1, 2);", "integral index"),
        },
        "pass_cases": {
            "vector": "(void)cljonic::core::nth(cljonic::core::vector(10, 20), 1);",
            "vector-fallback": "(void)cljonic::core::nth(cljonic::core::vector(10, 20), 9, -1);",
            "queue": "(void)cljonic::core::nth(cljonic::core::queue(10, 20), 1);",
            "string": "(void)cljonic::core::nth(cljonic::core::string<4>(\"ab\"), 1);",
            "range": "(void)cljonic::core::nth(cljonic::core::range(0, 3), 2);",
            "repeat": "(void)cljonic::core::nth(cljonic::core::repeat(3, 7), 1);",
            "tuple": "(void)cljonic::core::nth(std::tuple{42, 99L}, 1);",
            "tuple-fallback": "(void)cljonic::core::nth(std::tuple{42, 99L}, 9, 7L);",
            "pair": "(void)cljonic::core::nth(std::pair{42, 99L}, 1);",
            "pair-fallback": "(void)cljonic::core::nth(std::pair{42, 99L}, 9, 7L);",
            "negative-index": "(void)cljonic::core::nth(cljonic::core::vector(10, 20), -1);",
            "unsigned-index": "(void)cljonic::core::nth(cljonic::core::vector(10, 20), std::size_t{1});",
        },
    },
    "try_nth": {
        "diagnostic_anchor": "cljonic::try_nth:",
        "diagnostic_cases": {
            "scalar-source": ("(void)cljonic::core::try_nth(42, 0);", "cljonic source"),
            "external-range": ("(void)cljonic::core::try_nth(std::array<int, 2>{1, 2}, 0);", "cljonic source"),
            "bool-index": ("(void)cljonic::core::try_nth(cljonic::core::vector(1, 2), true);", "non-boolean"),
            "char-index": ("(void)cljonic::core::try_nth(cljonic::core::vector(1, 2), 'a');", "non-character"),
            "float-index": ("(void)cljonic::core::try_nth(cljonic::core::vector(1, 2), 1.5);", "integral index"),
            "missing-index": ("(void)cljonic::core::try_nth(cljonic::core::vector(1, 2));", "exactly"),
            "extra-argument": ("(void)cljonic::core::try_nth(cljonic::core::vector(1, 2), 0, -1);", "exactly"),
        },
        "pass_cases": {
            "vector": "static_assert(cljonic::core::present(cljonic::core::try_nth(cljonic::core::vector(10, 20), 1)));",
            "missing": "static_assert(!cljonic::core::present(cljonic::core::try_nth(cljonic::core::vector(10, 20), 9)));",
            "range": "(void)cljonic::core::try_nth(cljonic::core::range(0, 3), 2);",
            "tuple": "(void)cljonic::core::try_nth(std::tuple{42, 99L}, 1);",
            "pair": "(void)cljonic::core::try_nth(std::pair{42, 99L}, 1);",
        },
    },
    "has_find": {
        "diagnostic_anchor": "cljonic::has_find:",
        "diagnostic_cases": {
            "scalar-map": ("(void)cljonic::core::has_find(42, 1);", "expected a Map"),
            "wrong-key-domain": ("(void)cljonic::core::has_find(cljonic::Map<int, int, 2>{}, 1.5);", "key admitted by find"),
            "missing-arguments": ("(void)cljonic::core::has_find();", "expected exactly a Map and a key"),
            "extra-argument": ("(void)cljonic::core::has_find(cljonic::Map<int, int, 2>{}, 1, 2);", "expected exactly a Map and a key"),
        },
        "pass_cases": {
            "present": "(void)cljonic::core::has_find(cljonic::Map<int, int, 2>{cljonic::MapEntry<int, int>{1, 2}}, 1);",
            "absent": "(void)cljonic::core::has_find(cljonic::Map<int, int, 2>{}, 1);",
        },
    },
    "has_get": {
        "diagnostic_anchor": "cljonic::has_get:",
        "diagnostic_cases": {
            "unsupported-scalar": ("(void)cljonic::core::has_get(42, 0);", "Lookup or Indexed collection"),
            "unsupported-queue": ("(void)cljonic::core::has_get(cljonic::Queue<int, 4>{}, 0);", "Lookup or Indexed collection"),
            "invalid-index": ("(void)cljonic::core::has_get(cljonic::Vector<int, 4>{}, 1.5);", "Lookup or Indexed collection"),
            "missing-arguments": ("(void)cljonic::core::has_get();", "exactly a Lookup or Indexed collection"),
            "extra-argument": ("(void)cljonic::core::has_get(cljonic::Vector<int, 4>{}, 0, 1);", "exactly a Lookup or Indexed collection"),
        },
        "pass_cases": {
            "present-vector": "static_assert(cljonic::core::has_get(cljonic::core::vector(10, 20), 1));",
            "absent-vector": "static_assert(!cljonic::core::has_get(cljonic::core::vector(10, 20), 9));",
            "present-map": "static_assert(cljonic::core::has_get(cljonic::core::hash_map(1, 100), 1));",
        },
    },
    "has_get_in": {
        "diagnostic_anchor": "cljonic::has_get_in:",
        "diagnostic_cases": {
            "unsupported-root": ("(void)cljonic::core::has_get_in(42, cljonic::core::vector(0));", "root and every intermediate shape"),
            "scalar-path": ("(void)cljonic::core::has_get_in(cljonic::core::hash_map(1, 100), 0);", "path must be exactly one cljonic::Vector"),
            "missing-arguments": ("(void)cljonic::core::has_get_in();", "expected exactly a root"),
            "extra-argument": ("(void)cljonic::core::has_get_in(cljonic::core::vector(1), cljonic::core::vector(0), 1);", "expected exactly a root"),
        },
        "pass_cases": {
            "present-map-path": "static_assert(cljonic::core::has_get_in(cljonic::core::hash_map(1, cljonic::core::hash_map(2, 42)), cljonic::core::vector(1, 2)));",
            "absent-map-path": "static_assert(!cljonic::core::has_get_in(cljonic::core::hash_map(1, cljonic::core::hash_map(2, 42)), cljonic::core::vector(1, 9)));",
            "present-vector-path": "static_assert(cljonic::core::has_get_in(cljonic::core::vector(cljonic::core::vector(10, 20)), cljonic::core::vector(0, 1)));",
        },
    },
    "has_last": {
        "diagnostic_anchor": "cljonic::has_last:",
        "diagnostic_cases": {
            "unsupported-scalar": ("(void)cljonic::core::has_last(42);", "collection, producer, or MapEntry"),
            "external-range": ("int values[]{1, 2}; (void)cljonic::core::has_last(values);", "collection, producer, or MapEntry"),
            "missing-argument": ("(void)cljonic::core::has_last();", "collection, producer, or MapEntry"),
            "extra-argument": ("(void)cljonic::core::has_last(cljonic::core::vector(1), 2);", "collection, producer, or MapEntry"),
        },
        "pass_cases": {
            "vector": "static_assert(cljonic::core::has_last(cljonic::core::vector(10, 20)));",
            "empty": "static_assert(!cljonic::core::has_last(cljonic::Vector<int, 2>{}));",
            "producer": "static_assert(cljonic::core::has_last(cljonic::core::range(7, 9)));",
            "map-entry": "static_assert(cljonic::core::has_last(cljonic::MapEntry<int, int>{1, 2}));",
        },
    },
    "has_nth": {
        "diagnostic_anchor": "cljonic::has_nth:",
        "diagnostic_cases": {
            "scalar-source": ("(void)cljonic::core::has_nth(42, 0);", "cljonic source"),
            "external-range": ("(void)cljonic::core::has_nth(std::array<int, 2>{1, 2}, 0);", "cljonic source"),
            "bool-index": ("(void)cljonic::core::has_nth(cljonic::core::vector(1, 2), true);", "non-boolean"),
            "float-index": ("(void)cljonic::core::has_nth(cljonic::core::vector(1, 2), 1.5);", "integral index"),
            "missing-index": ("(void)cljonic::core::has_nth(cljonic::core::vector(1, 2));", "exactly a source"),
            "extra-argument": ("(void)cljonic::core::has_nth(cljonic::core::vector(1, 2), 0, 1);", "exactly a source"),
        },
        "pass_cases": {
            "vector-present": "static_assert(cljonic::core::has_nth(cljonic::core::vector(10, 20), 1));",
            "vector-missing": "static_assert(!cljonic::core::has_nth(cljonic::core::vector(10, 20), 9));",
            "producer": "(void)cljonic::core::has_nth(cljonic::core::range(0, 3), 2);",
            "tuple": "(void)cljonic::core::has_nth(std::tuple{42, 99L}, 1);",
            "pair": "(void)cljonic::core::has_nth(std::pair{42, 99L}, 1);",
        },
    },
    "has_peek": {
        "diagnostic_anchor": "cljonic::has_peek:",
        "diagnostic_cases": {
            "unsupported-scalar": ("(void)cljonic::core::has_peek(42);", "has_peek"),
            "unsupported-producer": ("(void)cljonic::core::has_peek(cljonic::core::range(0, 3));", "has_peek"),
            "missing-argument": ("(void)cljonic::core::has_peek();", "Vector or Queue"),
            "extra-argument": ("(void)cljonic::core::has_peek(cljonic::core::vector(1), 2);", "Vector or Queue"),
        },
        "pass_cases": {
            "present-vector": "static_assert(cljonic::core::has_peek(cljonic::core::vector(10, 20)));",
            "present-queue": "static_assert(cljonic::core::has_peek(cljonic::core::queue(10, 20)));",
            "empty-vector": "static_assert(!cljonic::core::has_peek(cljonic::Vector<int, 4>{}));",
            "present-default": "static_assert(cljonic::core::has_peek(cljonic::Vector<int, 4>{0}));",
        },
    },
    "take_last": {
        "diagnostic_anchor": "cljonic::take_last:",
        "diagnostic_cases": {
            "missing-count": ("(void)cljonic::core::take_last(cljonic::core::vector(1, 2));", "count"),
            "missing-source": ("(void)cljonic::core::take_last(2);", "source"),
        },
        "pass_cases": {
            "vector": "(void)cljonic::core::take_last(1, cljonic::core::vector(1, 2));",
        },
    },
    "nthnext": {
        "diagnostic_anchor": "cljonic::nthnext:",
        "diagnostic_cases": {
            "scalar-source": ("(void)cljonic::core::nthnext(42, 1);", "cljonic source"),
            "invalid-count": ("(void)cljonic::core::nthnext(cljonic::core::vector(1, 2), 1.5);", "non-boolean, non-character integer count"),
        },
        "pass_cases": {
            "vector": "(void)cljonic::core::nthnext(cljonic::core::vector(1, 2), 1);",
        },
    },
    "nthrest": {
        "diagnostic_anchor": "cljonic::nthrest:",
        "diagnostic_cases": {
            "scalar-source": ("(void)cljonic::core::nthrest(42, 1);", "cljonic source"),
            "invalid-count": ("(void)cljonic::core::nthrest(cljonic::core::vector(1, 2), 1.5);", "non-boolean, non-character integer count"),
        },
        "pass_cases": {
            "vector": "(void)cljonic::core::nthrest(cljonic::core::vector(1, 2), 1);",
        },
    },
    "second": {
        "diagnostic_anchor": "cljonic::second:",
        "diagnostic_cases": {
            "unsupported-scalar": ("(void)cljonic::core::second(42);", "second"),
            "external-range": ("int values[]{1, 2}; (void)cljonic::core::second(values);", "second"),
        },
        "pass_cases": {
            "vector": "static_assert(cljonic::core::equal(cljonic::core::second(cljonic::core::vector(10, 20)), 20));",
            "map-entry": "static_assert(cljonic::core::equal(cljonic::core::second(cljonic::MapEntry<int, int>{1, 2}), 2));",
        },
    },
    "is_every": {
        "diagnostic_anchor": "cljonic::is_every:",
        "diagnostic_cases": {
            "scalar-source": ("(void)cljonic::core::is_every([](const auto) noexcept { return true; }, 42);", "predicate followed by exactly one cljonic source"),
            "map-entry-source": ("(void)cljonic::core::is_every([](const auto) noexcept { return true; }, cljonic::MapEntry<int, int>{1, 2});", "predicate followed by exactly one cljonic source"),
            "external-range": ("(void)cljonic::core::is_every([](const auto) noexcept { return true; }, std::array<int, 2>{1, 2});", "predicate followed by exactly one cljonic source"),
            "throwing-predicate": ("(void)cljonic::core::is_every([](const auto) { return true; }, cljonic::core::vector(1));", "predicate must accept"),
            "non-bool-result": ("(void)cljonic::core::is_every([](const auto) noexcept { return 1; }, cljonic::core::vector(1));", "predicate must accept"),
            "missing-source": ("(void)cljonic::core::is_every([](const auto) noexcept { return true; });", "expected exactly a predicate"),
            "missing-predicate": ("(void)cljonic::core::is_every();", "expected exactly a predicate"),
            "extra-source": ("(void)cljonic::core::is_every([](const auto) noexcept { return true; }, cljonic::core::vector(1), cljonic::core::vector(2));", "expected exactly a predicate"),
        },
        "pass_cases": {
            "vector-int": "static_assert(cljonic::core::is_every([](const auto n) noexcept { return n > 0; }, cljonic::core::vector(1, 2, 3)));",
            "vector-false": "static_assert(!cljonic::core::is_every([](const auto n) noexcept { return n > 2; }, cljonic::core::vector(1, 2, 3)));",
            "empty-vector": "static_assert(cljonic::core::is_every([](const auto) noexcept { return true; }, cljonic::Vector<int, 0>{}));",
            "string-char": "static_assert(cljonic::core::is_every([](const auto c) noexcept { return c >= 'a'; }, cljonic::core::string<4>(\"abc\")));",
            "repeat": "static_assert(cljonic::core::is_every([](const auto n) noexcept { return n == 7; }, cljonic::core::repeat(3, 7)));",
        },
    },
    "some": {
        "diagnostic_anchor": "cljonic::some:",
        "diagnostic_cases": {
            "scalar-source": ("(void)cljonic::core::some([](int n) noexcept { return n; }, 42);", "predicate followed by exactly one cljonic source"),
            "map-entry-source": ("(void)cljonic::core::some([](auto) noexcept { return 1; }, cljonic::MapEntry<int, int>{1, 2});", "predicate followed by exactly one cljonic source"),
            "external-range": ("(void)cljonic::core::some([](int n) noexcept { return n; }, std::array<int, 2>{1, 2});", "predicate followed by exactly one cljonic source"),
            "throwing-predicate": ("(void)cljonic::core::some([](int n) { return n; }, cljonic::core::vector(1));", "pure, non-throwing predicate"),
            "narrowing-parameter": ("(void)cljonic::core::some([](short) noexcept { return 1; }, cljonic::core::vector(1L));", "pure, non-throwing predicate"),
            "missing-source": ("(void)cljonic::core::some([](int n) noexcept { return n; });", "expected exactly a predicate"),
            "missing-predicate": ("(void)cljonic::core::some();", "expected exactly a predicate"),
            "extra-source": ("(void)cljonic::core::some([](int n) noexcept { return n; }, cljonic::core::vector(1), cljonic::core::vector(2));", "expected exactly a predicate"),
        },
        "pass_cases": {
            "vector-int": "static_assert(cljonic::core::some([](int n) noexcept { return n % 2 == 0 ? n : 0; }, cljonic::core::vector(1, 2, 3)) == 2);",
            "empty-vector": "static_assert(cljonic::core::some([](int) noexcept { return true; }, cljonic::Vector<int, 0>{}) == 0);",
            "string-char": "static_assert(cljonic::core::some([](char c) noexcept { return c == 'b' ? c : 0; }, cljonic::core::string<4>(\"abc\")) == 'b');",
            "repeat": "static_assert(cljonic::core::some([](int n) noexcept { return n == 7 ? n : 0; }, cljonic::core::repeat(3, 7)) == 7);",
        },
    },
    "has_some": {
        "diagnostic_anchor": "cljonic::has_some:",
        "diagnostic_cases": {
            "scalar-source": ("(void)cljonic::core::has_some([](int n) noexcept { return n; }, 42);", "predicate followed by exactly one cljonic source"),
            "external-range": ("(void)cljonic::core::has_some([](int n) noexcept { return n; }, std::array<int, 2>{1, 2});", "predicate followed by exactly one cljonic source"),
            "throwing-predicate": ("(void)cljonic::core::has_some([](int n) { return n; }, cljonic::core::vector(1));", "pure, non-throwing predicate"),
            "missing-source": ("(void)cljonic::core::has_some([](int n) noexcept { return n; });", "expected exactly a predicate"),
            "missing-predicate": ("(void)cljonic::core::has_some();", "expected exactly a predicate"),
            "extra-source": ("(void)cljonic::core::has_some([](int n) noexcept { return n; }, cljonic::core::vector(1), cljonic::core::vector(2));", "expected exactly a predicate"),
        },
        "pass_cases": {
            "vector-match": "static_assert(cljonic::core::has_some([](int n) noexcept { return n % 2 == 0 ? n : 0; }, cljonic::core::vector(1, 2, 3)));",
            "vector-no-match": "static_assert(!cljonic::core::has_some([](int n) noexcept { return n > 10 ? n : 0; }, cljonic::core::vector(1, 2, 3)));",
            "empty-vector": "static_assert(!cljonic::core::has_some([](int) noexcept { return true; }, cljonic::Vector<int, 0>{}));",
        },
    },
    "frequencies": {
        "diagnostic_anchor": "cljonic::frequencies:",
        "diagnostic_cases": {
            "scalar-source": ("(void)cljonic::core::frequencies(42);", "expected exactly one cljonic source"),
            "map-entry-source": ("(void)cljonic::core::frequencies(cljonic::MapEntry<int, int>{1, 2});", "expected exactly one cljonic source"),
            "external-range": ("(void)cljonic::core::frequencies(std::array<int, 2>{1, 2});", "expected exactly one cljonic source"),
            "missing-argument": ("(void)cljonic::core::frequencies();", "expected exactly one cljonic source"),
            "extra-argument": ("(void)cljonic::core::frequencies(cljonic::core::vector(1), 2);", "expected exactly one cljonic source"),
        },
        "pass_cases": {
            "vector": "static_assert(cljonic::core::frequencies(cljonic::core::vector(1, 2, 1))(1) == 2U);",
            "empty-vector": "static_assert(cljonic::core::frequencies(cljonic::Vector<int, 0>{}).count() == 0U);",
            "string": "static_assert(cljonic::core::frequencies(cljonic::core::string<4>(\"aba\"))('a') == 2U);",
            "repeat": "static_assert(cljonic::core::frequencies(cljonic::core::repeat(3, 7))(7) == 3U);",
            "interleave": "static_assert(cljonic::core::frequencies(cljonic::core::interleave(cljonic::core::vector(1, 2), cljonic::core::vector(1, 3)))(1) == 2U);",
        },
    },
    "group_by": {
        "diagnostic_anchor": "cljonic::group_by:",
        "diagnostic_cases": {
            "scalar-source": ("(void)cljonic::core::group_by([](int n) noexcept { return n % 2; }, 42);", "one cljonic"),
            "map-entry-source": ("(void)cljonic::core::group_by([](auto) noexcept { return 0; }, cljonic::MapEntry<int, int>{1, 2});", "one cljonic"),
            "external-range": ("(void)cljonic::core::group_by([](int n) noexcept { return n % 2; }, std::array<int, 2>{1, 2});", "one cljonic"),
            "throwing-callback": ("(void)cljonic::core::group_by([](int n) { return n % 2; }, cljonic::core::vector(1, 2));", "stable, non-throwing equality"),
            "narrowing-parameter": ("(void)cljonic::core::group_by([](short) noexcept { return 0; }, cljonic::core::vector(1L, 2L));", "stable, non-throwing equality"),
            "floating-key": ("(void)cljonic::core::group_by([](int n) noexcept { return n * 0.5; }, cljonic::core::vector(1, 2));", "stable, non-throwing equality"),
            "missing-source": ("(void)cljonic::core::group_by([](int n) noexcept { return n % 2; });", "expected exactly a callback and one cljonic source"),
            "missing-callback": ("(void)cljonic::core::group_by();", "expected exactly a callback and one cljonic source"),
            "extra-source": ("(void)cljonic::core::group_by([](int n) noexcept { return n % 2; }, cljonic::core::vector(1), cljonic::core::vector(2));", "expected exactly a callback and one cljonic source"),
        },
        "pass_cases": {
            "vector": "static_assert(cljonic::core::group_by([](int n) noexcept { return n % 2; }, cljonic::core::vector(1, 2, 3))(1)(1) == 3);",
            "empty-vector": "static_assert(cljonic::core::group_by([](int n) noexcept { return n % 2; }, cljonic::Vector<int, 0>{}).count() == 0);",
            "string": "static_assert(cljonic::core::group_by([](char c) noexcept { return c == 'a' ? 0 : 1; }, cljonic::core::string<4>(\"aba\"))(0)(1) == 'a');",
            "repeat": "static_assert(cljonic::core::group_by([](int n) noexcept { return n % 2; }, cljonic::core::repeat(3, 7))(1).count() == 3);",
            "interleave": "static_assert(cljonic::core::group_by([](int n) noexcept { return n % 2; }, cljonic::core::interleave(cljonic::core::vector(1, 2), cljonic::core::vector(3, 4)))(1).count() == 2);",
        },
    },
    "first": {
        "diagnostic_anchor": "cljonic::first:",
        "diagnostic_cases": {
            "unsupported-scalar": (
                "(void)cljonic::core::first(42);",
                "expected a cljonic collection, producer, or MapEntry value",
            ),
            "external-array": (
                "int values[]{1, 2}; (void)cljonic::core::first(values);",
                "expected a cljonic collection, producer, or MapEntry value",
            ),
            "standard-array": (
                "(void)cljonic::core::first(std::array<int, 2>{});",
                "expected a cljonic collection, producer, or MapEntry value",
            ),
            "standard-view": (
                "(void)cljonic::core::first(std::ranges::iota_view{0, 3});",
                "expected a cljonic collection, producer, or MapEntry value",
            ),
        },
        "pass_cases": {
            "range": "static_assert(cljonic::core::first(cljonic::core::range(7, 9)) == 7);",
            "repeat": "static_assert(cljonic::core::first(cljonic::core::repeat(7)) == 7);",
            "cycle": "static_assert(cljonic::core::first(cljonic::core::cycle(cljonic::core::vector(7))) == 7);",
            "iterate": "static_assert(cljonic::core::first(cljonic::core::iterate([](int n) noexcept { return n + 1; }, 7)) == 7);",
            "repeatedly": "static_assert(cljonic::core::first(cljonic::core::repeatedly([]() noexcept { return 7; })) == 7);",
            "take-while": "static_assert(cljonic::core::first(cljonic::core::take_while([](int) noexcept { return true; }, cljonic::core::vector(7))) == 7);",
            "drop-while": "static_assert(cljonic::core::first(cljonic::core::drop_while([](int) noexcept { return false; }, cljonic::core::vector(7))) == 7);",
            "cycle-adapter": "static_assert(cljonic::core::first(cljonic::core::cycle(cljonic::core::take_while([](int) noexcept { return true; }, cljonic::core::vector(7)))) == 7);",
            "vector": "(void)cljonic::core::first(cljonic::Vector<int, 4>{10, 20});",
            "map": "(void)cljonic::core::first(cljonic::Map<int, int, 4>{cljonic::MapEntry<int, int>{1, 100}});",
            "set": "(void)cljonic::core::first(cljonic::Set<int, 4>{7});",
            "queue": "(void)cljonic::core::first(cljonic::Queue<int, 4>{5, 6});",
            "string": "(void)cljonic::core::first(cljonic::String<4>{\"AB\"});",
            "map-entry": "(void)cljonic::core::first(cljonic::MapEntry<int, int>{1, 100});",
            "materialized-producer": (
                "static_assert(cljonic::core::first(cljonic::core::into(cljonic::core::vector<int, 1>(), "
                "cljonic::core::take_while([](int) noexcept { return true; }, cljonic::core::vector(1, 4)))) == 1);"
            ),
        },
    },
    "next": {
        "diagnostic_anchor": "cljonic::next:",
        "diagnostic_cases": {
            "unsupported-scalar": (
                "(void)cljonic::core::next(42);",
                "expected a cljonic collection or producer",
            ),
            "unsupported-map-entry": (
                "(void)cljonic::core::next(cljonic::MapEntry<int, int>{1, 100});",
                "expected a cljonic collection or producer",
            ),
            "unsupported-external-range": (
                "int values[]{1, 2}; (void)cljonic::core::next(values);",
                "expected a cljonic collection or producer",
            ),
        },
        "pass_cases": {
            "vector": "(void)cljonic::core::next(cljonic::Vector<int, 4>{10, 20});",
            "map": "(void)cljonic::core::next(cljonic::Map<int, int, 4>{cljonic::MapEntry<int, int>{1, 100}});",
            "set": "(void)cljonic::core::next(cljonic::Set<int, 4>{7, 8});",
            "queue": "(void)cljonic::core::next(cljonic::Queue<int, 4>{10, 20});",
            "string": '(void)cljonic::core::next(cljonic::String<4>{"ab"});',
            "finite-repeat": "(void)cljonic::core::next(cljonic::Repeat{3U, 7});",
            "unbounded-repeat": "(void)cljonic::core::next(cljonic::Repeat{7});",
            "iterate": "(void)cljonic::core::next(cljonic::core::iterate([](int value) noexcept { return value + 1; }, 0));",
            "finite-repeatedly": "(void)cljonic::core::next(cljonic::core::repeatedly(3U, []() noexcept { return 7; }));",
            "unbounded-repeatedly": "(void)cljonic::core::next(cljonic::core::repeatedly([]() noexcept { return 7; }));",
            "finite-range": "(void)cljonic::core::next(cljonic::Range<int>{0, 5});",
            "unbounded-range": "(void)cljonic::core::next(cljonic::Range<int>{0, 5, 0});",
            "finite-cycle": "(void)cljonic::core::next(cljonic::core::cycle(cljonic::Vector<int, 3>{1, 2, 3}));",
            "iterate-cycle": (
                "(void)cljonic::core::next(cljonic::core::cycle(cljonic::core::iterate([](int value) noexcept { return value + 1; }, 0)));"
            ),
            "unbounded-cycle": (
                "(void)cljonic::core::next(cljonic::core::cycle(cljonic::Range<int>{0, 0, 0}));"
            ),
            "empty": "(void)cljonic::core::next(cljonic::Vector<int, 4>{});",
            "zero-capacity": "(void)cljonic::core::next(cljonic::Vector<int, 0>{});",
        },
    },
    "fits_into": {
        "diagnostic_anchor": "cljonic::fits_into:",
        "diagnostic_cases": {
            "unsupported-scalar-source": (
                "(void)cljonic::core::fits_into(cljonic::Vector<int, 4>{}, 42);",
                "expected a Vector, Set, Map, Queue, or String destination and a compatible cljonic collection or producer source",
            ),
            "unsupported-destination": (
                "(void)cljonic::core::fits_into(42, cljonic::Range<int>{0, 5});",
                "expected a Vector, Set, Map, Queue, or String destination and a compatible cljonic collection or producer source",
            ),
            "lossy-source-element": (
                "(void)cljonic::core::fits_into(cljonic::Vector<short, 4>{}, cljonic::Range<int>{0, 5});",
                "expected a Vector, Set, Map, Queue, or String destination and a compatible cljonic collection or producer source",
            ),
        },
        "pass_cases": {
            "finite-range": "(void)cljonic::core::fits_into(cljonic::Vector<int, 8>{}, cljonic::Range<int>{0, 5});",
            "unbounded-range": "(void)cljonic::core::fits_into(cljonic::Vector<int, 8>{}, cljonic::Range<int>{0, 5, 0});",
            "vector-source": "(void)cljonic::core::fits_into(cljonic::Vector<int, 8>{}, cljonic::Vector<int, 4>{1, 2});",
            "populated-destination": "(void)cljonic::core::fits_into(cljonic::Vector<int, 8>{1, 2}, cljonic::Range<int>{0, 5});",
        },
    },
    "into": {
        "diagnostic_anchor": "cljonic::into:",
        "diagnostic_cases": {
            "unsupported-scalar-source": (
                "(void)cljonic::core::into(cljonic::Vector<int, 4>{}, 42);",
                "expected a Vector, Set, Map, Queue, or String destination and a compatible cljonic collection or producer source",
            ),
            "unsupported-destination": (
                "(void)cljonic::core::into(42, cljonic::Range<int>{0, 5});",
                "expected a Vector, Set, Map, Queue, or String destination and a compatible cljonic collection or producer source",
            ),
            "lossy-source-element": (
                "(void)cljonic::core::into(cljonic::Vector<short, 4>{}, cljonic::Range<int>{0, 5});",
                "expected a Vector, Set, Map, Queue, or String destination and a compatible cljonic collection or producer source",
            ),
        },
        "pass_cases": {
            "finite-range": "(void)cljonic::core::into(cljonic::Vector<int, 8>{}, cljonic::Range<int>{0, 5});",
            "unbounded-range": "(void)cljonic::core::into(cljonic::Vector<int, 8>{}, cljonic::Range<int>{0, 5, 0});",
            "vector-source": "(void)cljonic::core::into(cljonic::Vector<int, 8>{}, cljonic::Vector<int, 4>{1, 2});",
            "populated-destination": "(void)cljonic::core::into(cljonic::Vector<int, 8>{1, 2}, cljonic::Range<int>{0, 5});",
        },
    },
    "dissoc": {
        "diagnostic_anchor": "cljonic::dissoc:",
        "diagnostic_cases": {
            "non-map-zero-keys": (
                "(void)cljonic::core::dissoc(cljonic::Set<int, 4>{});",
                "collection must be a Map; only Maps support dissoc",
            ),
            "non-map-with-key": (
                "(void)cljonic::core::dissoc(cljonic::Set<int, 4>{}, 1);",
                "first argument must be a Map; only Maps support dissoc",
            ),
            "non-map-multiple-keys": (
                "(void)cljonic::core::dissoc(cljonic::Set<int, 4>{}, 1, 2);",
                "first argument must be a Map; only Maps support dissoc",
            ),
            "non-convertible-key": (
                "struct DissocNotConvertible {}; (void)cljonic::core::dissoc(cljonic::Map<int, int, 4>{}, DissocNotConvertible{});",
                "each key must convert safely to the Map's key type",
            ),
            "non-convertible-trailing-key": (
                "struct DissocNotConvertible {}; (void)cljonic::core::dissoc(cljonic::Map<int, int, 4>{}, 1, DissocNotConvertible{});",
                "each key must convert safely to the Map's key type",
            ),
        },
        "pass_cases": {
            "zero-keys": "(void)cljonic::core::dissoc(cljonic::Map<int, int, 4>{});",
            "present-map-key": "(void)cljonic::core::dissoc(cljonic::Map{cljonic::MapEntry{1, 10}}, 1);",
            "absent-map-key": "(void)cljonic::core::dissoc(cljonic::Map<int, int, 4>{}, 1);",
            "multiple-keys": "(void)cljonic::core::dissoc(cljonic::Map{cljonic::MapEntry{1, 10}, cljonic::MapEntry{2, 20}}, 1, short{2});",
        },
    },
    "disj": {
        "diagnostic_anchor": "cljonic::disj:",
        "diagnostic_cases": {
            "non-set-collection": (
                "(void)cljonic::core::disj(cljonic::Vector<int, 4>{}, 1);",
                "first argument must be a Set",
            ),
            "lossy-value": (
                "(void)cljonic::core::disj(cljonic::Set<short, 4>{}, 1);",
                "must convert safely to the set's element type",
            ),
        },
        "pass_cases": {
            "widening-value": "(void)cljonic::core::disj(cljonic::Set<int, 4>{}, short{1});",
            "zero-values": "(void)cljonic::core::disj(cljonic::Set<int, 4>{1});",
            "one-value": "(void)cljonic::core::disj(cljonic::Set<int, 4>{1}, 1);",
            "multiple-values": "(void)cljonic::core::disj(cljonic::Set<int, 4>{1, 2}, 1, 2);",
            "repeated-values": "(void)cljonic::core::disj(cljonic::Set<int, 4>{1, 2}, 1, 2, 1);",
        },
    },
    "contains": {
        "diagnostic_anchor": "cljonic::contains:",
        "diagnostic_cases": {
            "unsupported-range": (
                "(void)cljonic::core::contains(cljonic::Range<int>{0, 5}, 1U);",
                "first argument must be a Map, Set, Vector, or String",
            ),
            "unsupported-queue": (
                "(void)cljonic::core::contains(cljonic::Queue<int, 4>{}, 1);",
                "first argument must be a Map, Set, Vector, or String",
            ),
            "map-lossy-key": (
                "(void)cljonic::core::contains(cljonic::Map<short, int, 4>{}, 1);",
                "must convert safely to the map's key type or the set's element type",
            ),
            "set-lossy-element": (
                "(void)cljonic::core::contains(cljonic::Set<short, 4>{}, 1);",
                "must convert safely to the map's key type or the set's element type",
            ),
            "vector-non-integral-index": (
                "(void)cljonic::core::contains(cljonic::Vector<int, 4>{}, 1.5);",
                "index must be a non-boolean, non-character integer type",
            ),
            "string-non-integral-index": (
                "(void)cljonic::core::contains(cljonic::String<4>{}, 1.5);",
                "index must be a non-boolean, non-character integer type",
            ),
        },
        "pass_cases": {
            "map-declared-key": "(void)cljonic::core::contains(cljonic::Map<int, int, 4>{}, 1);",
            "map-widening-key": "(void)cljonic::core::contains(cljonic::Map<int, int, 4>{}, short{1});",
            "set-widening-value": "(void)cljonic::core::contains(cljonic::Set<int, 4>{}, short{1});",
            "set-declared-element": "(void)cljonic::core::contains(cljonic::Set<int, 4>{}, 1);",
            "vector-integral-index": "(void)cljonic::core::contains(cljonic::Vector<int, 4>{}, -1);",
            "string-integral-index": "(void)cljonic::core::contains(cljonic::String<4>{}, 1U);",
        },
    },
}

PRIMITIVES["drop_while"] = {
    "diagnostic_anchor": "cljonic::drop_while:",
    "diagnostic_cases": {
        name: (body.replace("take_while", "drop_while"), message)
        for name, (body, message) in PRIMITIVES["take_while"]["diagnostic_cases"].items()
    },
    "pass_cases": {
        name: body.replace("take_while", "drop_while")
        for name, body in PRIMITIVES["take_while"]["pass_cases"].items()
    },
}

PRIMITIVES["dedupe"] = {
    "diagnostic_anchor": "cljonic::dedupe:",
    "diagnostic_cases": {
        "missing": ("(void)cljonic::core::dedupe();", "exactly one cljonic collection or producer"),
        "extra": ("(void)cljonic::core::dedupe(cljonic::core::vector(1), cljonic::core::vector(2));", "exactly one"),
        "scalar": ("(void)cljonic::core::dedupe(42);", "cljonic collection or producer"),
        "array": ("(void)cljonic::core::dedupe(std::array<int, 2>{});", "cljonic collection or producer"),
        "map-entry": ("(void)cljonic::core::dedupe(cljonic::core::map_entry(1, 2));", "cljonic collection or producer"),
        "floating": ("(void)cljonic::core::dedupe(cljonic::core::repeat(1.0));", "stable non-throwing equality"),
    },
    "pass_cases": {
        "vector": "(void)cljonic::core::dedupe(cljonic::core::vector(1, 1, 2));",
        "queue": "(void)cljonic::core::dedupe(cljonic::core::queue(1, 1, 2));",
        "string": "(void)cljonic::core::dedupe(cljonic::core::string<3>(\"ab\"));",
        "nested": "(void)cljonic::core::dedupe(cljonic::core::dedupe(cljonic::core::vector(1, 1, 2)));",
    },
}

PRIMITIVES["distinct"] = {
    "diagnostic_anchor": "cljonic::distinct:",
    "diagnostic_cases": {
        "missing": ("(void)cljonic::core::distinct();", "exactly one"),
        "extra": (
            "(void)cljonic::core::distinct(cljonic::core::vector(1), cljonic::core::vector(2));",
            "exactly one",
        ),
        "scalar": ("(void)cljonic::core::distinct(42);", "supported cljonic"),
        "array": ("(void)cljonic::core::distinct(std::array<int, 2>{});", "supported cljonic"),
        "map-entry": (
            "(void)cljonic::core::distinct(cljonic::core::map_entry(1, 2));",
            "supported cljonic",
        ),
        "map": (
            "(void)cljonic::core::distinct(cljonic::Map<int, int, 2>{});",
            "supported cljonic",
        ),
        "set": ("(void)cljonic::core::distinct(cljonic::Set<int, 2>{});", "supported cljonic"),
        "floating": (
            "(void)cljonic::core::distinct(cljonic::core::repeat(1.0));",
            "stable non-throwing equality",
        ),
    },
    "pass_cases": {
        "vector": "(void)cljonic::core::distinct(cljonic::core::vector(1, 2, 1));",
        "queue": "(void)cljonic::core::distinct(cljonic::core::queue(1, 2, 1));",
        "string": "(void)cljonic::core::distinct(cljonic::core::string<3>(\"aba\"));",
        "nested-dedupe": "(void)cljonic::core::distinct(cljonic::core::dedupe(cljonic::core::vector(1, 1, 2)));",
        "nested-distinct": "(void)cljonic::core::distinct(cljonic::core::distinct(cljonic::core::vector(1, 2, 1)));",
        "interleave": "(void)cljonic::core::distinct(cljonic::core::interleave(cljonic::core::vector(1, 2), cljonic::core::vector(2, 3)));",
    },
}

PRIMITIVES["atom"] = {
    "diagnostic_anchor": "cljonic::atom:",
    "diagnostic_cases": {
        "missing": ("(void)cljonic::core::atom();", "exactly one initial value"),
        "extra": ("(void)cljonic::core::atom(1, 2);", "exactly one initial value"),
        "throwing-copy": (
            "struct Value { Value() noexcept = default; Value(const Value&) noexcept(false) {} }; "
            "(void)cljonic::core::atom(Value{});",
            "NothrowCollectionElement",
        ),
    },
    "pass_cases": {
        "int": "(void)cljonic::core::atom(7);",
        "vector": "(void)cljonic::core::atom(cljonic::core::vector(1, 2));",
    },
}

PRIMITIVES["deref"] = {
    "diagnostic_anchor": "cljonic::deref:",
    "diagnostic_cases": {
        "missing": ("(void)cljonic::core::deref();", "one Atom or TryResult"),
        "extra": (
            "(void)cljonic::core::deref(cljonic::core::atom(1), cljonic::core::atom(2));",
            "one Atom or TryResult",
        ),
        "scalar": ("(void)cljonic::core::deref(7);", "one Atom or TryResult"),
    },
    "pass_cases": {
        "int": "(void)cljonic::core::deref(cljonic::core::atom(7));",
        "vector": "(void)cljonic::core::deref(cljonic::core::atom(cljonic::core::vector(1, 2)));",
    },
}

PRIMITIVES["reset"] = {
    "diagnostic_anchor": "cljonic::reset:",
    "diagnostic_cases": {
        "missing": ("(void)cljonic::core::reset();", "exactly one Atom"),
        "missing-replacement": ("(void)cljonic::core::reset(cljonic::core::atom(7));", "exactly one replacement"),
        "extra": (
            "(void)cljonic::core::reset(cljonic::core::atom(7), 8, 9);",
            "exactly one replacement",
        ),
        "narrowing": ("(void)cljonic::core::reset(cljonic::core::atom<int>(7), 1.5);", "safely convert"),
        "scalar-atom": ("(void)cljonic::core::reset(7, 8);", "exactly one Atom"),
    },
    "pass_cases": {
        "int": "(void)cljonic::core::reset(cljonic::core::atom(7), 8);",
        "safe-short": "(void)cljonic::core::reset(cljonic::core::atom<int>(7), short{8});",
    },
}

PRIMITIVES["swap"] = {
    "diagnostic_anchor": "cljonic::swap:",
    "diagnostic_cases": {
        "missing": ("(void)cljonic::core::swap();", "exactly one Atom"),
        "missing-update": ("(void)cljonic::core::swap(cljonic::core::atom(7));", "exactly one update function"),
        "extra": (
            "(void)cljonic::core::swap(cljonic::core::atom(7), [](int value) noexcept { return value; }, 1);",
            "exactly one update function",
        ),
        "throwing-update": (
            "(void)cljonic::core::swap(cljonic::core::atom(7), [](int value) { return value + 1; });",
            "noexcept invocable",
        ),
        "incompatible-update": (
            "(void)cljonic::core::swap(cljonic::core::atom<int>(7), [](int) noexcept { return 1.5; });",
            "safely convert",
        ),
        "scalar-atom": ("(void)cljonic::core::swap(7, [](int value) noexcept { return value; });", "exactly one Atom"),
    },
    "pass_cases": {
        "int": "(void)cljonic::core::swap(cljonic::core::atom(7), [](int value) noexcept { return value + 1; });",
        "const-reference": (
            "(void)cljonic::core::swap(cljonic::core::atom(7), "
            "[](const int& value) noexcept { return value + 1; });"
        ),
    },
}

for adapter in ("take_while", "drop_while"):
    statement = f"const auto p = cljonic::core::{adapter}([](int) noexcept {{ return true; }}, cljonic::core::vector(1));"
    for api in ("has_next", "has_rest"):
        PRIMITIVES[api]["pass_cases"][f"{adapter}-producer"] = statement + f" (void)cljonic::core::{api}(p);"
        PRIMITIVES[api]["pass_cases"][f"{adapter}-cycle-producer"] = (
            statement + f" (void)cljonic::core::{api}(cljonic::core::cycle(p));"
        )
    for tail in ("next", "rest"):
        PRIMITIVES[tail]["pass_cases"][f"{adapter}-tail"] = (
            f"const auto p = cljonic::core::{adapter}([limit = 3](int n) noexcept {{ return n < limit; }}, "
            "cljonic::core::vector(1, 2, 4, 1));"
            f" static_assert(std::same_as<std::remove_cv_t<decltype(cljonic::core::{tail}(p))>, "
            f"std::remove_cv_t<decltype(cljonic::core::drop(1, p))>>);"
            f" (void)cljonic::core::{tail}(cljonic::core::cycle(cljonic::core::cycle(p)));"
        )

for operation in ("into", "fits_into"):
    materialization = PRIMITIVES[operation]
    for label, statement in {
        "producer-destination": f"(void)cljonic::core::{operation}(cljonic::Range<int>{{0, 2}}, cljonic::Range<int>{{0, 2}});",
        "external-source": f"int values[]{{1, 2}}; (void)cljonic::core::{operation}(cljonic::Vector<int, 4>{{}}, values);",
        "lossy-set-source": f"(void)cljonic::core::{operation}(cljonic::Set<short, 4>{{}}, cljonic::Range<int>{{0, 2}});",
        "lossy-queue-source": f"(void)cljonic::core::{operation}(cljonic::Queue<short, 4>{{}}, cljonic::Range<int>{{0, 2}});",
        "map-non-entry-source": (
            f"(void)cljonic::core::{operation}(cljonic::Map<int, int, 4>{{}}, cljonic::Vector<int, 4>{{1, 2}});"
        ),
        "map-mismatched-entry-source": (
            f"(void)cljonic::core::{operation}(cljonic::Map<long, int, 4>{{}}, "
            "cljonic::Vector<cljonic::MapEntry<int, int>, 1>{cljonic::MapEntry{1, 2}});"
        ),
    }.items():
        materialization["diagnostic_cases"][label] = (
            statement,
            "expected a Vector, Set, Map, Queue, or String destination and a compatible cljonic collection or producer source",
        )
    for label, statement in {
        "set-destination": f"(void)cljonic::core::{operation}(cljonic::Set<int, 4>{{}}, cljonic::Range<int>{{0, 2}});",
        "queue-destination": f"(void)cljonic::core::{operation}(cljonic::Queue<int, 4>{{}}, cljonic::Range<int>{{0, 2}});",
        "map-destination": (
            f"(void)cljonic::core::{operation}(cljonic::Map<int, int, 4>{{}}, "
            "cljonic::Map<int, int, 4>{cljonic::MapEntry{1, 2}});"
        ),
        "map-entry-producer": (
            f"(void)cljonic::core::{operation}(cljonic::Map<int, int, 4>{{}}, cljonic::core::repeat(3, cljonic::MapEntry{{1, 2}}));"
        ),
        "string-destination": (
            f'(void)cljonic::core::{operation}(cljonic::String<4>{{}}, cljonic::String<4>{{"ab"}});'
        ),
        "string-vector-char-source": (
            f"(void)cljonic::core::{operation}(cljonic::String<4>{{}}, cljonic::Vector<char, 2>{{'a', 'b'}});"
        ),
        "set-widening-source": (
            f"(void)cljonic::core::{operation}(cljonic::Set<long long, 4>{{}}, cljonic::Vector<short, 2>{{short{{1}}}});"
        ),
        "queue-widening-source": (
            f"(void)cljonic::core::{operation}(cljonic::Queue<long long, 4>{{}}, cljonic::Range<int>{{0, 2}});"
        ),
        "zero-capacity-map": (
            f"(void)cljonic::core::{operation}(cljonic::Map<int, int, 0>{{}}, cljonic::core::repeat(0, cljonic::MapEntry{{1, 2}}));"
        ),
    }.items():
        materialization["pass_cases"][label] = statement


def build_source(header: str, body: str) -> str:
    return "\n".join((f'#include "{header}"', "int main() {", f"  {body}", "  return 0;", "}"))


def compile_source(compiler: list[str], include_dir: str, source: str) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [*compiler, "-std=c++23", "-fsyntax-only", "-I", include_dir, "-x", "c++", "-"],
        input=source,
        text=True,
        capture_output=True,
        check=False,
    )


def normalized(text: str) -> str:
    return re.sub(r"\s+", " ", text)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--primitive", choices=PRIMITIVES)
    parser.add_argument("--list-primitives", action="store_true")
    args = parser.parse_args()
    if args.list_primitives:
        print("\n".join(PRIMITIVES))
        return 0
    compiler = os.environ.get("CXX", "c++").split()
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    configurations = (
        ("modular", os.path.join(root, "src"), "cljonic-core.hpp"),
        ("single-header", root, "cljonic.hpp"),
    )
    failures: list[str] = []
    tasks: list[tuple[str, str, str, str, str, bool, str | None]] = []

    for configuration, include_dir, header in configurations:
        for primitive, cases in PRIMITIVES.items():
            if args.primitive and primitive != args.primitive:
                continue
            anchor = cases["diagnostic_anchor"]
            for name, (body, message) in cases["diagnostic_cases"].items():
                tasks.append((configuration, primitive, name, include_dir, header, False, build_source(header, body)))
            for name, body in cases["pass_cases"].items():
                tasks.append((configuration, primitive, name, include_dir, header, True, build_source(header, body)))

    try:
        workers = int(os.environ.get("VALIDATION_JOBS", "0"))
    except ValueError:
        workers = 0
    if workers < 1:
        workers = max(1, os.cpu_count() or 1)

    def run_task(task: tuple[str, str, str, str, str, bool, str]) -> list[str]:
        configuration, primitive, name, include_dir, header, is_pass, source = task
        result = compile_source(compiler, include_dir, source)
        task_failures: list[str] = []
        if is_pass:
            if result.returncode != 0:
                task_failures.append(f"{configuration}/{primitive}/{name}: expected to compile, but failed")
        else:
            if result.returncode == 0:
                task_failures.append(f"{configuration}/{primitive}/{name}: expected compile failure, but compiled")
            else:
                cases = PRIMITIVES[primitive]
                anchor = cases["diagnostic_anchor"]
                _, message = cases["diagnostic_cases"][name]
                output = normalized(result.stdout + result.stderr)
                if anchor not in output or normalized(message) not in output:
                    task_failures.append(f"{configuration}/{primitive}/{name}: targeted diagnostic content not reported")
        return task_failures

    if args.primitive:
        for task in tasks:
            failures.extend(run_task(task))
    else:
        with ThreadPoolExecutor(max_workers=workers) as executor:
            futures = [executor.submit(run_task, task) for task in tasks]
            for future in as_completed(futures):
                failures.extend(future.result())

    if failures:
        print("primitive-compile-fail:failures:")
        print("\n".join(f"  {failure}" for failure in failures))
        return 1

    print("primitive-compile-fail:ok")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())