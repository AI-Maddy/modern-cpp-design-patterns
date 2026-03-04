==========================================
Modern C++ Design Patterns for Embedded Systems
==========================================

Overview
--------
This repository is a comprehensive, industry-grade reference for implementing
design patterns in modern C++ (C++17/20/23), with a strong emphasis on embedded
systems, real-time constraints, safety-critical behavior, and hardware-aware
architectures.

The project combines three major domains:

1. Classical GoF design patterns
2. Modern C++ idioms and language features
3. Embedded systems patterns used in automotive, medical, avionics, and industrial systems

Each pattern includes:
- A rich, deeply informative ``theory.rst`` file
- A minimal modern C++ implementation
- Multiple real-world examples
- ASCII diagrams for universal readability
- Embedded considerations (timing, memory, ISR, RTOS)
- Safety-critical notes where applicable

Goals
-----
- Provide a unified reference for modern C++ design patterns
- Bridge classical software patterns with embedded engineering realities
- Demonstrate safe, deterministic, and maintainable architectures
- Offer practical examples from real embedded domains
- Serve as a learning resource for engineers and students

Repository Structure
--------------------

.. code-block:: text

    modern-cpp-design-patterns/
    ├── creational/
    ├── structural/
    ├── behavioral/
    ├── modern-cpp-idioms/
    └── embedded-patterns/

Each category contains multiple pattern folders, and each folder includes:

.. code-block:: text

    <pattern-name>/
    ├── theory.rst
    ├── <pattern-name>.cpp
    ├── example-1.cpp
    ├── example-2.cpp
    ├── example-3.cpp
    └── README.rst

Pattern Categories
------------------

Creational Patterns
~~~~~~~~~~~~~~~~~~~
Factory Method, Abstract Factory, Builder, Prototype, Singleton, and more.

Structural Patterns
~~~~~~~~~~~~~~~~~~~
Adapter, Bridge, Composite, Decorator, Facade, Proxy, Flyweight.

Behavioral Patterns
~~~~~~~~~~~~~~~~~~~
Strategy, Observer, Command, State, Iterator, Mediator, Template Method, etc.

Modern C++ Idioms
~~~~~~~~~~~~~~~~~
RAII, pImpl, CRTP, Type Erasure, Concepts, SFINAE, Dependency Injection.

Embedded System Patterns
~~~~~~~~~~~~~~~~~~~~~~~~
A dedicated category capturing real-world embedded architectures:

- State Machine Pattern
- RTOS Task Pattern
- Interrupt-Driven Pattern
- ISR Deferred Work Pattern
- Hardware Abstraction Layer (HAL)
- Driver Template Pattern
- Active Object Pattern
- Double Buffering Pattern
- Circular Buffer Pattern
- Publish–Subscribe Pattern
- Event Queue Pattern
- Memory Pool Pattern
- Zero-Copy Pattern
- Watchdog Supervision Pattern
- Debouncing Pattern
- Time-Triggered Architecture
- Safety Monitor Pattern

These patterns include timing diagrams, memory models, safety considerations,
and certification notes (ISO 26262, DO-178C, IEC 62304) where applicable.

Modern C++ Focus
----------------
All implementations use modern C++ features:

- ``std::variant`` for state representation
- ``std::function`` for actions and callbacks
- ``constexpr`` for compile-time tables
- Concepts for type safety
- RAII for deterministic cleanup
- Zero dynamic allocation where required
- Threading primitives where appropriate

Embedded Systems Focus
----------------------
Patterns are designed with embedded constraints in mind:

- Deterministic execution
- ISR-safe design
- RTOS integration
- Memory pools and fragmentation avoidance
- Zero-copy data paths
- Watchdog integration
- Safety-critical behavior

ASCII Diagrams
--------------
All diagrams use ASCII to ensure readability across:

- GitHub
- Terminals
- IDE previews
- Plain-text viewers

Example:

.. code-block:: text

    +---------+      event1      +-----------+
    |  Idle   | ---------------> |  Running  |
    +---------+                  +-----------+

How to Build
------------
This repository uses CMake.

.. code-block:: bash

    mkdir build
    cd build
    cmake ..
    make

Who This Repository Is For
--------------------------
- Embedded systems engineers
- C++ developers transitioning to embedded domains
- Students learning design patterns
- Engineers preparing for interviews
- Professionals working in safety-critical industries

Contributions
-------------
Contributions are welcome. Please follow the folder structure and documentation
style used throughout the repository.

License
-------
MIT License.
