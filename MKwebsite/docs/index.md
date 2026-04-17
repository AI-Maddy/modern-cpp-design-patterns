# :material-code-braces: Modern C++ Design Patterns

!!! tip "One reference to bridge classical patterns, modern C++, and embedded engineering."

This repository is a comprehensive, industry-grade reference for implementing design patterns in modern C++ (C++17/20/23), with a strong emphasis on embedded systems, real-time constraints, safety-critical behavior, and hardware-aware architectures. It combines three major domains: classical GoF design patterns, modern C++ idioms and language features, and embedded systems patterns used in automotive, medical, avionics, and industrial systems. Each pattern includes a rich theory document, a minimal modern C++ implementation, multiple real-world examples, and embedded considerations covering timing, memory, ISR safety, and RTOS integration.

## :material-map: Navigate by Category

<div class="grid cards" markdown>

-   :material-transit-connection-variant: **[Behavioral](behavioral/index.md)**

    ---

    How objects communicate and distribute responsibility.

    **11 patterns** — Strategy, Observer, Command, State, and more.

-   :material-creation: **[Creational](creational/index.md)**

    ---

    Flexible object construction and instantiation.

    **5 patterns** — Factory Method, Builder, Singleton, and more.

-   :material-layers: **[Structural](structural/index.md)**

    ---

    Object composition and interface adaptation.

    **7 patterns** — Adapter, Bridge, Decorator, Proxy, and more.

-   :material-code-greater-than: **[Modern C++ Idioms](modern-cpp-idioms/index.md)**

    ---

    C++-specific language techniques for idiomatic code.

    **11 idioms** — RAII, CRTP, PImpl, Type Erasure, and more.

-   :material-chip: **[Embedded Patterns](embedded-patterns/index.md)**

    ---

    Real-time, resource-constrained, safety-critical systems.

    **17 patterns** — State Machine, Memory Pool, Watchdog, and more.

</div>

## :material-table: Quick Reference

### :material-transit-connection-variant: Behavioral (11)

| Pattern | Intent |
|---|---|
| [Chain of Responsibility](behavioral/chain-of-responsibility.md) | Pass requests along a handler chain |
| [Command](behavioral/command.md) | Encapsulate requests as objects |
| [Interpreter](behavioral/interpreter.md) | Grammar-based expression evaluation |
| [Iterator](behavioral/iterator.md) | Sequential collection traversal |
| [Mediator](behavioral/mediator.md) | Centralize object communication |
| [Memento](behavioral/memento.md) | Capture and restore object state |
| [Observer](behavioral/observer.md) | Event-driven state-change notification |
| [State](behavioral/state.md) | Behavior varies with internal state |
| [Strategy](behavioral/strategy.md) | Interchangeable algorithm families |
| [Template Method](behavioral/template-method.md) | Algorithm skeleton with overridable steps |
| [Visitor](behavioral/visitor.md) | New operations without changing classes |

### :material-creation: Creational (5)

| Pattern | Intent |
|---|---|
| [Abstract Factory](creational/abstract-factory.md) | Families of related objects |
| [Builder](creational/builder.md) | Complex object step-by-step construction |
| [Factory Method](creational/factory-method.md) | Subclass-controlled instantiation |
| [Prototype](creational/prototype.md) | Clone-based object creation |
| [Singleton](creational/singleton.md) | Single shared instance |

### :material-layers: Structural (7)

| Pattern | Intent |
|---|---|
| [Adapter](structural/adapter.md) | Interface compatibility bridge |
| [Bridge](structural/bridge.md) | Abstraction from implementation |
| [Composite](structural/composite.md) | Tree structures of objects |
| [Decorator](structural/decorator.md) | Dynamic behavior addition |
| [Facade](structural/facade.md) | Simplified subsystem interface |
| [Flyweight](structural/flyweight.md) | Shared fine-grained objects |
| [Proxy](structural/proxy.md) | Controlled access surrogate |

### :material-code-greater-than: Modern C++ Idioms (11)

| Idiom | Purpose |
|---|---|
| [Copy and Swap](modern-cpp-idioms/copy-and-swap.md) | Exception-safe assignment |
| [CRTP](modern-cpp-idioms/crtp.md) | Static polymorphism without vtable |
| [Expression Template](modern-cpp-idioms/expression-template.md) | Lazy evaluation, zero-overhead math |
| [Named Constructor](modern-cpp-idioms/named-constructor.md) | Readable factory methods |
| [NVI](modern-cpp-idioms/nvi.md) | Controlled virtual interface |
| [Perfect Forwarding](modern-cpp-idioms/perfect-forwarding.md) | Value-category-preserving forwarding |
| [PImpl](modern-cpp-idioms/pimpl.md) | ABI isolation and compilation firewall |
| [RAII](modern-cpp-idioms/raii.md) | Scope-bound resource management |
| [Rule of Five](modern-cpp-idioms/rule-of-five.md) | Complete copy/move semantics |
| [Rule of Zero](modern-cpp-idioms/rule-of-zero.md) | Let the compiler do the work |
| [Type Erasure](modern-cpp-idioms/type-erasure.md) | Polymorphism without inheritance |

### :material-chip: Embedded Patterns (17)

| Pattern | Use Case |
|---|---|
| [Active Object](embedded-patterns/active-object.md) | Async method execution in own thread |
| [Circular Buffer](embedded-patterns/circular-buffer.md) | Lock-free ISR/task data transfer |
| [Debouncing](embedded-patterns/debouncing.md) | Mechanical input signal stabilization |
| [Double Buffering](embedded-patterns/double-buffering.md) | Tear-free producer/consumer data |
| [Driver Template](embedded-patterns/driver-template.md) | Portable hardware abstraction |
| [Event Queue](embedded-patterns/event-queue.md) | ISR-deferred event processing |
| [HAL](embedded-patterns/hal.md) | Hardware-independent application layer |
| [Interrupt-Driven](embedded-patterns/interrupt-driven.md) | Responsive hardware event handling |
| [ISR Deferred Work](embedded-patterns/isr-deferred.md) | Minimal ISR, safe background processing |
| [Memory Pool](embedded-patterns/memory-pool.md) | Deterministic allocation without heap |
| [Publish-Subscribe](embedded-patterns/publish-subscribe.md) | Decoupled component messaging |
| [RTOS Task](embedded-patterns/rtos-task.md) | Structured concurrent task design |
| [Safety Monitor](embedded-patterns/safety-monitor.md) | Continuous system health supervision |
| [State Machine](embedded-patterns/state-machine.md) | Event-driven control flow |
| [Time-Triggered](embedded-patterns/time-triggered.md) | Deterministic periodic scheduling |
| [Watchdog](embedded-patterns/watchdog.md) | Hardware reset on software hang |
| [Zero-Copy](embedded-patterns/zero-copy.md) | High-throughput buffer-less data transfer |
