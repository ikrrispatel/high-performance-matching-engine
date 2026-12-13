# Benchmark results

Run date: 2026-12-13. Command: `make benchmark`. Compiler: Apple clang 21.0.0 (`clang-2100.3.34.2`), `-O2 -std=c++20 -Wall -Wextra -Wpedantic -Wconversion -Wshadow`. Host: Darwin 27.0.0 arm64.

The deterministic workload submits 100,000 one-lot non-crossing limit orders at two prices. The baseline appends each ID to a vector and scans the entire vector, making its intentionally linear behavior visible. Timing includes each operation’s `steady_clock` probe; p50/p99 are raw per-operation samples, so they are suitable for relative comparison on this host, not a production SLA.

Measured run:

| implementation | total ns | throughput | p50 | p99 |
|---|---:|---:|---:|---:|
| order book | 9,314,792 | 10,735,600 ops/s | 83 ns | 125 ns |
| linear baseline | 5,222,375,167 | 19,148 ops/s | 52,125 ns | 108,583 ns |

The engine’s ordered-map path is substantially better than the deliberately linear baseline for this workload. These numbers are not cross-machine claims; allocator, map growth, probe overhead, compiler, and CPU frequency all affect them. The benchmark does not measure network, concurrency, cancellation churn, or crossed-order workloads.

