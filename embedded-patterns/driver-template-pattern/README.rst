==========================================
Driver Template Pattern
==========================================

Summary
-------
Defines a reusable driver skeleton with lifecycle hooks and capability contracts.

Key Characteristics
-------------------
- Deterministic and auditable behavior
- Bounded resource usage
- Clear failure-handling paths
- Reusable integration structure

Quick Diagram
-------------

.. code-block:: text

    source -> DriverTemplate -> sink

Use Cases
---------
- UART driver families
- Timer drivers
- ADC drivers

Files in This Folder
--------------------
- ``theory.rst`` — Design rationale and trade-offs
- ``driver-template.cpp`` — Minimal executable baseline
- ``example-1.cpp`` — Scenario implementation
- ``example-2.cpp`` — Scenario implementation
- ``example-adc-driver.cpp`` — Scenario implementation
- ``example-timer-driver.cpp`` — Scenario implementation
- ``example-uart-driver.cpp`` — Scenario implementation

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
- ``example-adc-driver.cpp`` — Adc Driver
- ``example-timer-driver.cpp`` — Timer Driver
- ``example-uart-driver.cpp`` — Uart Driver

How to Build
------------
.. code-block:: bash

    g++ -std=c++17 driver-template.cpp -o pattern
    ./pattern

Related Patterns
----------------
- Hardware Abstraction Layer
- Memory Pool Pattern
- Watchdog Supervision Pattern

Safety-Critical Notes
---------------------
Use this pattern with documented assumptions, bounded timing evidence, and hazard-linked tests.

Where to Start
--------------
1. Read ``theory.rst``.
2. Run ``driver-template.cpp``.
3. Explore the examples from simple to domain-specific.

Notes
-----
Adapt constants, queue depths, and timeout policies to your board and safety target.
