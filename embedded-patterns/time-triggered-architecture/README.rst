==========================================
Time Triggered Architecture
==========================================

Summary
-------
Executes tasks in a static time table to guarantee repeatable temporal behavior.

Key Characteristics
-------------------
- Deterministic and auditable behavior
- Bounded resource usage
- Clear failure-handling paths
- Reusable integration structure

Quick Diagram
-------------

.. code-block:: text

    source -> TimeTriggeredKernel -> sink

Use Cases
---------
- Automotive control cycles
- Safety supervision loops
- Deterministic periodic scheduling

Files in This Folder
--------------------
- ``theory.rst`` — Design rationale and trade-offs
- ``tta.cpp`` — Minimal executable baseline
- ``example-1.cpp`` — Scenario implementation
- ``example-2.cpp`` — Scenario implementation
- ``example-automotive.cpp`` — Scenario implementation
- ``example-safety-loop.cpp`` — Scenario implementation
- ``example-scheduler.cpp`` — Scenario implementation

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
- ``example-automotive.cpp`` — Automotive
- ``example-safety-loop.cpp`` — Safety Loop
- ``example-scheduler.cpp`` — Scheduler

How to Build
------------
.. code-block:: bash

    g++ -std=c++17 tta.cpp -o pattern
    ./pattern

Related Patterns
----------------
- Rtos Task Pattern
- Watchdog Supervision Pattern
- Safety Monitor Pattern

Safety-Critical Notes
---------------------
Use this pattern with documented assumptions, bounded timing evidence, and hazard-linked tests.

Where to Start
--------------
1. Read ``theory.rst``.
2. Run ``tta.cpp``.
3. Explore the examples from simple to domain-specific.

Notes
-----
Adapt constants, queue depths, and timeout policies to your board and safety target.
