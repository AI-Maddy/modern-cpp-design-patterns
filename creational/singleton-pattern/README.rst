==========================================
Singleton Pattern
==========================================

Summary
-------
Controls single-instance access with explicit lifetime and thread-safe retrieval.

Key Characteristics
-------------------
- Clear contract boundaries
- Maintainable extension points
- Test-oriented structure
- Modern C++ friendly design

Quick Diagram
-------------

.. code-block:: text

    input -> core -> output

Use Cases
---------
- Configurable object factories
- Platform-specific product families
- Controlled object lifecycle

Files in This Folder
--------------------
- ``theory.rst`` — Architectural rationale and trade-offs
- ``singleton-pattern.cpp`` — Minimal executable baseline
- ``example-1.cpp`` — Scenario implementation
- ``example-2.cpp`` — Scenario implementation
- ``example-3.cpp`` — Scenario implementation
- ``example-4.cpp`` — Scenario implementation
- ``example-5.cpp`` — Scenario implementation

Modern C++ Features Used
------------------------
- `constexpr`
- Strong value semantics
- RAII lifecycle control
- Generic programming where useful

Implementation Notes
--------------------
Start with correctness and observability, then optimize for measured hotspots.

Example Scenarios
-----------------
- ``example-1.cpp`` — Scenario 1
- ``example-2.cpp`` — Scenario 2
- ``example-3.cpp`` — Scenario 3
- ``example-4.cpp`` — Scenario 4
- ``example-5.cpp`` — Scenario 5

How to Build
------------
.. code-block:: bash

    g++ -std=c++17 singleton-pattern.cpp -o pattern
    ./pattern

Related Patterns
----------------
- Abstract Factory Pattern
- Builder Pattern
- Factory Method Pattern

Where to Start
--------------
1. Read ``theory.rst`` for design rationale.
2. Run ``singleton-pattern.cpp`` baseline.
3. Explore examples in increasing complexity.

Notes
-----
Adapt naming and policies to your domain and deployment constraints.
