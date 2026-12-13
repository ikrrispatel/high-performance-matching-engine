# Interview preparation

- Why integer prices and quantities? They avoid floating-point equality and rounding drift in matching decisions.
- Why an order ID index plus price queues? Matching needs price ordering; cancellation needs direct identity lookup. The two structures make both operations explicit.
- What does replay guarantee? Deterministic command application and equivalent aggregate state, not durability or exactly-once delivery across an external transport.
- Where is the next optimization? Profile realistic churn first, then compare allocation behavior and cache locality of flat levels or intrusive queues. Do not optimize from a tiny synthetic number.
- What is intentionally absent? Risk, persistence, networking, and settlement. Hiding those omissions would make the benchmark misleading.

