# wordcount-four-ways

[![CI](https://github.com/darisfilovic/wordcount-four-ways/actions/workflows/ci.yml/badge.svg)](https://github.com/darisfilovic/wordcount-four-ways/actions/workflows/ci.yml)

Status: work in progress.

Word frequency counting over one large text, implemented four ways and benchmarked:

1. C++ with OpenMP (shared memory, one machine)
2. C++ with MPI (distributed memory, message passing)
3. Hadoop MapReduce on HDFS (Docker Compose cluster)
4. PySpark on a Spark cluster reading from HDFS

All four must produce identical results.

## Progress

| Step | Implementation | Status |
| --- | --- | --- |
| 1 | [Sequential C++ baseline](serial/README.md) | done |
| 2 | [C++ with OpenMP](openmp/README.md) | done |
| 3 | C++ with MPI | next |
| 4 | HDFS and YARN cluster | planned |
| 5 | Hadoop MapReduce | planned |
| 6 | PySpark | planned |
