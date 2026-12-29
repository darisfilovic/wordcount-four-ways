# Benchmark: serial

- Input: `enwik8` (100 MB)
- Words: 14,480,868 total, 288,920 unique
- Measured runs: 5 (after 1 warm-up run that is not counted)

## Time in seconds

| Phase | Min | Median | Max |
| --- | ---: | ---: | ---: |
| read | 0.017 | 0.017 | 0.025 |
| count | 0.601 | 0.607 | 0.670 |
| output | 0.090 | 0.090 | 0.094 |
| wall | 0.722 | 0.738 | 0.795 |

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
