#!/usr/bin/env python3
"""Verify is_distinct rejection diagnostics and admitted calls."""

from __future__ import annotations

import os
import subprocess

FAILURE_CASES = {
    "zero-arguments": "(void)cljonic::core::is_distinct();",
    "float-scalar": "(void)cljonic::core::is_distinct(1.0, 1.0);",
    "float-collection": "(void)cljonic::core::is_distinct(cljonic::Vector<double, 2>{}, "
                        "cljonic::Vector<double, 2>{});",
    "standard-vector": "(void)cljonic::core::is_distinct(std::vector<int>{1}, std::vector<int>{1});",
    "standard-span": "(void)cljonic::core::is_distinct(std::span<int>{}, std::span<int>{});",
    "pointer": "int x = 0; int y = 0; (void)cljonic::core::is_distinct(&x, &y);",
    "throwing-equality": "ThrowingPixel x{}; ThrowingPixel y{}; "
                         "(void)cljonic::core::is_distinct(x, y);",
    "array": "(void)cljonic::core::is_distinct(std::array<int, 2>{1, 2}, "
             "std::array<int, 2>{1, 2});",
    "callable": "(void)cljonic::core::is_distinct([]() noexcept { return 1; }, "
                "[]() noexcept { return 1; });",
}

PASS_CASES = {
    "unary": "(void)cljonic::core::is_distinct(1);",
    "binary-equal": "(void)cljonic::core::is_distinct(1, 1);",
    "binary-distinct": "(void)cljonic::core::is_distinct(1, 2);",
    "safe-widening": "(void)cljonic::core::is_distinct(1, 1L);",
    "heterogeneous-family": "(void)cljonic::core::is_distinct(1, cljonic::Vector<int, 2>{1});",
    "variadic": "(void)cljonic::core::is_distinct(1, 2, 3);",
    "variadic-nonadjacent-equal": "(void)cljonic::core::is_distinct(1, 2, 1);",
    "sequential": "(void)cljonic::core::is_distinct(cljonic::Vector<int, 2>{1, 2}, "
                  "cljonic::Range<int>{1, 3, 1});",
}

PREAMBLE = """
struct ThrowingPixel {
    int x;
    [[nodiscard]] auto operator==(const ThrowingPixel& other) const -> bool {
        return x == other.x;
    }
};
"""


def compile_case(compiler: list[str], include_dir: str, header: str, body: str) -> tuple[bool, str]:
    source = "\n".join((
        "#include <array>",
        "#include <span>",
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
    return result.returncode == 0, result.stderr


def main() -> int:
    compiler = [os.environ.get("CXX", "c++")]
    root = os.getcwd()
    modular_header = "cljonic-core.hpp"
    single_header = "cljonic.hpp"
    failures = []

    for build_name, include_dir, header in (
        ("modular", os.path.join(root, "src"), modular_header),
        ("single", root, single_header),
    ):
        for name, body in FAILURE_CASES.items():
            passed, stderr = compile_case(compiler, include_dir, header, body)
            if passed:
                failures.append(f"{build_name}/{name}: expected rejection, but compiled")
            elif "cljonic::is_distinct:" not in stderr:
                failures.append(f"{build_name}/{name}: missing targeted diagnostic")
        for name, body in PASS_CASES.items():
            passed, stderr = compile_case(compiler, include_dir, header, body)
            if not passed:
                failures.append(f"{build_name}/{name}: admitted call rejected: {stderr.strip()}")

    if failures:
        print("\n".join(failures))
        return 1
    print("is-distinct-compile-fail:ok")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
