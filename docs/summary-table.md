# Benchmark Results

## Overview

The adaptive tuning framework was evaluated using the OSU MPI Micro-Benchmarks (OMB) Allgather latency benchmark.

The goal of these experiments was to compare a static tuning configuration against the adaptive runtime tuner and determine whether runtime performance feedback could identify more efficient collective algorithms.

---

## Representative Results

| Message Size (Bytes) | Static Tuning (μs) | Adaptive Tuning (μs) | Latency Reduction | Speedup |
| -------------------- | -----------------: | -------------------: | ----------------: | ------: |
| 32,768               |              52.91 |                38.65 |             26.9% |   1.37× |
| 524,288              |             291.59 |                56.76 |             80.5% |   5.13× |
| 1,048,576            |             581.75 |               107.84 |             81.5% |   5.39× |

---

## Validation Run

A second benchmark run produced similar behavior.

| Message Size (Bytes) | Static Tuning (μs) | Adaptive Tuning (μs) | Latency Reduction | Speedup |
| -------------------- | -----------------: | -------------------: | ----------------: | ------: |
| 1,048,576            |             519.24 |                91.05 |             82.5% |   5.70× |

---

## Key Observations

### Small Messages

For small message sizes, collective algorithms perform similarly and the adaptive tuner provides little benefit. Communication costs are already low, leaving limited opportunity for optimization.

### Large Messages

As message sizes increase, algorithm selection becomes significantly more important. The adaptive tuner was able to identify more efficient collective implementations and reduce communication latency substantially.

### Runtime Adaptation

Rather than relying exclusively on offline-generated lookup tables, the framework uses runtime performance observations to guide future algorithm choices. These results demonstrate that adaptive selection can outperform static configurations for certain workload regimes.

---

## Summary

Across the benchmarked workloads, the adaptive tuning framework achieved:

* Up to **82.5% lower Allgather latency**
* Up to **5.70× speedup**
* Consistent improvements for large-message workloads
* Successful runtime identification of more efficient collective algorithms

These results demonstrate the potential of adaptive collective tuning as an alternative or complement to traditional static tuning approaches.

---

## Supporting Data

Raw benchmark screenshots are available in the repository's `images/` directory.
