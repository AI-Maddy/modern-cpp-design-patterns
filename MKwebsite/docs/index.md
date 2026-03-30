# Modern C++ Design Patterns

!!! tip "One reference to bridge classical patterns, modern C++, and embedded engineering."

This repository is a comprehensive, industry-grade reference for implementing design patterns in modern C++ (C++17/20/23), with a strong emphasis on embedded systems, real-time constraints, safety-critical behavior, and hardware-aware architectures. It combines three major domains: classical GoF design patterns, modern C++ idioms and language features, and embedded systems patterns used in automotive, medical, avionics, and industrial systems. Each pattern includes a rich theory document, a minimal modern C++ implementation, multiple real-world examples, and embedded considerations covering timing, memory, ISR safety, and RTOS integration.

## What's Inside

| Category | Patterns | Focus |
|---|---|---|
| Behavioral | 11 | Object communication and responsibility |
| Creational | 5 | Object construction and instantiation |
| Structural | 7 | Object composition and interface adaptation |
| Modern C++ Idioms | 11 | C++-specific language techniques |
| Embedded Patterns | 17 | Real-time and safety-critical systems |

## Getting Started

Use the tabs at the top of the page to navigate between pattern categories:

- **[Behavioral](behavioral/index.md)** — Patterns that govern how objects communicate and distribute responsibility, including Strategy, Observer, Command, State, and more.
- **[Creational](creational/index.md)** — Patterns for constructing and instantiating objects in a flexible and decoupled way, including Factory Method, Builder, and Singleton.
- **[Structural](structural/index.md)** — Patterns for composing objects and adapting interfaces, including Adapter, Bridge, Decorator, and Proxy.
- **[Modern C++ Idioms](modern-cpp-idioms/index.md)** — C++-specific techniques such as RAII, CRTP, PImpl, Type Erasure, and the Rule of Five that form the backbone of idiomatic modern C++.
- **[Embedded Patterns](embedded-patterns/index.md)** — Patterns tailored for resource-constrained, real-time, and safety-critical systems including State Machine, Active Object, Memory Pool, and Watchdog Supervision.

## Quick Reference

### Behavioral (11)

- Chain of Responsibility
- Command
- Interpreter
- Iterator
- Mediator
- Memento
- Observer
- State
- Strategy
- Template Method
- Visitor

### Creational (5)

- Abstract Factory
- Builder
- Factory Method
- Prototype
- Singleton

### Structural (7)

- Adapter
- Bridge
- Composite
- Decorator
- Facade
- Flyweight
- Proxy

### Modern C++ Idioms (11)

- Copy and Swap
- CRTP (Curiously Recurring Template Pattern)
- Expression Template
- Named Constructor
- Non-Virtual Interface (NVI)
- Perfect Forwarding
- PImpl (Pointer to Implementation)
- RAII (Resource Acquisition Is Initialization)
- Rule of Five
- Rule of Zero
- Type Erasure

### Embedded Patterns (17)

- Active Object
- Circular Buffer
- Debouncing
- Double Buffering
- Driver Template
- Event Queue
- Hardware Abstraction Layer (HAL)
- Interrupt-Driven
- ISR Deferred Work
- Memory Pool
- Publish-Subscribe
- RTOS Task
- Safety Monitor
- State Machine
- Time-Triggered Architecture
- Watchdog Supervision
- Zero-Copy
