import pathlib
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
CXX = "g++"
SUCCESS = {
    "vector": "(void)cljonic::core::partition_by([](int x) noexcept { return x % 2; }, cljonic::core::vector(1, 2, 3));",
    "queue": "(void)cljonic::core::partition_by([](int x) noexcept { return x; }, cljonic::core::queue(1, 1, 2));",
}
FAILURES = {
    "scalar-source": "(void)cljonic::core::partition_by([](int x) noexcept { return x; }, 1);",
    "standard-range": "(void)cljonic::core::partition_by([](int x) noexcept { return x; }, std::array<int, 3>{1, 2, 3});",
    "map-entry-source": "(void)cljonic::core::partition_by([](int x) noexcept { return x; }, cljonic::MapEntry<int, int>{1, 2});",
    "zero-arity": "(void)cljonic::core::partition_by();",
    "throwing-callback": "(void)cljonic::core::partition_by([](int x) { return x; }, cljonic::core::vector(1));",
}

def compile_case(name, expr, should_pass):
    source = """
#include "cljonic.hpp"
#include <array>
int main() {
%s
}
""" % expr
    proc = subprocess.run([CXX, "-std=c++23", "-fsyntax-only", "-I", str(ROOT), "-I", str(ROOT / "src"), "-x", "c++", "-"],
                          input=source, text=True, capture_output=True)
    passed = proc.returncode == 0
    if passed != should_pass:
        print(f"{name}: {'unexpected-pass' if passed else 'unexpected-failure'}")
        print(proc.stderr)
        sys.exit(1)

for name, expr in SUCCESS.items():
    compile_case(name, expr, True)
for name, expr in FAILURES.items():
    compile_case(name, expr, False)
print("partition-by-compile-fail:ok")
