#!/usr / bin / env python3
"""Verify integral numeric predicates reject unsupported operands."""

from __future__ import annotations

import os
import subprocess
import sys


APIS = ("is_zero", "is_positive", "is_negative", "is_even", "is_odd")


def build_source(header: str, body: str) -> str:
    return "\n".join(
        (
            f'#include "{header}"',
            "#include <cstddef>",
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


def main() -> int:
    selected = sys.argv[1:] if sys.argv[1:] else list(APIS)
    invalid = [api for api in selected if api not in APIS]
    if invalid:
        print(f"numeric-predicates-compile-fail:unknown-api:{','.join(invalid)}")
        return 2

    compiler = os.environ.get("CXX", "c++").split()
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    configurations = (
        ("modular", os.path.join(root, "src"), "cljonic-core.hpp"),
        ("single-header", root, "cljonic.hpp"),
    )
    failures: list[str] = []

    unsupported_cases = (
        ("boolean", "true"),
        ("character", "'A'"),
        ("floating", "1.5"),
        ("pointer", "static_cast<int*>(nullptr)"),
        ("enum", "([] { enum class Example : int { zero }; return Example::zero; })()"),
        ("byte", "std::byte{0}"),
        ("zero-arguments", ""),
        ("multiple-arguments", "1, 2"),
    )

    for api in selected:
        header = f"cljonic-{api}.hpp"
        for configuration, include_dir, _header in configurations:
            for name, value in unsupported_cases:
                body = f"(void)cljonic::core::{api}({value});"
                include_header = header if configuration == "modular" else "cljonic.hpp"
                result = compile_source(compiler, include_dir, build_source(include_header, body))
                if result.returncode == 0:
                    failures.append(f"{api}/{configuration}/{name}: expected compile failure, but compiled")
                    continue

    if failures:
        print("numeric-predicates-compile-fail:failures:")
        print("\n".join(f"  {failure}" for failure in failures))
        return 1

    print("numeric-predicates-compile-fail:ok")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
