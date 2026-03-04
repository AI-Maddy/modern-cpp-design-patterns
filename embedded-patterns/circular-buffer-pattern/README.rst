==========================================
Circular Buffer Pattern
==========================================

Summary
-------
Implements fixed-capacity FIFO storage with wrap-around indexing.

Key Characteristics
-------------------
- Deterministic and auditable behavior
- Bounded resource usage
- Clear failure-handling paths
- Reusable integration structure

Quick Diagram
-------------

.. code-block:: text

    source -> RingBuffer -> sink

Use Cases
---------
- UART RX byte queues
- Binary logging
- Telemetry batching

Files in This Folder
--------------------
- ``theory.rst`` — Design rationale and trade-offs
- ``circular-buffer.cpp`` — Minimal executable baseline
- ``example-1.cpp`` — Scenario implementation
- ``example-2.cpp`` — Scenario implementation
- ``example-logging.cpp`` — Scenario implementation
- ``example-telemetry.cpp`` — Scenario implementation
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
- ``example-logging.cpp`` — Logging
- ``example-telemetry.cpp`` — Telemetry
- ``example-uart-rx.cpp`` — Uart Rx

How to Build
------------
.. code-block:: bash

    g++ -std=c++17 circular-buffer.cpp -o pattern
    ./pattern

Related Patterns
----------------
- Interrupt Driven Pattern
- Event Queue Pattern
- Zero Copy Pattern

Where to Start
--------------
1. Read ``theory.rst``.
2. Run ``circular-buffer.cpp``.
3. Explore the examples from simple to domain-specific.

Notes
-----
Adapt constants, queue depths, and timeout policies to your board and safety target.
