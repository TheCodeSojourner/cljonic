#!/ usr / bin / env python3
"""Verify complement rejects invalid arity, copy, and invocation contracts."""

from __future__ import annotations

import os
import re
import subprocess


DIAGNOSTIC_CASES = {
    "zero-arguments": (
        "(void)cljonic::core::complement();",
        "cljonic::complement:",
        "expected exactly one predicate",
    ),
    "multiple-predicates": (
        "(void)cljonic::core::complement([](int) noexcept { return true; }, "
        "[](int) noexcept { return false; });",
        "cljonic::complement:",
        "expected exactly one predicate",
    ),
    "throwing-copy": (
        "struct ThrowingPredicate { "
        "ThrowingPredicate() noexcept = default; "
        "ThrowingPredicate(const ThrowingPredicate&) {} "
        "constexpr bool operator()(int) const noexcept { return true; } }; "
        "(void)cljonic::core::complement(ThrowingPredicate{});",
        "cljonic::complement:",
        "predicate must be nothrow copy constructible",
    ),
    "incompatible-arguments": (
        "constexpr auto positive = [](int value) noexcept { return value > 0; }; "
        "(void)cljonic::core::complement(positive)(1.5);",
        "cljonic::complement:",
        "predicate must accept the invocation arguments",
    ),
    "non-bool-result": (
        "constexpr auto returns_void = [](int) noexcept -> void {}; "
        "(void)cljonic::core::complement(returns_void)(1);",
        "cljonic::complement:",
        "bool-convertible result",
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
        print("complement-compile-fail:failures:")
        print("\n".join(f"  {failure}" for failure in failures))
        return 1

    print("complement-compile-fail:ok")
    return 0
