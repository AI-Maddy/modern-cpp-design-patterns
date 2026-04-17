# :material-floor-plan: Structural Patterns

Structural patterns are concerned with how classes and objects are composed to form larger structures. They use inheritance and composition to assemble objects into new functionality, while keeping those structures flexible and efficient. In modern C++, structural patterns are often realized through template-based composition, `std::variant`, policy classes, wrapper types, and smart pointer delegation, enabling zero-cost abstractions and compile-time interface checking via concepts.

<div class="grid cards" markdown>

- :material-adapter: **[Adapter](adapter.md)**

    Convert the interface of a class into another interface clients expect. Use when integrating legacy code or third-party libraries.

- :material-bridge: **[Bridge](bridge.md)**

    Decouple an abstraction from its implementation so both can vary independently. Use when you want to avoid a permanent binding between abstraction and implementation.

- :material-tree: **[Composite](composite.md)**

    Compose objects into tree structures to represent part-whole hierarchies. Use when clients should treat individual objects and compositions uniformly.

- :material-layers-plus: **[Decorator](decorator.md)**

    Attach additional responsibilities to an object dynamically. Use when extension by subclassing would lead to a combinatorial explosion of subclasses.

- :material-door-open: **[Facade](facade.md)**

    Provide a simplified interface to a complex subsystem. Use when you want to layer a subsystem and define a simple entry point.

- :material-weight: **[Flyweight](flyweight.md)**

    Use sharing to support large numbers of fine-grained objects efficiently by separating intrinsic from extrinsic state. Use when memory overhead from many objects is significant.

- :material-shield-account: **[Proxy](proxy.md)**

    Provide a surrogate or placeholder for another object to control access to it. Use when you need lazy initialization, access control, logging, or caching.

</div>

## Pattern Comparison

| Pattern | Core Mechanism | Primary Goal | Key Trade-off |
|---|---|---|---|
| **Adapter** | Wraps an incompatible interface | Interface compatibility | Adds a translation layer |
| **Bridge** | Separates abstraction from impl via composition | Independent variation | More upfront design complexity |
| **Composite** | Recursive tree structure with uniform interface | Treat leaf and composite uniformly | Overly general — hard to restrict component types |
| **Decorator** | Chains wrappers that add behavior | Dynamic feature addition | Many small objects; order-dependent behavior |
| **Facade** | Single entry point over subsystem | Simplicity for clients | May hide important subsystem flexibility |
| **Flyweight** | Shared intrinsic state + extrinsic per-call state | Memory efficiency at scale | External state management complexity |
| **Proxy** | Intermediary that controls access | Controlled / deferred access | Extra indirection on every call |
