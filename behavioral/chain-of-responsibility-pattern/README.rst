==========================================
Chain Of Responsibility Pattern
==========================================

Summary
-------
Passes requests along handlers until one handles them.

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
- Workflow orchestration
- Algorithm selection
- Event-driven collaboration

Files in This Folder
--------------------
- ``theory.rst`` — Architectural rationale and trade-offs
- ``chain-of-responsibility-pattern.cpp`` — Minimal executable baseline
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

    g++ -std=c++17 chain-of-responsibility-pattern.cpp -o pattern
    ./pattern

Related Patterns
----------------
- Command Pattern
- Interpreter Pattern
- Iterator Pattern

Where to Start
--------------
1. Read ``theory.rst`` for design rationale.
2. Run ``chain-of-responsibility-pattern.cpp`` baseline.
3. Explore examples in increasing complexity.

Notes
-----
Adapt naming and policies to your domain and deployment constraints.
