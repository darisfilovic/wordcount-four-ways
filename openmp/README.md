# Step 2: C++ with OpenMP

The same word count as the [sequential baseline](../serial/README.md), but with counting spread over several threads of one process.

## How it works

```mermaid
flowchart TB
    A[read whole file, 1 thread] --> B[split text at word boundaries]
    B --> C0[thread 0: own hash map]
    B --> C1[thread 1: own hash map]
    B --> C2[thread N-1: own hash map]
    C0 --> D[merge maps, 1 thread]
    C1 --> D
    C2 --> D
    D --> E[sort and print, 1 thread]
```

| Decision | Reason |
| --- | --- |
| One hash map per thread | A shared `std::unordered_map` with concurrent writes is a race condition |
| One part of the text per thread | Each map is written by one loop iteration only, so no locks are needed |
| Cut points moved to the next non-letter | No word is split between two threads |
| `schedule(static, 1)` | One part per thread, assigned in a fixed way |

## Build, test, run

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
OMP_NUM_THREADS=8 ./build/wordcount_openmp data/enwik8 > counts.txt
```

## Correctness

- CTest compares the output with the expected result using 1, 2, 3 and 8 threads.
- On enwik8 the output is byte-identical to the sequential version with 1, 2, 4, 8 and 16 threads.
- Not done yet: a ThreadSanitizer run and a build with a second compiler.

## Performance

enwik8, median of 5 runs after one warm-up, Release build, on a desktop CPU with performance and efficiency cores (16 logical processors). Speedup is relative to the sequential version.

| Version | count (s) | merge (s) | wall (s) | count speedup | wall speedup |
| --- | ---: | ---: | ---: | ---: | ---: |
| sequential | 0.607 | - | 0.738 | 1.00 | 1.00 |
| 1 thread | 0.683 | 0.033 | 0.855 | 0.89 | 0.86 |
| 2 threads | 0.318 | 0.043 | 0.499 | 1.91 | 1.48 |
| 4 threads | 0.185 | 0.053 | 0.380 | 3.28 | 1.94 |
| 8 threads | 0.130 | 0.063 | 0.356 | 4.67 | 2.07 |
| 16 threads | 0.088 | 0.076 | 0.329 | 6.90 | 2.24 |

Full reports are in [bench/results](../bench/results/).

## Why the whole program is only 2.24 times faster

- **Serial parts remain.** Reading, merging and printing run on one thread. With 16 threads they take about 0.19 s, so even instant counting could not make the program more than about 3.8 times faster than the sequential one (Amdahl's law).
- **Merging is new work, and it grows.** Common words exist in every map, so more threads mean more entries to add up: 0.033 s with 1 thread, 0.076 s with 16.
- **Counting does not scale perfectly.** 16 logical processors are not 16 equal cores: some share a core, some cores are slower, and all threads share the path to memory. The effect of each was not measured separately.
- **Small thread counts pay the overhead.** With 1 thread the program is slower than the sequential one.

## Possible improvements

- Merge the maps in parallel, for example by assigning words to threads by their hash.
- Parallelize sorting and output.
