#!/usr/bin/env python3

from pathlib import Path
import subprocess
import tempfile

FAILURES = {
    "missing-source": "(void)cljonic::core::mapv([](int value) noexcept { return value; });",
    "scalar-source": "(void)cljonic::core::mapv([](int value) noexcept { return value; }, 1);",
    "throwing-callback": "(void)cljonic::core::mapv([](int value) { return value; }, cljonic::core::vector(1));",
}

PASSES = {
    "unary": "(void)cljonic::core::mapv([](int value) noexcept { return cljonic::core::add(value, 1); }, cljonic::core::vector(1, 2));",
    "binary": "(void)cljonic::core::mapv([](int lhs, int rhs) noexcept { return lhs + rhs; }, cljonic::core::vector(1, 2), cljonic::core::vector(10, 20));",
}


def compile_case(body: str, single_header: bool) -> tuple[bool, str]:
    include = '#include "cljonic.hpp"\n' if single_header else '#include "cljonic-core.hpp"\n'
    source = include + "int main() { " + body + " return 0; }\n"
    with tempfile.TemporaryDirectory() as directory:
        path = Path(directory) / "case.cpp"
        path.write_text(source)
        command = [
            "c++", "-std=c++23", "-Wall", "-Wextra", "-Werror",
            "-I", ".", "-I", "src", str(path), "-o", str(Path(directory) / "case"),
        ]
        process = subprocess.run(command, text=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        return process.returncode == 0, process.stderr


failures = []
for single_header in (False, True):
    for name, body in FAILURES.items():
        passed, stderr = compile_case(body, single_header)
        label = "single" if single_header else "modular"
        if passed:
            failures.append(f"{label}/{name}: expected rejection")
        elif "cljonic::mapv:" not in stderr:
            failures.append(f"{label}/{name}: missing targeted diagnostic")
    for name, body in PASSES.items():
        passed, stderr = compile_case(body, single_header)
        label = "single" if single_header else "modular"
        if not passed:
            failures.append(f"{label}/{name}: valid call rejected: {stderr.strip()}")

if failures:
    print("mapv-compile-fail:failures:")
    print("\n".join(f"  {failure}" for failure in failures))
    raise SystemExit(1)
print("mapv-compile-fail:ok")
