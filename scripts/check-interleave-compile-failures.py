#!/usr/bin/env python3

from __future__ import annotations

import os
import subprocess


FAILURES = {
    "scalar-source": "(void)cljonic::core::interleave(1);",
    "standard-range": "(void)cljonic::core::interleave(std::array<int, 2>{1, 2});",
    "incompatible-elements": (
        "(void)cljonic::core::interleave(cljonic::core::vector(1), "
        "cljonic::core::vector(1.0));"
    ),
}

PASSES = {
    "zero": "(void)cljonic::core::interleave();",
    "vector": "(void)cljonic::core::interleave(cljonic::core::vector(1, 2), cljonic::core::vector(3, 4));",
    "producer": "(void)cljonic::core::interleave(cljonic::core::range(1, 4), cljonic::core::repeat(2, 9));",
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
            elif "cljonic::interleave:" not in stderr:
                failures.append(f"{configuration}/{name}: missing targeted diagnostic")
        for name, body in PASSES.items():
            passed, stderr = compile_case(compiler, include_dir, header, body)
            if not passed:
                failures.append(f"{configuration}/{name}: admitted call rejected: {stderr.strip()}")
    if failures:
        print("interleave-compile-fail:failures:")
        print("\n".join(f"  {failure}" for failure in failures))
        return 1
    print("interleave-compile-fail:ok")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
