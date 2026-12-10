#!/usr/bin/env python3
"""Verify Fnil rejects invalid arity, copy, conversion, and invocation contracts."""

from __future__ import annotations

import os
import re
import subprocess


DIAGNOSTIC_CASES = {
    "zero-replacements": (
        "constexpr auto sum = [](int left, int right) noexcept { return left + right; }; "
        "(void)cljonic::core::fnil(sum);",
        "cljonic::fnil:",
        "expected at least one replacement",
    ),
    "throwing-copy-callable": (
        "struct ThrowingCallable { "
        "ThrowingCallable() noexcept = default; "
        "ThrowingCallable(const ThrowingCallable&) {} "
        "int operator()(int value) const noexcept { return value; } }; "
        "(void)cljonic::core::fnil(ThrowingCallable{}, 1);",
        "cljonic::fnil:",
        "nothrow copy constructible",
    ),
    "throwing-copy-replacement": (
        "struct ThrowingReplacement { "
        "ThrowingReplacement() noexcept = default; "
        "ThrowingReplacement(const ThrowingReplacement&) {} }; "
        "(void)cljonic::core::fnil([](ThrowingReplacement) noexcept {}, ThrowingReplacement{});",
        "cljonic::fnil:",
        "nothrow copy constructible",
    ),
    "replacement-overflow": (
        "constexpr auto unary = [](int) noexcept { return 1; }; "
        "(void)cljonic::core::fnil(unary, 1, 2);",
        "cljonic::fnil:",
        "replacement count",
    ),
    "incompatible-replacement": (
        "constexpr auto accepts_int = [](int) noexcept { return 1; }; "
        "(void)cljonic::core::fnil(accepts_int, 1.5);",
        "cljonic::fnil:",
        "safe conversions",
    ),
    "incompatible-invocation": (
        "constexpr auto unary = [](int) noexcept { return 1; }; "
        "(void)cljonic::core::fnil(unary, 1)(true);",
        "cljonic::fnil:",
        "callable arguments",
    ),
}


def build_source(header: str, body: str) -> str:
    return "\n".join(
        (
            f'#include "{header}"',
            "int main() {",
            f"  {body}",
            "  return 0;",
            "}",
        )
    )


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
    compiler = os.environ.get("CXX", "c++").split()
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    configurations = (
        ("modular", os.path.join(root, "src"), "cljonic-core.hpp"),
        ("single-header", root, "cljonic.hpp"),
    )
    failures: list[str] = []

    for configuration, include_dir, header in configurations:
        for name, (body, anchor, message) in DIAGNOSTIC_CASES.items():
            result = compile_source(compiler, include_dir, build_source(header, body))
            if result.returncode == 0:
                failures.append(f"{configuration}/{name}: expected compile failure, but compiled")
                continue
            output = normalized(result.stdout + result.stderr)
            if anchor not in output or message not in output:
                failures.append(
                    f"{configuration}/{name}: targeted rejection diagnostic content not reported"
                )

    if failures:
        print("fnil-compile-fail:failures:")
        print("\n".join(f"  {failure}" for failure in failures))
        return 1

    print("fnil-compile-fail:ok")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
