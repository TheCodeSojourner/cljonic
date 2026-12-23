#!/usr/bin/env python3
"""Verify flatten rejects unsupported sources and invalid arity."""

from __future__ import annotations

import os
import subprocess


FAILURE_CASES = {
    "zero-arguments": "(void)cljonic::core::flatten();",
    "multiple-arguments": (
        "(void)cljonic::core::flatten(cljonic::core::vector(cljonic::core::vector(1)), "
        "cljonic::core::vector(cljonic::core::vector(2)));"
    ),
    "scalar-top-level": "(void)cljonic::core::flatten(1);",
    "map-source": "(void)cljonic::core::flatten(cljonic::core::hash_map<int, int, 2>());",
    "set-source": "(void)cljonic::core::flatten(cljonic::core::hash_set<int, 2>());",
    "map-entry-source": "(void)cljonic::core::flatten(cljonic::core::map_entry(1, 2));",
    "standard-vector-source": "(void)cljonic::core::flatten(std::vector<int>{1, 2});",
    "array-source": "(void)cljonic::core::flatten(std::array<int, 2>{1, 2});",
    "unsupported-nested-map": (
        "(void)cljonic::core::flatten(cljonic::core::vector("
        "cljonic::core::hash_map<int, int, 2>()));"
    ),
}

PASS_CASES = {
    "nested-vector": (
        "cljonic::Vector<cljonic::Vector<int, 2>, 2> nested{"
        "cljonic::Vector<int, 2>{1, 2}, cljonic::Vector<int, 2>{3, 0}};"
        "(void)cljonic::core::flatten(nested);"
    ),
    "string": "(void)cljonic::core::flatten(cljonic::core::string<4>(\"ab\"));",
    "nested-string": (
        "(void)cljonic::core::flatten("
        "cljonic::core::vector(cljonic::core::string<4>(\"ab\")));"
    ),
    "range-source": "(void)cljonic::core::flatten(cljonic::core::range(1, 4));",
    "interleave-nested-source": (
        "(void)cljonic::core::flatten(cljonic::core::interleave("
        "cljonic::Vector<cljonic::Vector<int, 1>, 2>{"
        "cljonic::Vector<int, 1>{1}, cljonic::Vector<int, 1>{2}}, "
        "cljonic::Vector<cljonic::Vector<int, 1>, 2>{"
        "cljonic::Vector<int, 1>{3}, cljonic::Vector<int, 1>{4}}));"
    ),
}


def compile_case(compiler: list[str], include_dir: str, header: str, body: str) -> tuple[bool, str]:
    source = "\n".join(
        (
            "#include <array>",
            "#include <vector>",
            f'#include "{header}"',
            "int main() {",
            f"  {body}",
            "  return 0;",
            "}",
        )
    )
    result = subprocess.run(
        [*compiler, "-std=c++23", "-fsyntax-only", "-I", include_dir, "-x", "c++", "-"],
        input=source,
        text=True,
        capture_output=True,
        check=False,
    )
    return result.returncode == 0, result.stderr


def main() -> int:
    compiler = os.environ.get("CXX", "c++").split()
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    failures: list[str] = []

    for configuration, include_dir, header in (
        ("modular", os.path.join(root, "src"), "cljonic-core.hpp"),
        ("single-header", root, "cljonic.hpp"),
    ):
        for name, body in FAILURE_CASES.items():
            passed, stderr = compile_case(compiler, include_dir, header, body)
            if passed:
                failures.append(f"{configuration}/{name}: expected rejection, but compiled")
            elif "cljonic::flatten:" not in stderr:
                failures.append(f"{configuration}/{name}: missing targeted flatten diagnostic")
        for name, body in PASS_CASES.items():
            passed, stderr = compile_case(compiler, include_dir, header, body)
            if not passed:
                failures.append(f"{configuration}/{name}: admitted call rejected: {stderr.strip()}")

    if failures:
        print("flatten-compile-fail:failures:")
        print("\n".join(f"  {failure}" for failure in failures))
        return 1

    print("flatten-compile-fail:ok")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
