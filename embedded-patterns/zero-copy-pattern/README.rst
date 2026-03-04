==========================================
Zero Copy Pattern
==========================================

Summary
-------
Passes views/spans over shared buffers instead of copying payloads.

Key Characteristics
-------------------
- Deterministic and auditable behavior
- Bounded resource usage
- Clear failure-handling paths
- Reusable integration structure

Quick Diagram
-------------

.. code-block:: text

    source -> ZeroCopyPipe -> sink

Use Cases
---------
- DMA network paths
- High-rate logging
- Packet processing

Files in This Folder
--------------------
- ``theory.rst`` — Design rationale and trade-offs
- ``zero-copy.cpp`` — Minimal executable baseline
- ``example-1.cpp`` — Scenario implementation
- ``example-2.cpp`` — Scenario implementation
- ``example-dma.cpp`` — Scenario implementation
- ``example-logging.cpp`` — Scenario implementation
- ``example-network-stack.cpp`` — Scenario implementation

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
- ``example-dma.cpp`` — Dma
- ``example-logging.cpp`` — Logging
- ``example-network-stack.cpp`` — Network Stack

How to Build
------------
.. code-block:: bash

    g++ -std=c++17 zero-copy.cpp -o pattern
    ./pattern

Related Patterns
----------------
- Double Buffering Pattern
- Memory Pool Pattern
- Interrupt Driven Pattern

Safety-Critical Notes
---------------------
Use this pattern with documented assumptions, bounded timing evidence, and hazard-linked tests.

Where to Start
--------------
1. Read ``theory.rst``.
2. Run ``zero-copy.cpp``.
3. Explore the examples from simple to domain-specific.

Notes
-----
Adapt constants, queue depths, and timeout policies to your board and safety target.
