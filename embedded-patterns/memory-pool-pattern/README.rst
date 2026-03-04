==========================================
Memory Pool Pattern
==========================================

Summary
-------
Allocates fixed-size blocks from preallocated pools for deterministic memory behavior.

Key Characteristics
-------------------
- Deterministic and auditable behavior
- Bounded resource usage
- Clear failure-handling paths
- Reusable integration structure

Quick Diagram
-------------

.. code-block:: text

    source -> MemoryPool -> sink

Use Cases
---------
- Telemetry payload buffers
- BMS log records
- Sensor frame objects

Files in This Folder
--------------------
- ``theory.rst`` — Design rationale and trade-offs
- ``memory-pool.cpp`` — Minimal executable baseline
- ``example-1.cpp`` — Scenario implementation
- ``example-2.cpp`` — Scenario implementation
- ``example-bms-logging.cpp`` — Scenario implementation
- ``example-sensor-frame.cpp`` — Scenario implementation
- ``example-telemetry-buffer.cpp`` — Scenario implementation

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
- ``example-bms-logging.cpp`` — Bms Logging
- ``example-sensor-frame.cpp`` — Sensor Frame
- ``example-telemetry-buffer.cpp`` — Telemetry Buffer

How to Build
------------
.. code-block:: bash

    g++ -std=c++17 memory-pool.cpp -o pattern
    ./pattern

Related Patterns
----------------
- Zero Copy Pattern
- Event Queue Pattern
- Watchdog Supervision Pattern

Safety-Critical Notes
---------------------
Use this pattern with documented assumptions, bounded timing evidence, and hazard-linked tests.

Where to Start
--------------
1. Read ``theory.rst``.
2. Run ``memory-pool.cpp``.
3. Explore the examples from simple to domain-specific.

Notes
-----
Adapt constants, queue depths, and timeout policies to your board and safety target.
