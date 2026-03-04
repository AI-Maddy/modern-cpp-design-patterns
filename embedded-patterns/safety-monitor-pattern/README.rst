==========================================
Safety Monitor Pattern
==========================================

Summary
-------
Evaluates runtime safety constraints and raises controlled fault responses.

Key Characteristics
-------------------
- Deterministic and auditable behavior
- Bounded resource usage
- Clear failure-handling paths
- Reusable integration structure

Quick Diagram
-------------

.. code-block:: text

    source -> SafetyMonitor -> sink

Use Cases
---------
- Range checks
- Sensor plausibility checks
- Fault-tree escalation

Files in This Folder
--------------------
- ``theory.rst`` — Design rationale and trade-offs
- ``safety-monitor.cpp`` — Minimal executable baseline
- ``example-1.cpp`` — Scenario implementation
- ``example-2.cpp`` — Scenario implementation
- ``example-fault-tree.cpp`` — Scenario implementation
- ``example-range-check.cpp`` — Scenario implementation
- ``example-sensor-validity.cpp`` — Scenario implementation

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
- ``example-fault-tree.cpp`` — Fault Tree
- ``example-range-check.cpp`` — Range Check
- ``example-sensor-validity.cpp`` — Sensor Validity

How to Build
------------
.. code-block:: bash

    g++ -std=c++17 safety-monitor.cpp -o pattern
    ./pattern

Related Patterns
----------------
- Watchdog Supervision Pattern
- State Machine Pattern
- Time Triggered Architecture

Safety-Critical Notes
---------------------
Use this pattern with documented assumptions, bounded timing evidence, and hazard-linked tests.

Where to Start
--------------
1. Read ``theory.rst``.
2. Run ``safety-monitor.cpp``.
3. Explore the examples from simple to domain-specific.

Notes
-----
Adapt constants, queue depths, and timeout policies to your board and safety target.
