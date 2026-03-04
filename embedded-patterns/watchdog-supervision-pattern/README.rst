==========================================
Watchdog Supervision Pattern
==========================================

Summary
-------
Supervises periodic health signals and triggers recovery on missing heartbeats.

Key Characteristics
-------------------
- Deterministic and auditable behavior
- Bounded resource usage
- Clear failure-handling paths
- Reusable integration structure

Quick Diagram
-------------

.. code-block:: text

    source -> WatchdogSupervisor -> sink

Use Cases
---------
- Task health monitoring
- Safety-loop supervision
- Runtime heartbeat auditing

Files in This Folder
--------------------
- ``theory.rst`` — Design rationale and trade-offs
- ``watchdog.cpp`` — Minimal executable baseline
- ``example-1.cpp`` — Scenario implementation
- ``example-2.cpp`` — Scenario implementation
- ``example-heartbeat.cpp`` — Scenario implementation
- ``example-safety-loop.cpp`` — Scenario implementation
- ``example-task-monitor.cpp`` — Scenario implementation

Modern C++ Features Used
------------------------
- `constexpr`
- `std::array`
- Strong typing and RAII
- Compile-time bounded containers

Embedded Considerations
-----------------------
- ISR/task boundary discipline
- Deterministic scheduling behavior
- Memory-footprint control
- Fault visibility and diagnostics

Example Scenarios
-----------------
- ``example-1.cpp`` — 1
- ``example-2.cpp`` — 2
- ``example-heartbeat.cpp`` — Heartbeat
- ``example-safety-loop.cpp`` — Safety Loop
- ``example-task-monitor.cpp`` — Task Monitor

How to Build
------------
.. code-block:: bash

    g++ -std=c++17 watchdog.cpp -o pattern
    ./pattern

Related Patterns
----------------
- Safety Monitor Pattern
- Rtos Task Pattern
- Time Triggered Architecture

Safety-Critical Notes
---------------------
Use this pattern with documented assumptions, bounded timing evidence, and hazard-linked tests.

Where to Start
--------------
1. Read ``theory.rst``.
2. Run ``watchdog.cpp``.
3. Explore the examples from simple to domain-specific.

Notes
-----
Adapt constants, queue depths, and timeout policies to your board and safety target.
