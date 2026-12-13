# High-Performance Matching Engine

A deterministic C++20 limit-order-book engine for price-time-priority matching. The core is deliberately dependency-free and small enough to audit: orders are indexed by ID, price levels are ordered maps, and each level preserves FIFO arrival order.

## Scope

Included: limit and market orders, partial fills, cancellation, deterministic event replay, integer tick/lot arithmetic, and reproducible benchmarks. Excluded: networking, persistence, risk checks, settlement, exchange connectivity, and claims about production trading safety.

## Build and test

```sh
make
make test
make benchmark
```

The benchmark is a local workload, not a universal performance claim. Run it on a quiet machine and record compiler, CPU, OS, optimization flags, and commit when comparing results.

## Correctness model

Incoming orders are takers. A buy crosses the lowest ask while `ask <= limit`; a sell crosses the highest bid while `bid >= limit`. Market orders cross until available liquidity is exhausted. Every fill executes at the resting maker price. Ties at one price are resolved by monotonically increasing sequence number. Invalid or duplicate submissions are rejected without changing book state.

`event_log()` emits the accepted command stream. `replay()` rebuilds state by applying that stream, making deterministic state recovery testable without a database or network.

## Evidence

- Architecture and reference audit: [`references/REFERENCE_ANALYSIS.md`](references/REFERENCE_ANALYSIS.md)
- Design and acceptance plan: [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md)
- Benchmark method and results: [`benchmarks/RESULTS.md`](benchmarks/RESULTS.md)
- Review and limitations: [`reports/REVIEW.md`](reports/REVIEW.md)
- Interview notes: [`docs/INTERVIEW_NOTES.md`](docs/INTERVIEW_NOTES.md)

## License

MIT. See [`LICENSE`](LICENSE).

