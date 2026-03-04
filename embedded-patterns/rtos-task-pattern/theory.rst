==========================================
Rtos Task Pattern (Embedded Systems)
==========================================

Overview
--------
Encapsulates periodic and event-driven RTOS tasks with bounded execution contracts.

Intent
------
Provide schedulable units with explicit deadlines, priorities, and watchdog visibility.

Context in Embedded Systems
---------------------------
This pattern supports deterministic firmware under memory and timing constraints.

Motivation
----------
Teams need a structure that scales from bring-up prototypes to production diagnostics.

Problem
-------
Ad-hoc task loops hide timing overruns and starve critical work.

Solution
--------
Represent tasks as contracts with period/deadline checks and centralized dispatch.

.. code-block:: text

    input -> TaskContract -> output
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

    class TaskContract;

Memory Model
------------
Prefer static or pre-allocated storage for critical paths and diagnostics buffers.

Safety Considerations
---------------------
Define fail-safe states, degraded modes, and explicit recovery strategy.

Certification Notes (Safety-Critical Only)
------------------------------------------
This pattern commonly participates in certifiable control paths.

- Maintain requirement-to-test traceability for transitions and fault handling.
- Document bounded execution time and memory behavior.
- Preserve audit-ready evidence for verification and regression testing.

Structure
---------
- Input adapters
- TaskContract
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
- ``example-control-loop.cpp``
- ``example-sensor-task.cpp``
- ``example-telemetry-task.cpp``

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
- Event Queue Pattern
- Watchdog Supervision Pattern
- Time Triggered Architecture

Summary
-------
Rtos Task Pattern improves predictability and maintainability for embedded production systems.
