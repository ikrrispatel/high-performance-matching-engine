# Project plan

- Domain/complexity: systems + quantitative infrastructure, advanced.
- Acceptance: deterministic price-time matching, partial fills, market/limit behavior, cancellation, invalid-input rejection, replay equivalence, benchmark p50/p99 against a simple baseline, security scans, CI, and interview documentation.
- Closest portfolio overlap: `prediction-market-research-terminal` (execution simulation); differentiation is a standalone C++20 order-book state machine with integer arithmetic and replay.
- Target roles: low-latency systems, exchange infrastructure, quantitative development, and backend performance engineering.
- Non-goals: exchange networking, risk/settlement, persistent storage, and production-trading claims.

