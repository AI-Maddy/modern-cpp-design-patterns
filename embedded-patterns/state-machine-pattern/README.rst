==========================================
State Machine Pattern
==========================================

Summary
-------
Models deterministic mode transitions for firmware with explicit states, events, and guards.

Key Characteristics
-------------------
- Deterministic and auditable behavior
- Bounded resource usage
- Clear failure-handling paths
- Reusable integration structure

Quick Diagram
-------------

.. code-block:: text

    source -> StateEngine -> sink

Use Cases
---------
- Infusion pump mode transitions
- Engine ECU startup/run/shutdown states
- RTOS task lifecycle control

Files in This Folder
--------------------
- ``theory.rst`` — Design rationale and trade-offs
- ``state-machine.cpp`` — Minimal executable baseline
- ``example-1.cpp`` — Scenario implementation
- ``example-automotive.cpp`` — Scenario implementation
- ``example-fault-handling.cpp`` — Scenario implementation
- ``example-medical-device.cpp`` — Scenario implementation
- ``example-rtos.cpp`` — Scenario implementation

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
- ``example-automotive.cpp`` — Automotive
- ``example-fault-handling.cpp`` — Fault Handling
- ``example-medical-device.cpp`` — Medical Device
- ``example-rtos.cpp`` — Rtos

How to Build
------------
.. code-block:: bash

    g++ -std=c++17 state-machine.cpp -o pattern
    ./pattern

Related Patterns
----------------
- Event Queue Pattern
- Active Object Pattern
- Watchdog Supervision Pattern

Safety-Critical Notes
---------------------
Use this pattern with documented assumptions, bounded timing evidence, and hazard-linked tests.

Where to Start
--------------
1. Read ``theory.rst``.
2. Run ``state-machine.cpp``.
3. Explore the examples from simple to domain-specific.

Notes
-----
Adapt constants, queue depths, and timeout policies to your board and safety target.
