==========================================
Hardware Abstraction Layer
==========================================

Summary
-------
Abstracts MCU peripherals behind stable interfaces for portability and testability.

Key Characteristics
-------------------
- Deterministic and auditable behavior
- Bounded resource usage
- Clear failure-handling paths
- Reusable integration structure

Quick Diagram
-------------

.. code-block:: text

    source -> HalAdapter -> sink

Use Cases
---------
- I2C sensor stack portability
- SPI flash drivers
- ADC sampling chains

Files in This Folder
--------------------
- ``theory.rst`` — Design rationale and trade-offs
- ``hal.cpp`` — Minimal executable baseline
- ``example-1.cpp`` — Scenario implementation
- ``example-2.cpp`` — Scenario implementation
- ``example-adc-hal.cpp`` — Scenario implementation
- ``example-i2c-hal.cpp`` — Scenario implementation
- ``example-spi-hal.cpp`` — Scenario implementation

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
- ``example-adc-hal.cpp`` — Adc Hal
- ``example-i2c-hal.cpp`` — I2c Hal
- ``example-spi-hal.cpp`` — Spi Hal

How to Build
------------
.. code-block:: bash

    g++ -std=c++17 hal.cpp -o pattern
    ./pattern

Related Patterns
----------------
- Driver Template Pattern
- Publish Subscribe Pattern
- Zero Copy Pattern

Safety-Critical Notes
---------------------
Use this pattern with documented assumptions, bounded timing evidence, and hazard-linked tests.

Where to Start
--------------
1. Read ``theory.rst``.
2. Run ``hal.cpp``.
3. Explore the examples from simple to domain-specific.

Notes
-----
Adapt constants, queue depths, and timeout policies to your board and safety target.
