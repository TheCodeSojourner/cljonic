#!/usr/bin/env python3
"""Verify nfirst rejects invalid arity and unsupported domains."""

from __future__ import annotations

import os
import re
import subprocess


DIAGNOSTIC_CASES = {
    "zero-arguments": ("(void)cljonic::core::nfirst();", "cljonic::nfirst"),
    "multiple-arguments": (
        "(void)cljonic::core::nfirst(cljonic::core::vector(1), cljonic::core::vector(2));",
        "cljonic::nfirst",
    ),
    "scalar-outer": ("(void)cljonic::core::nfirst(1);", "cljonic::nfirst"),
    "scalar-inner": (
        "(void)cljonic::core::nfirst(cljonic::core::vector(1, 2));",
        "cljonic::nfirst",
    ),
    "external-range": (
        "cljonic::Vector<int, 2> values[] = {cljonic::vector(1, 2)};"
        "(void)cljonic::core::nfirst(values);",
        "cljonic::nfirst",
    ),
    "has-nfirst-scalar-outer": (
        "(void)cljonic::core::has_nfirst(1);",
        "cljonic::has_nfirst",
    ),
    "try-nfirst-scalar-outer": (
        "(void)cljonic::core::try_nfirst(1);",
        "cljonic::try_nfirst",
    ),
    "try-nfirst-scalar-inner-collection": (
        "(void)cljonic::core::try_nfirst(cljonic::core::vector(1, 2));",
        "cljonic::try_nfirst",
    ),
    "try-nfirst-scalar-inner-producer": (
        "(void)cljonic::core::try_nfirst(cljonic::core::repeat(3, 7));",
        "cljonic::try_nfirst",
    ),
    "try-nfirst-scalar-map-entry-key": (
        "(void)cljonic::core::try_nfirst(cljonic::core::map_entry(1, 2));",
        "cljonic::try_nfirst",
    ),
    "try-nfirst-scalar-pair-first": (
        "(void)cljonic::core::try_nfirst(std::pair<int, int>{1, 2});",
        "cljonic::try_nfirst",
    ),
    "try-nfirst-scalar-tuple-first": (
        "(void)cljonic::core::try_nfirst(std::tuple<int, int>{1, 2});",
        "cljonic::try_nfirst",
    ),
    "nfirst-scalar-pair-first": (
        "(void)cljonic::core::nfirst(std::pair<int, int>{1, 2});",
        "cljonic::nfirst",
    ),
    "nfirst-scalar-tuple-first": (
        "(void)cljonic::core::nfirst(std::tuple<int, int>{1, 2});",
        "cljonic::nfirst",
    ),
    "has-nfirst-scalar-inner-collection": (
        "(void)cljonic::core::has_nfirst(cljonic::core::vector(1, 2));",
        "cljonic::has_nfirst",
    ),
    "has-nfirst-scalar-inner-producer": (
        "(void)cljonic::core::has_nfirst(cljonic::core::repeat(3, 7));",
        "cljonic::has_nfirst",
    ),
    "has-nfirst-scalar-map-entry-key": (
        "(void)cljonic::core::has_nfirst(cljonic::core::map_entry(1, 2));",
        "cljonic::has_nfirst",
    ),
    "has-nfirst-scalar-pair-first": (
        "(void)cljonic::core::has_nfirst(std::pair<int, int>{1, 2});",
        "cljonic::has_nfirst",
    ),
    "has-nfirst-scalar-tuple-first": (
        "(void)cljonic::core::has_nfirst(std::tuple<int, int>{1, 2});",
        "cljonic::has_nfirst",
    ),
}


def build_source() -> str:
    return "\n".join(
        (
            "#include <cljonic-nfirst.hpp>",
            "#include <cljonic-has-nfirst.hpp>",
            "#include <cljonic-try-nfirst.hpp>",
            "int main() {",
            "  {body}",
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
    failures: list[str] = []

    for name, (body, message) in DIAGNOSTIC_CASES.items():
        source = build_source().replace("{body}", body)
        result = compile_source(compiler, os.path.join(root, "src"), source)
        if result.returncode == 0:
            failures.append(f"{name}: expected compile failure, but compiled")
            continue
        output = normalized(result.stdout + result.stderr)
        if message not in output:
            failures.append(f"{name}: targeted rejection diagnostic {message} not reported")

    if failures:
        print("nfirst-compile-fail:failures:")
        print("\n".join(f"  {failure}" for failure in failures))
        return 1

    print("nfirst-compile-fail:ok")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
