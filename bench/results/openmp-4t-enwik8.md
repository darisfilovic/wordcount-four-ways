# Benchmark: openmp-4t

- Input: `enwik8` (100 MB)
- Words: 14,480,868 total, 288,920 unique
- Measured runs: 5 (after 1 warm-up run that is not counted)

## Time in seconds

| Phase | Min | Median | Max |
| --- | ---: | ---: | ---: |
| read | 0.018 | 0.018 | 0.022 |
| count | 0.176 | 0.185 | 0.204 |
| merge | 0.051 | 0.053 | 0.054 |
| output | 0.092 | 0.093 | 0.101 |
| wall | 0.369 | 0.380 | 0.406 |

## Top 10 words

| Word | Count |
| --- | ---: |
| the | 835,116 |
| of | 488,422 |
| and | 327,848 |
| in | 291,910 |
| a | 258,912 |
| to | 249,472 |
| quot | 190,935 |
| is | 146,839 |
| s | 124,273 |
| lt | 113,998 |
