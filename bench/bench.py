#!/usr/bin/env python3
"""
Run a word count program several times and write the timings as a Markdown report.

Usage:
    python3 bench/bench.py --name serial --input data/enwik8 -- ./build/wordcount_serial

The program gets the input file as its last argument. It must print the results to
stdout and one line of "key=value" statistics (starting with "words=") to stderr.
"""

import argparse
import statistics
import subprocess
import sys
import time
from pathlib import Path


def run_once(command):
    """Run the program once. Return (stdout, statistics as a dict)"""
    start = time.perf_counter()
    done = subprocess.run(command, capture_output=True, check=True)
    wall = time.perf_counter() - start  # whole process, including startup

    stats = {}
    for line in done.stderr.decode().splitlines():
        if line.startswith("words="):
            for pair in line.split():
                key, value = pair.split("=")
                stats[key] = float(value) if key.endswith("_s") else int(value)
    if not stats:
        sys.exit("error: no 'words=...' line on stderr")

    stats["wall_s"] = wall
    return done.stdout, stats


def top_words(output, how_many):
    """Return the most frequent (word, count) pairs from the program output."""
    pairs = [line.split() for line in output.decode().splitlines()]
    pairs.sort(key=lambda pair: (-int(pair[1]), pair[0]))
    return pairs[:how_many]


def make_report(name, input_path, runs, output, top):
    """Build the Markdown text of the report"""
    size_mb = input_path.stat().st_size / 1_000_000
    lines = [
        f"# Benchmark: {name}",
        "",
        f"- Input: `{input_path.name}` ({size_mb:.0f} MB)",
        f"- Words: {runs[0]['words']:,} total, {runs[0]['unique']:,} unique",
        f"- Measured runs: {len(runs)} (after 1 warm-up run that is not counted)",
        "",
        "## Time in seconds",
        "",
        "| Phase | Min | Median | Max |",
        "| --- | ---: | ---: | ---: |",
    ]
    for key in runs[0]:
        if key.endswith("_s"):
            values = [run[key] for run in runs]
            lines.append(
                f"| {key.removesuffix('_s')} | {min(values):.3f} "
                f"| {statistics.median(values):.3f} | {max(values):.3f} |"
            )
    lines += ["", f"## Top {top} words", "", "| Word | Count |", "| --- | ---: |"]
    for word, count in top_words(output, top):
        lines.append(f"| {word} | {int(count):,} |")
    return "\n".join(lines) + "\n"


def main():
    parser = argparse.ArgumentParser(description="Benchmark a word count program.")
    parser.add_argument("--name", required=True, help="used for the report file name")
    parser.add_argument("--input", required=True, type=Path, help="input text file")
    parser.add_argument(
        "--runs", type=int, default=5, help="measured runs (default: 5)"
    )
    parser.add_argument(
        "--top", type=int, default=10, help="words to list (default: 10)"
    )
    parser.add_argument("command", nargs="+", help="program to run, written after --")
    args = parser.parse_args()
    if args.runs < 1:
        parser.error("--runs must be at least 1")

    command = args.command + [str(args.input)]
    expected, _ = run_once(command)  # warm up: fills the page cache

    runs = []
    for i in range(args.runs):
        output, stats = run_once(command)
        if output != expected:
            sys.exit(f"error: run {i + 1} produced a different result")
        runs.append(stats)

    report = make_report(args.name, args.input, runs, expected, args.top)
    results_dir = Path(__file__).parent / "results"
    results_dir.mkdir(exist_ok=True)
    report_path = results_dir / f"{args.name}-{args.input.name}.md"
    report_path.write_text(report)
    print(report)
    print(f"Saved to {report_path}")


if __name__ == "__main__":
    main()
