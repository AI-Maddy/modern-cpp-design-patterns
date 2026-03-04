==========================================
Double Buffering Pattern
==========================================

Summary
-------
Uses ping-pong buffers to separate producer and consumer timing.

Key Characteristics
-------------------
- Deterministic and auditable behavior
- Bounded resource usage
- Clear failure-handling paths
- Reusable integration structure

Quick Diagram
-------------

.. code-block:: text

    source -> DoubleBuffer -> sink

Use Cases
---------
- DMA capture streams
- Display refresh
- Sensor frame processing

Files in This Folder
--------------------
- ``theory.rst`` — Design rationale and trade-offs
- ``double-buffering.cpp`` — Minimal executable baseline
- ``example-1.cpp`` — Scenario implementation
- ``example-2.cpp`` — Scenario implementation
- ``example-display-refresh.cpp`` — Scenario implementation
- ``example-dma.cpp`` — Scenario implementation
- ``example-sensor-stream.cpp`` — Scenario implementation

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
- ``example-display-refresh.cpp`` — Display Refresh
- ``example-dma.cpp`` — Dma
- ``example-sensor-stream.cpp`` — Sensor Stream

How to Build
------------
.. code-block:: bash

    g++ -std=c++17 double-buffering.cpp -o pattern
    ./pattern

Related Patterns
----------------
- Zero Copy Pattern
- Circular Buffer Pattern
- Interrupt Driven Pattern

Where to Start
--------------
1. Read ``theory.rst``.
2. Run ``double-buffering.cpp``.
3. Explore the examples from simple to domain-specific.

Notes
-----
Adapt constants, queue depths, and timeout policies to your board and safety target.
