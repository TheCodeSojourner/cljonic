#!/usr/bin/env python3
"""Verify get_in rejection diagnostics and admitted nested calls."""

from __future__ import annotations

import os
import re
import subprocess


DIAGNOSTIC_CASES = {
    "TryGetIn-scalar-root": (
        "(void)cljonic::core::try_get_in(42, cljonic::core::vector<int, 1>(0));",
        ("cljonic::try_get_in:", "root"),
    ),
    "TryGetIn-path-is-not-vector": (
        "(void)cljonic::core::try_get_in(cljonic::Map<int, int, 4>{}, 1);",
        ("cljonic::try_get_in:", "Vector"),
    ),
    "TryGetIn-unsupported-inner-domain": (
        "(void)cljonic::core::try_get_in(cljonic::Map<int, cljonic::Queue<int, 2>, 4>{}, cljonic::core::vector<int, 2>(1, 0));",
        ("cljonic::try_get_in:", "root"),
    ),
    "GetIn-scalar-root": (
        "(void)cljonic::core::get_in(42, cljonic::core::vector<int, 1>(0));",
        ("cljonic::get_in:", "root"),
    ),
    "GetIn-path-is-not-vector": (
        "(void)cljonic::core::get_in(cljonic::Map<int, int, 4>{}, 1);",
        ("cljonic::get_in:", "Vector"),
    ),
    "GetIn-unsupported-inner-domain": (
        "(void)cljonic::core::get_in(cljonic::Map<int, cljonic::Queue<int, 2>, 4>{}, cljonic::core::vector<int, 2>(1, 0));",
        ("cljonic::get_in:", "root"),
    ),
    "GetIn-wrong-fallback": (
        "(void)cljonic::core::get_in(cljonic::Vector<int, 2>{10}, cljonic::core::vector<int, 1>(0), 1.5);",
        ("cljonic::get_in:", "fallback"),
    ),
}

PASS_CASES = {
    "TryGetIn-present-map": "static_assert(cljonic::core::present(cljonic::core::try_get_in(cljonic::Map<int, cljonic::Map<int, int, 4>, 4>{cljonic::MapEntry<int, cljonic::Map<int, int, 4>>{1, cljonic::Map<int, int, 4>{cljonic::MapEntry<int, int>{2, 42}}}}, cljonic::core::vector<int, 2>(1, 2))));",
    "TryGetIn-absent-map": "static_assert(!cljonic::core::present(cljonic::core::try_get_in(cljonic::Map<int, cljonic::Map<int, int, 4>, 4>{}, cljonic::core::vector<int, 2>(1, 2))));",
    "GetIn-map": "(void)cljonic::core::get_in(cljonic::Map<int, int, 4>{}, cljonic::core::vector<int, 1>(1));",
    "GetIn-nested-map": "(void)cljonic::core::get_in(cljonic::Map<int, cljonic::Map<int, int, 4>, 4>{}, cljonic::core::vector<int, 2>(1, 2));",
    "GetIn-nested-vector": "(void)cljonic::core::get_in(cljonic::Vector<cljonic::Vector<int, 4>, 2>{}, cljonic::core::vector<int, 2>(0, 0));",
    "GetIn-set": "(void)cljonic::core::get_in(cljonic::Set<int, 4>{}, cljonic::core::vector<int, 1>(1));",
    "GetIn-string": "(void)cljonic::core::get_in(cljonic::String<4>{\"ab\"}, cljonic::core::vector<unsigned, 1>(0U));",
}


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
    for name, include_dir, header in (
        ("modular", os.path.join(root, "src"), "cljonic-core.hpp"),
        ("single-header", root, "cljonic.hpp"),
    ):
        for case, (body, needles) in DIAGNOSTIC_CASES.items():
            source = f'#include "{header}"\nint main() {{ {body} return 0; }}\n'
            result = compile_source(compiler, include_dir, source)
            if result.returncode == 0:
                failures.append(f"{name}/{case}: expected compile failure")
                continue
            output = normalized(result.stdout + result.stderr)
            if not all(normalized(needle) in output for needle in needles):
                failures.append(f"{name}/{case}: targeted diagnostic not reported")
        for case, body in PASS_CASES.items():
            source = f'#include "{header}"\nint main() {{ {body} return 0; }}\n'
            result = compile_source(compiler, include_dir, source)
            if result.returncode != 0:
                failures.append(f"{name}/{case}: expected to compile")
    if failures:
        print("get-in-compile-fail:failures:")
        print("\n".join(f"  {failure}" for failure in failures))
        return 1
    print("get-in-compile-fail:ok")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
