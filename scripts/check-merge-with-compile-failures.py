#!/usr/bin/env python3
from pathlib import Path
import subprocess
import tempfile

CASES = [
    ("zero_maps_missing_explicit_type",
     "#include \"cljonic-merge-with.hpp\"\nusing namespace cljonic::core;\nint main(){ constexpr auto x = merge_with([](int lhs,int rhs) noexcept { return lhs+rhs; }); return 0; }\n"),
    ("scalar_input",
     "#include \"cljonic-merge-with.hpp\"\nusing namespace cljonic::core;\nint main(){ constexpr auto x = merge_with([](int lhs,int rhs) noexcept { return lhs+rhs; }, 1); return 0; }\n"),
    ("throwing_callback",
     "#include \"cljonic-merge-with.hpp\"\nusing namespace cljonic::core;\nint main(){ constexpr auto x = merge_with([](int lhs,int rhs) { return lhs+rhs; }, hash_map(1,10)); return 0; }\n"),
]

PASSES = [
    ("unary",
     "#include \"cljonic-merge-with.hpp\"\nusing namespace cljonic::core;\nint main(){ constexpr auto x = merge_with([](int lhs,int rhs) noexcept { return lhs+rhs; }, hash_map(1,10)); return 0; }\n"),
    ("binary",
     "#include \"cljonic-merge-with.hpp\"\nusing namespace cljonic::core;\nint main(){ constexpr auto x = merge_with([](int lhs,int rhs) noexcept { return lhs+rhs; }, hash_map(1,10), hash_map(1,3)); return 0; }\n"),
]

def compile_case(source: str) -> bool:
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        path = Path(directory) / "case.cpp"
        path.write_text(source)
        result = subprocess.run(
            ["c++", "-std=c++23", "-I", ".", "-I", "src", "-c", str(path)],
            stdout=subprocess.DEVNULL,
            stderr=subprocess.PIPE,
            text=True,
        )
        return result.returncode == 0

failures = []
for name, source in CASES:
    if compile_case(source):
        failures.append(f"{name}: expected rejection")
for name, source in PASSES:
    if not compile_case(source):
        failures.append(f"{name}: valid call rejected")

if failures:
    print("merge-with-compile-fail:failures:")
    print("\n".join(f"  {failure}" for failure in failures))
    raise SystemExit(1)
print("merge-with-compile-fail:ok")
