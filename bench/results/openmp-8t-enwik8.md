# Benchmark: openmp-8t

- Input: `enwik8` (100 MB)
- Words: 14,480,868 total, 288,920 unique
- Measured runs: 5 (after 1 warm-up run that is not counted)

## Time in seconds

| Phase | Min | Median | Max |
| --- | ---: | ---: | ---: |
| read | 0.017 | 0.019 | 0.024 |
| count | 0.124 | 0.130 | 0.133 |
| merge | 0.062 | 0.063 | 0.067 |
| output | 0.096 | 0.100 | 0.104 |
| wall | 0.340 | 0.356 | 0.360 |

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
