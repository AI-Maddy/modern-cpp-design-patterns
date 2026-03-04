==========================================
Isr Deferred Work Pattern
==========================================

Summary
-------
Splits hard interrupt capture from deferred bottom-half processing.

Key Characteristics
-------------------
- Deterministic and auditable behavior
- Bounded resource usage
- Clear failure-handling paths
- Reusable integration structure

Quick Diagram
-------------

.. code-block:: text

    source -> DeferredQueue -> sink

Use Cases
---------
- UART packet parsing
- SPI DMA completion processing
- Button debounce workers

Files in This Folder
--------------------
- ``theory.rst`` — Design rationale and trade-offs
- ``isr-deferred.cpp`` — Minimal executable baseline
- ``example-1.cpp`` — Scenario implementation
- ``example-2.cpp`` — Scenario implementation
- ``example-gpio-debounce.cpp`` — Scenario implementation
- ``example-spi-dma.cpp`` — Scenario implementation
- ``example-uart-bottom-half.cpp`` — Scenario implementation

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
- ``example-gpio-debounce.cpp`` — Gpio Debounce
- ``example-spi-dma.cpp`` — Spi Dma
- ``example-uart-bottom-half.cpp`` — Uart Bottom Half

How to Build
------------
.. code-block:: bash

    g++ -std=c++17 isr-deferred.cpp -o pattern
    ./pattern

Related Patterns
----------------
- Interrupt Driven Pattern
- Event Queue Pattern
- Active Object Pattern

Safety-Critical Notes
---------------------
Use this pattern with documented assumptions, bounded timing evidence, and hazard-linked tests.

Where to Start
--------------
1. Read ``theory.rst``.
2. Run ``isr-deferred.cpp``.
3. Explore the examples from simple to domain-specific.

Notes
-----
Adapt constants, queue depths, and timeout policies to your board and safety target.
