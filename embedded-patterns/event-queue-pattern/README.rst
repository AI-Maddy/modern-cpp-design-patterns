==========================================
Event Queue Pattern
==========================================

Summary
-------
Centralizes asynchronous work through prioritized event queues.

Key Characteristics
-------------------
- Deterministic and auditable behavior
- Bounded resource usage
- Clear failure-handling paths
- Reusable integration structure

Quick Diagram
-------------

.. code-block:: text

    source -> EventQueue -> sink

Use Cases
---------
- RTOS event loops
- State-machine event ingestion
- Interrupt event handoff

Files in This Folder
--------------------
- ``theory.rst`` — Design rationale and trade-offs
- ``event-queue.cpp`` — Minimal executable baseline
- ``example-1.cpp`` — Scenario implementation
- ``example-2.cpp`` — Scenario implementation
- ``example-interrupt-events.cpp`` — Scenario implementation
- ``example-rtos-events.cpp`` — Scenario implementation
- ``example-state-machine.cpp`` — Scenario implementation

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
- ``example-interrupt-events.cpp`` — Interrupt Events
- ``example-rtos-events.cpp`` — Rtos Events
- ``example-state-machine.cpp`` — State Machine

How to Build
------------
.. code-block:: bash

    g++ -std=c++17 event-queue.cpp -o pattern
    ./pattern

Related Patterns
----------------
- Active Object Pattern
- State Machine Pattern
- Interrupt Driven Pattern

Where to Start
--------------
1. Read ``theory.rst``.
2. Run ``event-queue.cpp``.
3. Explore the examples from simple to domain-specific.

Notes
-----
Adapt constants, queue depths, and timeout policies to your board and safety target.
