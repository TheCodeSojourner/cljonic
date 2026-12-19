#!/usr/bin/env python3
"""Verify second rejects invalid arity and unsupported domains."""

from __future__ import annotations

import os
import re
import subprocess


DIAGNOSTIC_CASES = {
    "zero-arguments": ("(void)cljonic::core::second();", "cljonic::second"),
    "multiple-arguments": (
        "(void)cljonic::core::second(cljonic::core::vector(1, 2), cljonic::core::vector(3));",
        "cljonic::second",
    ),
    "scalar-outer": ("(void)cljonic::core::second(1);", "cljonic::second"),
    "external-range": (
        "int values[] = {1, 2}; (void)cljonic::core::second(values);",
        "cljonic::second",
    ),
    "empty-tuple": (
        "(void)cljonic::core::second(std::tuple<>{});",
        "cljonic::second",
    ),
    "one-element-tuple": (
        "(void)cljonic::core::second(std::tuple<int>{1});",
        "cljonic::second",
    ),
    "unsupported-pair-member": (
        "(void)cljonic::core::second(std::pair<std::string, int>{\"x\", 1});",
        "cljonic::second",
    ),
    "unsupported-tuple-member": (
        "(void)cljonic::core::second(std::tuple<std::string, int>{\"x\", 1});",
        "cljonic::second",
    ),
}


def build_source(header: str, body: str) -> str:
    return "\n".join(
        (
            f'#include "{header}"',
            '#include <string>',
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
        for name, (body, _) in DIAGNOSTIC_CASES.items():
            result = compile_source(compiler, include_dir, build_source(header, body))
            if result.returncode == 0:
                failures.append(f"{configuration}/{name}: expected compile failure, but compiled")
                continue
            output = normalized(result.stdout + result.stderr)
            if "second" not in output:
                failures.append(f"{configuration}/{name}: targeted rejection diagnostic content not reported")

    if failures:
        print("second-compile-fail:failures:")
        print("\n".join(f"  {failure}" for failure in failures))
        return 1

    print("second-compile-fail:ok")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
