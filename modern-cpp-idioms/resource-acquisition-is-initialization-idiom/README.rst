==========================================
Resource Acquisition Is Initialization Idiom
==========================================

Summary
-------
Binds resource lifetime to object lifetime.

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
- Ownership-safe APIs
- Compile-time polymorphism
- Exception-safe value semantics

Files in This Folder
--------------------
- ``theory.rst`` — Architectural rationale and trade-offs
- ``resource-acquisition-is-initialization-idiom.cpp`` — Minimal executable baseline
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

    g++ -std=c++17 resource-acquisition-is-initialization-idiom.cpp -o pattern
    ./pattern

Related Patterns
----------------
- Copy And Swap Idiom
- Curiously Recurring Template Pattern Idiom
- Expression Template Idiom

Where to Start
--------------
1. Read ``theory.rst`` for design rationale.
2. Run ``resource-acquisition-is-initialization-idiom.cpp`` baseline.
3. Explore examples in increasing complexity.

Notes
-----
Adapt naming and policies to your domain and deployment constraints.
