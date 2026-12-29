#!/usr/bin/env python3
"""Compile-failure gate for the map_indexed free function."""

import os
import subprocess

FAILURES = {
    "zero-arity": "(void)cljonic::core::map_indexed();",
    "wrong-source": "(void)cljonic::core::map_indexed([](const auto, int) noexcept { return 0; }, std::vector<int>{1});",
    "throwing-callback": "(void)cljonic::core::map_indexed([](const auto, int) { return 0; }, cljonic::Vector<int, 2>{});",
    "unstorable-result": "(void)cljonic::core::map_indexed([](const auto, int) noexcept { return std::string{\"x\"}; }, cljonic::Vector<int, 2>{});",
}

PASSES = {
    "vector": "(void)cljonic::core::map_indexed([](const auto i, int v) noexcept { return static_cast<decltype(v)>(i) + v; }, cljonic::Vector<int, 3>{1, 2, 3});",
    "range": "(void)cljonic::core::map_indexed([](const auto i, int v) noexcept { return static_cast<decltype(v)>(i) + v; }, cljonic::Range<int>{1, 4, 1});",
    "generic": "(void)cljonic::core::map_indexed([](auto i, auto v) noexcept { return i + v; }, cljonic::Vector<int, 3>{1, 2, 3});",
}


def compile_case(compiler, include_dir, header, body):
    source = "\n".join((
        "#include <string>",
        "#include <vector>",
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
    return result.returncode == 0


def main():
    compiler = os.environ.get("CXX", "c++").split()
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    configurations = (
        ("modular", os.path.join(root, "src"), "cljonic-core.hpp"),
        ("single-header", root, "cljonic.hpp"),
    )
    failures = []
    for name, include_dir, header in configurations:
        for case_name, body in FAILURES.items():
            if compile_case(compiler, include_dir, header, body):
                failures.append(f"{name}/{case_name}: expected compile failure")
        for case_name, body in PASSES.items():
            if not compile_case(compiler, include_dir, header, body):
                failures.append(f"{name}/{case_name}: expected compile pass")
    if failures:
        print("map-indexed-compile-fail:failures:")
        print("\n".join(f"  {failure}" for failure in failures))
        return 1
    print("map-indexed-compile-fail:ok")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
