==========================================
Double Buffering Pattern (Embedded Systems)
==========================================

Overview
--------
Uses ping-pong buffers to separate producer and consumer timing.

Intent
------
Maintain continuous acquisition/render pipelines without contention.

Context in Embedded Systems
---------------------------
This pattern supports deterministic firmware under memory and timing constraints.

Motivation
----------
Teams need a structure that scales from bring-up prototypes to production diagnostics.

Problem
-------
Single-buffer sharing causes tearing, overruns, and stale reads.

Solution
--------
Flip front/back buffers atomically on frame boundaries.

.. code-block:: text

    input -> DoubleBuffer -> output
             |        ^
             v        |
           state/contract

Real-Time Behavior
------------------
- Keep critical sections short.
- Bound queue depth and retries.
- Measure worst-case path, not average path.

Timing Diagram
--------------

.. code-block:: text

    tick --->|----|----|---->
             cap  val  proc

Modern C++ Implementation
-------------------------
Use fixed-size containers and explicit ownership to avoid hidden runtime costs.

.. code-block:: cpp

    class DoubleBuffer;

Memory Model
------------
Prefer static or pre-allocated storage for critical paths and diagnostics buffers.

Safety Considerations
---------------------
Define fail-safe states, degraded modes, and explicit recovery strategy.

Certification Notes (Safety-Critical Only)
------------------------------------------
.. note::
   This pattern is typically used for performance and reliability, but formal certification
   artifacts are optional unless your product’s safety case requires them.

Structure
---------
- Input adapters
- DoubleBuffer
- Output/action layer
- Diagnostics hooks

Participants
------------
- Producer (sensor/ISR/task)
- Coordinator
- Consumer (actuator/logger/comms)

Implementation Steps
--------------------
1. Define invariants and limits.
2. Encode state/contract model.
3. Implement bounded processing.
4. Add observability hooks.
5. Validate under fault injection.

Multiple Examples
-----------------
Link to example files:
- ``example-1.cpp``
- ``example-2.cpp``
- ``example-display-refresh.cpp``
- ``example-dma.cpp``
- ``example-sensor-stream.cpp``

Performance Considerations
--------------------------
Track p99 latency, dropped events, and memory high-water marks.

Pitfalls
--------
- Hidden allocations
- Blocking operations in critical context
- Silent error swallowing

Testing Strategy
----------------
Use scenario replay, boundary tests, and deterministic timing regression checks.

Integration Notes
-----------------
Integrate with watchdog heartbeat, trace logs, and board-level health reporting.

Related Patterns
----------------
- Zero Copy Pattern
- Circular Buffer Pattern
- Interrupt Driven Pattern

Summary
-------
Double Buffering Pattern improves predictability and maintainability for embedded production systems.
