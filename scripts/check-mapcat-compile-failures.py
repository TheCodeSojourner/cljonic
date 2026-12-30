#!/usr/bin/env python3

from __future__ import annotations

import os
import subprocess


FAILURES = {
    "missing-source": "(void)cljonic::core::mapcat([](const auto value) noexcept { return cljonic::core::vector(value); });",
    "scalar-source": "(void)cljonic::core::mapcat([](const auto value) noexcept { return cljonic::core::vector(value); }, 1);",
    "scalar-result": "(void)cljonic::core::mapcat([](const auto value) noexcept { return value; }, cljonic::core::vector(1));",
    "throwing-callback": "(void)cljonic::core::mapcat([](const auto value) { return cljonic::core::vector(value); }, cljonic::core::vector(1));",
}

PASSES = {
    "vector-result": "(void)cljonic::core::mapcat([](const auto value) noexcept { return cljonic::core::vector(value, cljonic::core::add(value, 1)); }, cljonic::core::vector(1, 2));",
    "producer-result": "(void)cljonic::core::mapcat([](const auto value) noexcept { return cljonic::core::repeat(2, value); }, cljonic::core::range(1, 3));",
    "multi-source": "(void)cljonic::core::mapcat([](const auto lhs, const auto rhs) noexcept { return cljonic::core::vector(lhs, rhs); }, cljonic::core::vector(1, 2), cljonic::core::vector(10, 20));",
}


def compile_case(compiler: list[str], include_dir: str, header: str, body: str) -> tuple[bool, str]:
    source = "\n".join((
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
            elif "cljonic::mapcat:" not in stderr:
                failures.append(f"{configuration}/{name}: missing targeted diagnostic")
        for name, body in PASSES.items():
            passed, stderr = compile_case(compiler, include_dir, header, body)
            if not passed:
                failures.append(f"{configuration}/{name}: admitted call rejected: {stderr.strip()}")
    if failures:
        print("mapcat-compile-fail:failures:")
        print("\n".join(f"  {failure}" for failure in failures))
        return 1
    print("mapcat-compile-fail:ok")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
