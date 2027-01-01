#!/usr/bin/env python3
from pathlib import Path
import subprocess
import tempfile

CASES = [
    ("untyped_zero_arity", "#include \"cljonic.hpp\"\n#include \"cljonic-merge.hpp\"\nusing namespace cljonic::core;\nint main(){ constexpr auto x = merge(); return 0; }\n"),
    ("vector_input", "#include \"cljonic.hpp\"\n#include \"cljonic-merge.hpp\"\nusing namespace cljonic::core;\nint main(){ constexpr auto x = merge(vector(1,2)); return 0; }\n"),
    ("mixed_map_and_vector", "#include \"cljonic.hpp\"\n#include \"cljonic-merge.hpp\"\nusing namespace cljonic::core;\nint main(){ constexpr auto x = merge(hash_map(1,10), vector(2,20)); return 0; }\n"),
    ("explicit_capacity_too_small", "#include \"cljonic.hpp\"\n#include \"cljonic-merge.hpp\"\nusing namespace cljonic::core;\nint main(){ constexpr auto x = merge<int, int, 1>(hash_map(1,10), hash_map(2,20)); return 0; }\n"),
]

def compile_case(compiler: str, build_dir: str, name: str, source: str) -> bool:
    with tempfile.TemporaryDirectory(dir=build_dir) as temp:
        path = Path(temp) / f"{name}.cpp"
        path.write_text(source)
        result = subprocess.run([compiler, "-std=c++23", "-I", "src", "-I", "build/_deps/catch2-src/src", "-c", str(path)],
                                stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, text=True)
        return result.returncode != 0

def main() -> int:
    compiler = "c++"
    build_dir = "/tmp"
    failed = [name for name, source in CASES if not compile_case(compiler, build_dir, name, source)]
    if failed:
        print("merge compile-failures: failed", ", ".join(failed))
        return 1
    print("merge compile-failures:ok")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
