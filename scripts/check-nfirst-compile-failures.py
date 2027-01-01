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
}


def build_source() -> str:
    return "\n".join(
        (
            "#include <cljonic-nfirst.hpp>",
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
        if "nfirst" not in output:
            failures.append(f"{name}: targeted rejection diagnostic content not reported")

    if failures:
        print("nfirst-compile-fail:failures:")
        print("\n".join(f"  {failure}" for failure in failures))
        return 1

    print("nfirst-compile-fail:ok")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
