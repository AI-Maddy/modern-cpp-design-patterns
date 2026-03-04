==========================================
State Machine Pattern (Embedded Systems)
==========================================

Overview
--------
Models deterministic mode transitions for firmware with explicit states, events, and guards.

Intent
------
Keep mode logic explicit and traceable for medical/automotive control flows.

Context in Embedded Systems
---------------------------
This pattern supports deterministic firmware under memory and timing constraints.

Motivation
----------
Teams need a structure that scales from bring-up prototypes to production diagnostics.

Problem
-------
Nested if/else mode logic becomes unsafe as transitions and fault paths grow.

Solution
--------
Use a transition table with guarded actions and explicit terminal/error states.

.. code-block:: text

    input -> StateEngine -> output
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

    class StateEngine;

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
- StateEngine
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
- ``example-automotive.cpp``
- ``example-fault-handling.cpp``
- ``example-medical-device.cpp``
- ``example-rtos.cpp``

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
- Active Object Pattern
- Watchdog Supervision Pattern

Summary
-------
State Machine Pattern improves predictability and maintainability for embedded production systems.
