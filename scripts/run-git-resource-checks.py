#!/usr/bin/env python3
"""Run git resource-heavy checks in a bounded concurrent pool."""

from __future__ import annotations

import argparse
import shlex

from validation_commands import positive_jobs, report_results, run_commands
from validation_jobs import default_jobs


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--jobs", type=positive_jobs)
    parser.add_argument("--make", default="make")
    args = parser.parse_args()
    if args.jobs is None:
        args.jobs = default_jobs()

    make = shlex.split(args.make)
    targets = ("sanitizer-cli", "coverage-cli", "no-heap")
    commands = [
        (target, [*make, "--no-print-directory", "-s", "-j1", target,
                  f"VALIDATION_JOBS={args.jobs}", f"BUILD_JOBS={args.jobs}"])
        for target in targets
    ]
    results = run_commands(commands, args.jobs)
    ok = report_results(results)
    if not ok:
        return 1
    print("git-resource-checks:ok")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
