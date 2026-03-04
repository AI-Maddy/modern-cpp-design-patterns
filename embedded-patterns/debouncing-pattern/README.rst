==========================================
Debouncing Pattern
==========================================

Summary
-------
Filters transient edges from mechanical switches and noisy digital lines.

Key Characteristics
-------------------
- Deterministic and auditable behavior
- Bounded resource usage
- Clear failure-handling paths
- Reusable integration structure

Quick Diagram
-------------

.. code-block:: text

    source -> DebounceFilter -> sink

Use Cases
---------
- Button press detection
- Keypad scanning
- Rotary encoder cleanup

Files in This Folder
--------------------
- ``theory.rst`` — Design rationale and trade-offs
- ``debouncing.cpp`` — Minimal executable baseline
- ``example-1.cpp`` — Scenario implementation
- ``example-2.cpp`` — Scenario implementation
- ``example-gpio.cpp`` — Scenario implementation
- ``example-keypad.cpp`` — Scenario implementation
- ``example-rotary-encoder.cpp`` — Scenario implementation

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
- ``example-gpio.cpp`` — Gpio
- ``example-keypad.cpp`` — Keypad
- ``example-rotary-encoder.cpp`` — Rotary Encoder

How to Build
------------
.. code-block:: bash

    g++ -std=c++17 debouncing.cpp -o pattern
    ./pattern

Related Patterns
----------------
- Interrupt Driven Pattern
- Event Queue Pattern
- State Machine Pattern

Where to Start
--------------
1. Read ``theory.rst``.
2. Run ``debouncing.cpp``.
3. Explore the examples from simple to domain-specific.

Notes
-----
Adapt constants, queue depths, and timeout policies to your board and safety target.
