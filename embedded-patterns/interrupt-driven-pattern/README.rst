==========================================
Interrupt Driven Pattern
==========================================

Summary
-------
Captures interrupt-first data handling while keeping ISR logic short and bounded.

Key Characteristics
-------------------
- Deterministic and auditable behavior
- Bounded resource usage
- Clear failure-handling paths
- Reusable integration structure

Quick Diagram
-------------

.. code-block:: text

    source -> InterruptChannel -> sink

Use Cases
---------
- UART RX handling
- CAN frame capture
- GPIO edge events

Files in This Folder
--------------------
- ``theory.rst`` — Design rationale and trade-offs
- ``interrupt-driven.cpp`` — Minimal executable baseline
- ``example-1.cpp`` — Scenario implementation
- ``example-2.cpp`` — Scenario implementation
- ``example-can-rx.cpp`` — Scenario implementation
- ``example-gpio-button.cpp`` — Scenario implementation
- ``example-uart-rx.cpp`` — Scenario implementation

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
- ``example-can-rx.cpp`` — Can Rx
- ``example-gpio-button.cpp`` — Gpio Button
- ``example-uart-rx.cpp`` — Uart Rx

How to Build
------------
.. code-block:: bash

    g++ -std=c++17 interrupt-driven.cpp -o pattern
    ./pattern

Related Patterns
----------------
- Isr Deferred Work Pattern
- Circular Buffer Pattern
- Event Queue Pattern

Safety-Critical Notes
---------------------
Use this pattern with documented assumptions, bounded timing evidence, and hazard-linked tests.

Where to Start
--------------
1. Read ``theory.rst``.
2. Run ``interrupt-driven.cpp``.
3. Explore the examples from simple to domain-specific.

Notes
-----
Adapt constants, queue depths, and timeout policies to your board and safety target.
