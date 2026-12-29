#!/usr/bin/env python3
"""Verify keep_indexed admission and targeted rejections in modular and single-header builds."""

from __future__ import annotations

import os
import re
import subprocess

PASSES = {
    "vector": "(void)cljonic::core::keep_indexed(cljonic_keep_indexed_even, cljonic::Vector<int, 2>{1, 2});",
    "range": "(void)cljonic::core::keep_indexed(cljonic_keep_indexed_even, cljonic::Range<int>{1, 3, 1});",
}

FAILURES = {
    "std-vector": "(void)cljonic::core::keep_indexed(cljonic_keep_indexed_even, std::vector<int>{1, 2});",
    "scalar-source": "(void)cljonic::core::keep_indexed(cljonic_keep_indexed_even, 1);",
    "wrong-arity": "(void)cljonic::core::keep_indexed(cljonic_keep_indexed_even);",
    "throwing-transformer": "(void)cljonic::core::keep_indexed(cljonic_keep_indexed_throwing, cljonic::Vector<int, 2>{});",
    "wrong-return": "(void)cljonic::core::keep_indexed(cljonic_keep_indexed_wrong_return, cljonic::Vector<int, 2>{});",
    "wrong-index-type": "(void)cljonic::core::keep_indexed(cljonic_keep_indexed_int_index, cljonic::Vector<int, 2>{});",
}

PREAMBLE = r"""
constexpr auto cljonic_keep_indexed_even =
    [](const std::size_t, const int value) noexcept {
        return cljonic::core::is_even(value) ? cljonic::TryResult{value, true}
                                             : cljonic::TryResult<int>{int{}, false};
    };
auto cljonic_keep_indexed_throwing =
    [](const std::size_t, const int value) { return cljonic::TryResult{value, true}; };
constexpr auto cljonic_keep_indexed_wrong_return =
    [](const std::size_t, const int value) noexcept { return value; };
constexpr auto cljonic_keep_indexed_int_index =
    [](const int, const int value) noexcept {
        return cljonic::TryResult{value, true};
    };
"""

DIAGNOSTIC = "cljonic::keep_indexed:"


def compile_case(compiler: list[str], include_dir: str, header: str, body: str) -> tuple[bool, str]:
    source = "\n".join((
        "#include <vector>",
        f'#include "{header}"',
        PREAMBLE,
        "int main() {",
        f"  {body}",
        "  return 0;",
        "}",
    ))
    result = subprocess.run(
        [*compiler, "-std=c++23", "-fsyntax-only", "-I", include_dir, "-x", "c++", "-"],
        input=source,
        text=True,
        capture_output=True,
        check=False,
    )
    return result.returncode == 0, re.sub(r"\s+", " ", result.stdout + result.stderr)


def main() -> int:
    compiler = os.environ.get("CXX", "c++").split()
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    failures: list[str] = []
    for configuration, include_dir, header in (
        ("modular", os.path.join(root, "src"), "cljonic-core.hpp"),
        ("single-header", root, "cljonic.hpp"),
    ):
        for name, body in PASSES.items():
            succeeded, output = compile_case(compiler, include_dir, header, body)
            if not succeeded:
                failures.append(f"{configuration}/{name}: expected success: {output}")
        for name, body in FAILURES.items():
            succeeded, output = compile_case(compiler, include_dir, header, body)
            if succeeded:
                failures.append(f"{configuration}/{name}: expected compile failure")
            elif DIAGNOSTIC not in output:
                failures.append(f"{configuration}/{name}: targeted diagnostic missing: {output}")
    if failures:
        print("keep-indexed-compile-fail:failures:")
        print("\n".join(f"  {failure}" for failure in failures))
        return 1
    print("keep-indexed-compile-fail:ok")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
