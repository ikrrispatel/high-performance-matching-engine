# Decisions

- 2026-12-13: Use dependency-free C++20 and ordered maps to keep the matching invariants inspectable and the benchmark reproducible.
- 2026-12-13: Use integer ticks/lots; floating point is not part of matching state.
- 2026-12-13: Record accepted commands for replay, not only derived book mutations, so fills and cancellations reconstruct the same state.
- 2026-12-13: Keep the benchmark synthetic and explicitly label it; no universal latency claim.
- 2026-12-13: Do not copy reference code. The supplied MIT reference informed architecture comparison only.

