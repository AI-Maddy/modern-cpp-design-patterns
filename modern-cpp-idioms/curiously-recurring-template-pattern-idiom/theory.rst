==========================================
Curiously Recurring Template Pattern Idiom (Modern C++ Idiom)
==========================================

Overview
--------
Uses static polymorphism via derived type template parameter.

Intent
------
Use this approach to keep software architecture explicit, testable, and evolution-friendly.

Context in Modern C++
---------------------
This technique aligns well with explicit ownership, strong typing, and low-overhead abstractions.

Motivation
----------
As systems grow, ad-hoc structure leads to duplicate logic and fragile extension points.

Problem
-------
Virtual dispatch overhead is unnecessary in hot paths.

Solution
--------
Move polymorphic behavior to compile time with CRTP.

.. code-block:: text

    client -> abstraction -> implementation
               |                 ^
               v                 |
             policy ----------- contract

Real-Time Behavior
------------------
For latency-sensitive paths, keep allocations bounded and branch-heavy logic isolated.

Timing Diagram
--------------

.. code-block:: text

    request --> validate --> apply --> report

Modern C++ Implementation
-------------------------
- `constexpr` for compile-time constants
- `std::variant`/interfaces for explicit alternatives
- RAII for lifecycle guarantees
- Template constraints where helpful

.. code-block:: cpp

    // See curiously-recurring-template-pattern-idiom.cpp

Memory Model
------------
Prefer stack/value semantics; isolate heap ownership behind small APIs.

Safety Considerations
---------------------
Define invariants and error propagation strategy before implementation details.

Certification Notes (Safety-Critical Only)
------------------------------------------
.. note::
   For non-embedded pattern categories, apply certification guidance only when used inside
   regulated subsystems.

Structure
---------
- Public contract
- Core implementation
- Integration adapters
- Diagnostics hooks

Participants
------------
- Caller
- Coordinator
- Implementation object(s)
- Result/observer

Implementation Steps
--------------------
1. Define invariants and contract.
2. Implement minimal path.
3. Add extension hooks.
4. Validate behavior with examples.
5. Measure and optimize bottlenecks.

Multiple Examples
-----------------
Link to example files:
- ``example-1.cpp``
- ``example-2.cpp``
- ``example-3.cpp``
- ``example-4.cpp``
- ``example-5.cpp``

Performance Considerations
--------------------------
Track allocation count, branch complexity, and hot-path call depth.

Pitfalls
--------
- Hidden ownership transfer
- Unclear abstraction boundaries
- Over-generalization too early

Testing Strategy
----------------
Use scenario tests, boundary checks, and property-based assertions for invariants.

Integration Notes
-----------------
Integrate with logging and metrics to observe behavior under realistic workloads.

Related Patterns
----------------
- Copy And Swap Idiom
- Expression Template Idiom
- Named Constructor Idiom

Summary
-------
Curiously Recurring Template Pattern Idiom helps control complexity while preserving maintainable, testable C++ code.
