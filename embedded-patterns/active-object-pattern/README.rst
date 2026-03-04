==========================================
Active Object Pattern
==========================================

Summary
-------
Serializes object state changes through message queues and private execution context.

Key Characteristics
-------------------
- Deterministic and auditable behavior
- Bounded resource usage
- Clear failure-handling paths
- Reusable integration structure

Quick Diagram
-------------

.. code-block:: text

    source -> ActiveObject -> sink

Use Cases
---------
- Motor-control command pipelines
- Sensor-fusion workers
- Telemetry packet assembly

Files in This Folder
--------------------
- ``theory.rst`` — Design rationale and trade-offs
- ``active-object.cpp`` — Minimal executable baseline
- ``example-1.cpp`` — Scenario implementation
- ``example-2.cpp`` — Scenario implementation
- ``example-motor-control.cpp`` — Scenario implementation
- ``example-sensor-fusion.cpp`` — Scenario implementation
- ``example-telemetry.cpp`` — Scenario implementation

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
- ``example-motor-control.cpp`` — Motor Control
- ``example-sensor-fusion.cpp`` — Sensor Fusion
- ``example-telemetry.cpp`` — Telemetry

How to Build
------------
.. code-block:: bash

    g++ -std=c++17 active-object.cpp -o pattern
    ./pattern

Related Patterns
----------------
- Event Queue Pattern
- Publish Subscribe Pattern
- State Machine Pattern

Safety-Critical Notes
---------------------
Use this pattern with documented assumptions, bounded timing evidence, and hazard-linked tests.

Where to Start
--------------
1. Read ``theory.rst``.
2. Run ``active-object.cpp``.
3. Explore the examples from simple to domain-specific.

Notes
-----
Adapt constants, queue depths, and timeout policies to your board and safety target.
