# Architecture and acceptance criteria

## Classification

Advanced portfolio project in systems engineering and quantitative market infrastructure. The new competency is deterministic low-latency state-machine design with measurable order-book behavior. The closest existing portfolio project is `prediction-market-research-terminal`, which simulates execution but is Python/data oriented; this project differentiates through an integer-only, in-memory matching core and replayable command log.

## Components

`OrderBook` owns ordered bid/ask maps and an ID index. A submission walks only crossed price levels, consumes FIFO maker queues, emits fills, and optionally rests the remainder. Cancellation removes the indexed order from its price queue. The command log records accepted submissions and cancellations; replay re-executes commands in order.

## Invariants

1. No live order has zero or negative remaining quantity.
2. A fill has positive quantity and never exceeds maker or taker remaining quantity.
3. A resting fill always uses the maker’s price.
4. Every price level is sorted (descending bids, ascending asks) and each queue is time ordered.
5. Invalid and duplicate commands are state preserving.
6. Replaying the command log reproduces best prices, aggregate quantities, and live order count.

## Non-goals and risks

The engine has no lock-free concurrency, network protocol, durable file format, risk engine, or crash-consistent storage. `std::map` gives clear correctness and a useful baseline; the benchmark intentionally measures this implementation rather than implying exchange-grade latency. A future specialized flat-map or intrusive queue can be compared through the same command workload.

