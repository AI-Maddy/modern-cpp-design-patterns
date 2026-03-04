==========================================
Publish Subscribe Pattern
==========================================

Summary
-------
Decouples producers and consumers using typed topic channels.

Key Characteristics
-------------------
- Deterministic and auditable behavior
- Bounded resource usage
- Clear failure-handling paths
- Reusable integration structure

Quick Diagram
-------------

.. code-block:: text

    source -> TopicBus -> sink

Use Cases
---------
- Sensor fusion fan-out
- Telemetry routing
- Event gateway modules

Files in This Folder
--------------------
- ``theory.rst`` — Design rationale and trade-offs
- ``publish-subscribe.cpp`` — Minimal executable baseline
- ``example-1.cpp`` — Scenario implementation
- ``example-2.cpp`` — Scenario implementation
- ``example-event-router.cpp`` — Scenario implementation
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
- ``example-event-router.cpp`` — Event Router
- ``example-sensor-fusion.cpp`` — Sensor Fusion
- ``example-telemetry.cpp`` — Telemetry

How to Build
------------
.. code-block:: bash

    g++ -std=c++17 publish-subscribe.cpp -o pattern
    ./pattern

Related Patterns
----------------
- Event Queue Pattern
- Active Object Pattern
- State Machine Pattern

Where to Start
--------------
1. Read ``theory.rst``.
2. Run ``publish-subscribe.cpp``.
3. Explore the examples from simple to domain-specific.

Notes
-----
Adapt constants, queue depths, and timeout policies to your board and safety target.
