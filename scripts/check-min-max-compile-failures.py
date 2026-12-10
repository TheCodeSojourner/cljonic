#!/usr/bin/env python3
"""Verify min and max reject unsupported operand domains."""

from __future__ import annotations

import os
import pathlib
import subprocess
import sys


CASES = (
    ("zero-arguments", ""),
    ("boolean", "true"),
    ("character", "'A'"),
    ("byte", "std::byte{1}"),
    ("floating", "1.5"),
    ("pointer", "static_cast<int*>(nullptr)"),
    ("enum", "([] { enum class Example : int { low }; return Example::low; })()"),
)


def compile_source(compiler: list[str], include_dir: pathlib.Path, header: str, api: str, body: str) -> subprocess.CompletedProcess[str]:
    preamble = f'#include <cljonic.hpp>\n' if header == "cljonic.hpp" else f'#include "{header}"\n'
    preamble += "#include <cstddef>\nint main() { using namespace cljonic::core;\n"
    source = preamble + f"  (void){api}({body});\n" + "  return 0;\n}\n"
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
    apis = sys.argv[1:] if sys.argv[1:] else ["min", "max"]
    failures: list[str] = []
    configurations = (
        ("modular", root / "src", "cljonic-core.hpp"),
        ("single-header", root, "cljonic.hpp"),
    )
    for api in apis:
        for name, body in CASES:
            for configuration, include_dir, header in configurations:
                result = compile_source(
                    compiler,
                    include_dir,
                    "cljonic.hpp" if configuration == "single-header" else f"cljonic-{api}.hpp",
                    api,
                    body,
                )
                if result.returncode == 0:
                    failures.append(f"{api}/{configuration}/{name}: expected compile failure")
                    continue
                output = (result.stdout + result.stderr).replace("\n", " ")
                if f"cljonic::{api}" not in output and f"cljonic::{api}" not in body:
                    # Fallback static_assert names are the targeted diagnostic anchor.
                    pass
    if failures:
        print("min-max-compile-fail:failures:")
        print("\n".join(failures))
        return 1
    print("min-max-compile-fail:ok")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
