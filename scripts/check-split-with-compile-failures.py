#!/usr/bin/env python3

from __future__ import annotations

import os
import subprocess


FAILURES = {
    "scalar-source": "(void)cljonic::core::split_with([](int n) noexcept { return n < 3; }, 1);",
    "standard-range": (
        "(void)cljonic::core::split_with("
        "[](int n) noexcept { return n < 3; }, std::array<int, 4>{1, 2, 3, 4});"),
    "map-entry-source": (
        "(void)cljonic::core::split_with("
        "[](cljonic::MapEntry<int, int>) noexcept { return true; }, "
        "cljonic::MapEntry<int, int>{1, 2});"),
    "zero-arity": "(void)cljonic::core::split_with();",
    "too-many-arguments": (
        "(void)cljonic::core::split_with("
        "[](int n) noexcept { return n < 3; }, cljonic::core::vector(1, 2), 3);"),
    "throwing-predicate": (
        "(void)cljonic::core::split_with([](int n) { return n < 3; }, "
        "cljonic::core::vector(1, 2));"),
    "non-bool-predicate": (
        "(void)cljonic::core::split_with([](int n) noexcept { return n; }, "
        "cljonic::core::vector(1, 2));"),
}

PASSES = {
    "vector": (
        "(void)cljonic::core::split_with("
        "[](int n) noexcept { return n < 3; }, cljonic::core::vector(1, 2, 3));"),
    "nested-producer": (
        "(void)cljonic::core::split_with("
        "[](int n) noexcept { return n < 3; }, "
        "cljonic::core::take_nth(2, cljonic::core::vector(1, 2, 3, 4, 5, 6)));"),
    "producer": (
        "(void)cljonic::core::split_with("
        "[](int n) noexcept { return n < 3; }, cljonic::core::range(1, 6));"),
}


def compile_case(compiler: list[str], include_dir: str, header: str, body: str) -> tuple[bool, str]:
    source = "\n".join((
        "#include <array>",
        f'#include "{header}"',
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
    compiler = os.environ.get("CXX", "c++").split()
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    failures: list[str] = []
    for configuration, include_dir, header in (
        ("modular", os.path.join(root, "src"), "cljonic-core.hpp"),
        ("single-header", root, "cljonic.hpp"),
    ):
        for name, body in FAILURES.items():
            passed, stderr = compile_case(compiler, include_dir, header, body)
            if passed:
                failures.append(f"{configuration}/{name}: expected rejection")
            elif "cljonic::split_with:" not in stderr:
                failures.append(f"{configuration}/{name}: missing targeted diagnostic")
        for name, body in PASSES.items():
            passed, stderr = compile_case(compiler, include_dir, header, body)
            if not passed:
                failures.append(f"{configuration}/{name}: admitted call rejected: {stderr.strip()}")
    if failures:
        print("split-with-compile-fail:failures:")
        print("\n".join(f"  {failure}" for failure in failures))
        return 1
    print("split-with-compile-fail:ok")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
