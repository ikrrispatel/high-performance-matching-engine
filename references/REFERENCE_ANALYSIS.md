# Reference analysis

## Supplied reference

- Repository: https://github.com/darkbook-labs/darkbook
- Inspected: public GitHub page and README, retrieved 2026-12-13; repository reported 44 commits and a public MIT license.
- Availability: available without authentication. No source was copied.
- Architecture: Anchor/Rust on-chain program, MagicBlock ephemeral-rollup matching, TypeScript SDK/services, and a Next.js dashboard. The README describes a `BTreeMap` price-time book and a match/settlement flow.
- Behavior: public side/price/order metadata enters the book; matching emits fills at resting prices; settlement and commitment verification happen outside the pure matcher.
- Maturity: broad end-to-end application with tests and deployment instructions, but its sub-50ms statement is environment-specific and not comparable to this local engine.
- Strengths: clear separation of matching and settlement, explicit privacy model, and realistic operational concerns.
- Weaknesses for this scope: chain/toolchain complexity obscures a standalone deterministic correctness baseline; public documentation does not provide a portable p50/p99 methodology for the matcher alone.
- License: MIT permits reuse with notice, but this project independently implements the core and uses no code or assets from the reference.

## Improvement matrix

| Reference concern | This project change | Evidence |
|---|---|---|
| Matcher coupled to chain runtime | Pure dependency-free C++ core | `CMakeLists.txt`, unit tests |
| Performance claim environment-specific | Fixed local workload and recorded command/environment | `benchmarks/RESULTS.md` |
| State recovery is application-specific | Explicit accepted-command event log and replay | replay test |
| Correctness spread across services | Narrow invariants and adversarial edge-case tests | `tests/test_order_book.cpp` |

