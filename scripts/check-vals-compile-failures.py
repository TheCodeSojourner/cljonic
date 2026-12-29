#!/usr/bin/env python3
from pathlib import Path
import subprocess
import tempfile

CASES = [
    ("zero_arity", "#include \"cljonic.hpp\"\nusing namespace cljonic::core;\nint main(){ constexpr auto x = vals(); return 0; }\n"),
    ("vector_input", "#include \"cljonic.hpp\"\nusing namespace cljonic::core;\nint main(){ constexpr auto x = vals(vector(1,2)); return 0; }\n"),
    ("two_maps", "#include \"cljonic.hpp\"\nusing namespace cljonic::core;\nint main(){ constexpr auto x = vals(hash_map(1,10), hash_map(2,20)); return 0; }\n"),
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
        print("vals compile-failures: failed", ", ".join(failed))
        return 1
    print("vals compile-failures:ok")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
