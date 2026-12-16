#!/usr/bin/env python3
"""Run no-heap source/build stages in a bounded pool, then verify binaries."""

from __future__ import annotations

import argparse
import shlex
import subprocess
import sys

from validation_commands import positive_jobs, report_results, run_commands
from validation_jobs import default_jobs


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--jobs", type=positive_jobs)
    parser.add_argument("--build-jobs", type=positive_jobs)
    parser.add_argument("--make", default="make")
    args = parser.parse_args()
    if args.jobs is None:
        args.jobs = default_jobs()
    if args.build_jobs is None:
        args.build_jobs = args.jobs

    make = shlex.split(args.make)
    commands = [
        ("no-heap-src", [*make, "--no-print-directory", "-s", "-j1",
                         "no-heap-src", f"VALIDATION_JOBS={args.jobs}",
                         f"BUILD_JOBS={args.build_jobs}"]),
        ("single-threaded-src", [*make, "--no-print-directory", "-s", "-j1",
                                 "single-threaded-src", f"VALIDATION_JOBS={args.jobs}",
                                 f"BUILD_JOBS={args.build_jobs}"]),
        ("no-heap-build", [*make, "--no-print-directory", "-s", "-j1",
                           "no-heap-build", f"VALIDATION_JOBS={args.jobs}",
                           f"BUILD_JOBS={args.build_jobs}"]),
    ]
    results = run_commands(commands, args.jobs)
    if not report_results(results):
        return 1

    runtime = subprocess.run(
        [*make, "--no-print-directory", "-s", "-j1", "no-heap-runtime",
         "VALIDATION_JOBS=1", "BUILD_JOBS=1"],
        text=True,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        check=False,
    )
    if runtime.stdout:
        print(runtime.stdout, end="" if runtime.stdout.endswith("\n") else "\n")
    if runtime.returncode != 0:
        print(f"validation:no-heap-runtime:failed exit={runtime.returncode}")
        return 1
    print("no-heap:ok")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
