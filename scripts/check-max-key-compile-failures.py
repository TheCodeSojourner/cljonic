#!/usr/bin/env python3
"""Verify max_key rejects unsupported key and candidate domains."""

from __future__ import annotations

import os
import pathlib
import subprocess
import sys


CASES = (
    ("zero-candidates", "[]"),
    ("floating-key", "[](const int value) noexcept { return cljonic::core::mult(value, 1.5); }, 1, 2"),
    ("boolean-key", "[](const int value) noexcept { return value > 0; }, 1, 2"),
    ("throwing-key", "[](const int value) { return value; }, 1, 2"),
)


def compile_source(compiler: list[str], root: pathlib.Path, header: str, body: str) -> subprocess.CompletedProcess[str]:
    include_dir = root if header == "cljonic.hpp" else root / "src"
    source = (
        f"#include <{header}>\n"
        "#include <cstddef>\n"
        "int main() { using namespace cljonic::core;\n"
        f"  (void)max_key({body});\n"
        "  return 0;\n}\n"
    )
    return subprocess.run(
        [*compiler, "-std=c++23", "-fsyntax-only", "-I", str(include_dir), "-x", "c++", "-"],
        input=source,
        text=True,
        capture_output=True,
        check=False,
    )


def main() -> int:
    root = pathlib.Path(__file__).resolve().parent.parent
    compiler = os.environ.get("CXX", "c++").split()
    failures: list[str] = []
    for name, body in CASES:
        for header in ("cljonic.hpp", "cljonic-core.hpp"):
            result = compile_source(compiler, root, header, body)
            if result.returncode == 0:
                failures.append(f"{header}/{name}: expected compile failure")
    if failures:
        print("max-key-compile-fail:failures:")
        print("\n".join(failures))
        return 1
    print("max-key-compile-fail:ok")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
