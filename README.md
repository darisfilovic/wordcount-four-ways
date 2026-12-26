# wordcount-four-ways

Status: work in progress.

Word frequency counting over one large text, implemented four ways and benchmarked:

1. C++ with OpenMP (shared memory, one machine)
2. C++ with MPI (distributed memory, message passing)
3. Hadoop MapReduce on HDFS (Docker Compose cluster)
4. PySpark on a Spark cluster reading from HDFS

All four must produce identical results.
