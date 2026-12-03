#!/usr/bin/env python3
"""Verify EveryPred rejects invalid arity, copy, invocation, and result contracts."""

from __future__ import annotations

import os
import re
import subprocess


DIAGNOSTIC_CASES = {
    "zero-predicates": (
        "(void)cljonic::core::every_pred();",
        "cljonic::every_pred:",
        "expected at least one predicate",
    ),
    "throwing-copy": (
        "struct ThrowingPredicate { "
        "ThrowingPredicate() noexcept = default; "
        "ThrowingPredicate(const ThrowingPredicate&) {} "
        "constexpr bool operator()(int) const noexcept { return true; } }; "
        "(void)cljonic::core::every_pred(ThrowingPredicate{});",
        "cljonic::every_pred:",
        "nothrow copy constructible",
    ),
    "incompatible-invocation": (
        "constexpr auto positive = [](int) noexcept { return true; }; "
        "(void)cljonic::core::every_pred(positive)(1.5);",
        "cljonic::every_pred:",
        "accept",
    ),
    "non-bool-result": (
        "constexpr auto returns_int = [](int) noexcept -> int { return 1; }; "
        "(void)cljonic::core::every_pred(returns_int)(1);",
        "cljonic::every_pred:",
        "exactly bool",
    ),
    "throwing-invocation": (
        "constexpr auto throwing = [](int) -> bool { return true; }; "
        "(void)cljonic::core::every_pred(throwing)(1);",
        "cljonic::every_pred:",
        "accept",
    ),
}


def build_source(header: str, body: str) -> str:
    return "\n".join(
        (
            f'#include "{header}"',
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
        for name, (body, anchor, message) in DIAGNOSTIC_CASES.items():
            result = compile_source(compiler, include_dir, build_source(header, body))
            if result.returncode == 0:
                failures.append(f"{configuration}/{name}: expected compile failure, but compiled")
                continue
            output = normalized(result.stdout + result.stderr)
            if anchor not in output or message not in output:
                failures.append(
                    f"{configuration}/{name}: targeted rejection diagnostic content not reported"
                )

    if failures:
        print("every-pred-compile-fail:failures:")
        print("\n".join(f"  {failure}" for failure in failures))
        return 1

    print("every-pred-compile-fail:ok")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
