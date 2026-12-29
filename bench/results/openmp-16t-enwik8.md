# Benchmark: openmp-16t

- Input: `enwik8` (100 MB)
- Words: 14,480,868 total, 288,920 unique
- Measured runs: 5 (after 1 warm-up run that is not counted)

## Time in seconds

| Phase | Min | Median | Max |
| --- | ---: | ---: | ---: |
| read | 0.019 | 0.020 | 0.020 |
| count | 0.084 | 0.088 | 0.093 |
| merge | 0.073 | 0.076 | 0.077 |
| output | 0.095 | 0.096 | 0.102 |
| wall | 0.316 | 0.329 | 0.332 |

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
