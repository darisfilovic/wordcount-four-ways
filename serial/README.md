# Step 1: sequential C++ baseline

A single-threaded word count. Every parallel version is measured against it, both for speed and correctness.

## What counts as a word?

A word is a maximal run of ASCII letters, lowercased. Every other byte is a separator.
`Don't` gives `don` and `t`; `abc123def` gives `abc` and `def`. Non-ASCII letters also split words, which keeps the rule identical across C++, Java and Python.

Output is one `word count` pair per line, sorted by word, so that two implementations can be easily compared with `diff`.

## How it works

```mermaid
flowchart LR
    A[input file] --> B[read_file<br/>whole file into memory]
    B --> C[count_words<br/>hash map: word to count]
    C --> D[sort by word]
    D --> E[stdout: result]
    D -.-> F[stderr: timings]
```

| Decision | Reason |
| --- | --- |
| Read the whole file at once | Keeps I/O separate from counting, so each can be timed |
| `std::unordered_map` | Average constant-time lookup per word |
| Sort only at the end | A hash map has no order; sorting once is cheaper than a sorted map |
| 64-bit counters | A 16-bit counter wraps silently after 65,535 |
| Statistics on stderr | stdout holds only the result |

## Build, test, run

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/wordcount_serial data/enwik8 > counts.txt
```

## Data

[enwik8](https://mattmahoney.net/dc/textdata.html): the first 100,000,000 bytes of an English Wikipedia dump (MD5 `a1fa5ffddb56f4953e226637dabbb36a`). It contains XML markup, so tokens such as `quot` and `lt` appear among the most frequent words.

## Correctness

- `tests/small.txt` has a hand-checked expected output, verified by CTest in CI.
- On enwik8 the output is identical to an independent `tr | sort | uniq -c` pipeline.

## Performance

Median of 5 runs after one warm-up, Release build. Full report:
[serial-enwik8.md](../bench/results/serial-enwik8.md).

| Phase | Median (s) | Share |
| --- | ---: | ---: |
| read | 0.020 | 3% |
| count | 0.615 | 85% |
| output (sort and print) | 0.091 | 12% |

```mermaid
pie title Where the time goes
    "count" : 0.615
    "output" : 0.091
    "read" : 0.020
```

## What this means for parallelization

Counting dominates, so it is the first thing to parallelize. If only counting gets faster on N threads, Amdahl's law gives the best possible speedup, with serial fraction s = 0.153:

`speedup(N) = 1 / (s + (1 - s) / N)`

| Threads | 1 | 2 | 4 | 8 | 16 | unlimited |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Upper bound | 1.0 | 1.7 | 2.7 | 3.9 | 4.9 | 6.5 |

These are theoretical bounds, not measurements. Step 2 compares them with OpenMP.
