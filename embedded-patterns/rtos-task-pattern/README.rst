==========================================
Rtos Task Pattern
==========================================

Summary
-------
Encapsulates periodic and event-driven RTOS tasks with bounded execution contracts.

Key Characteristics
-------------------
- Deterministic and auditable behavior
- Bounded resource usage
- Clear failure-handling paths
- Reusable integration structure

Quick Diagram
-------------

.. code-block:: text

    source -> TaskContract -> sink

Use Cases
---------
- Sensor polling tasks
- Control-loop execution
- Telemetry uplink tasks

Files in This Folder
--------------------
- ``theory.rst`` — Design rationale and trade-offs
- ``rtos-task.cpp`` — Minimal executable baseline
- ``example-1.cpp`` — Scenario implementation
- ``example-2.cpp`` — Scenario implementation
- ``example-control-loop.cpp`` — Scenario implementation
- ``example-sensor-task.cpp`` — Scenario implementation
- ``example-telemetry-task.cpp`` — Scenario implementation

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
- ``example-control-loop.cpp`` — Control Loop
- ``example-sensor-task.cpp`` — Sensor Task
- ``example-telemetry-task.cpp`` — Telemetry Task

How to Build
------------
.. code-block:: bash

    g++ -std=c++17 rtos-task.cpp -o pattern
    ./pattern

Related Patterns
----------------
- Event Queue Pattern
- Watchdog Supervision Pattern
- Time Triggered Architecture

Safety-Critical Notes
---------------------
Use this pattern with documented assumptions, bounded timing evidence, and hazard-linked tests.

Where to Start
--------------
1. Read ``theory.rst``.
2. Run ``rtos-task.cpp``.
3. Explore the examples from simple to domain-specific.

Notes
-----
Adapt constants, queue depths, and timeout policies to your board and safety target.
