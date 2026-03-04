==========================================
Safety Monitor Pattern (Embedded Systems)
==========================================

Overview
--------
Evaluates runtime safety constraints and raises controlled fault responses.

Intent
------
Detect out-of-range or inconsistent data before control decisions use them.

Context in Embedded Systems
---------------------------
This pattern supports deterministic firmware under memory and timing constraints.

Motivation
----------
Teams need a structure that scales from bring-up prototypes to production diagnostics.

Problem
-------
Unvalidated sensor/control inputs can drive unsafe outputs.

Solution
--------
Implement monitor rules, voting, and escalation policy.

.. code-block:: text

    input -> SafetyMonitor -> output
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

    class SafetyMonitor;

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
- SafetyMonitor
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
- ``example-fault-tree.cpp``
- ``example-range-check.cpp``
- ``example-sensor-validity.cpp``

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
- Watchdog Supervision Pattern
- State Machine Pattern
- Time Triggered Architecture

Summary
-------
Safety Monitor Pattern improves predictability and maintainability for embedded production systems.
