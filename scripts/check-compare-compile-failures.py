#!/usr/bin/env python3
"""Verify compare rejects unsupported operand domains with a targeted diagnostic."""

from __future__ import annotations

import os
import pathlib
import shlex
import subprocess
import sys


CASES = {
    "zero-arguments": ("cljonic::core::compare();", "cljonic::compare"),
    "three-arguments": ("cljonic::core::compare(1, 2, 3);", "cljonic::compare"),
    "integer-float": ("cljonic::core::compare(1, 1.0);", "cljonic::compare"),
    "boolean-integer": ("cljonic::core::compare(false, 1);", "cljonic::compare"),
    "character-integer": ("cljonic::core::compare('a', 1);", "cljonic::compare"),
    "signed-character": ("signed char a = 'a'; signed char b = 'b'; (void)cljonic::core::compare(a, b);", "cljonic::compare"),
    "unsigned-character": ("unsigned char a = 'a'; unsigned char b = 'b'; (void)cljonic::core::compare(a, b);", "cljonic::compare"),
    "map-entry": ("(void)cljonic::core::compare(cljonic::MapEntry<int, int>{1, 2}, cljonic::MapEntry<int, int>{1, 3});", "cljonic::compare"),
    "map": ("(void)cljonic::core::compare(cljonic::Map<int, int, 4>{}, cljonic::Map<int, int, 4>{});", "cljonic::compare"),
    "set": ("(void)cljonic::core::compare(cljonic::Set<int, 4>{}, cljonic::Set<int, 4>{});", "cljonic::compare"),
    "string-int-sequence": ("(void)cljonic::core::compare(cljonic::core::string(\"abc\"), cljonic::Vector<int, 4>{97, 98, 99});",
                            "requires exactly two admitted scalar, sequential, String, or Variant operands"),
    "float": ("(void)cljonic::core::compare(1.0, 2.0);", "cljonic::compare"),
    "pointer": ("int x = 1, y = 2; (void)cljonic::core::compare(&x, &y);", "cljonic::compare"),
    "std-variant": ("std::variant<int, long> x{1}, y{2L}; (void)cljonic::core::compare(x, y);", "cljonic::compare"),
    "greater-zero-arguments": ("cljonic::core::greater();", "cljonic::greater"),
    "greater-float": ("(void)cljonic::core::greater(1.0, 2.0);", "cljonic::greater"),
    "greater-incompatible-variadic": ("(void)cljonic::core::greater(3, 2, 1.0);", "cljonic::greater"),
    "greater_equal-zero-arguments": ("cljonic::core::greater_equal();", "cljonic::greater_equal"),
    "greater_equal-float": ("(void)cljonic::core::greater_equal(1.0, 2.0);", "cljonic::greater_equal"),
    "less-zero-arguments": ("cljonic::core::less();", "cljonic::less"),
    "less-float": ("(void)cljonic::core::less(1.0, 2.0);", "cljonic::less"),
    "less-incompatible-variadic": ("(void)cljonic::core::less(1, 2, 3.0);", "cljonic::less"),
    "less_equal-zero-arguments": ("cljonic::core::less_equal();", "cljonic::less_equal"),
    "less_equal-float": ("(void)cljonic::core::less_equal(1.0, 2.0);", "cljonic::less_equal"),
}


def compile_source(compiler: list[str], include_dir: pathlib.Path, header: str, body: str) -> subprocess.CompletedProcess[str]:
    preamble = '#include <variant>\n#include <cljonic.hpp>\nusing namespace cljonic;\nusing namespace cljonic::core;\n'
    if header != "cljonic.hpp":
        preamble = '#include <variant>\n#include "cljonic-core.hpp"\nusing namespace cljonic;\nusing namespace cljonic::core;\n'
    source = preamble + "int main() { " + body + " return 0; }\n"
    return subprocess.run(
        [*compiler, "-std=c++23", "-fsyntax-only", "-I", str(include_dir), "-x", "c++", "-"],
        input=source,
        text=True,
        capture_output=True,
        check=False,
    )


def main() -> int:
    root = pathlib.Path(__file__).resolve().parent.parent
    compiler = shlex.split(os.environ.get("CXX", "c++"))
    failures: list[str] = []
    configurations = (
        ("modular", root / "src", "cljonic-core.hpp"),
        ("single-header", root, "cljonic.hpp"),
    )
    for name, include_dir, header in configurations:
        for case_name, (body, message) in CASES.items():
            result = compile_source(compiler, include_dir, header, body)
            if result.returncode == 0:
                failures.append(f"{name}/{case_name}: expected compile failure")
                continue
            if case_name in {"zero-arguments", "three-arguments"}:
                continue
            output = (result.stdout + result.stderr).replace("\n", " ")
            if message not in output:
                failures.append(f"{name}/{case_name}: targeted diagnostic missing")
    if failures:
        print("compare-compile-fail:failures:")
        print("\n".join(failures))
        return 1
    print("compare-compile-fail:ok")
    return 0


if __name__ == "__main__":
    sys.exit(main())
