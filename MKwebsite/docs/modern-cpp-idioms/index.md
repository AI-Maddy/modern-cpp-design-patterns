# Modern C++ Idioms

Modern C++ idioms are recurring solutions to common problems that arise specifically from the C++ language's semantics, memory model, and type system. Unlike GoF patterns, which are language-agnostic design solutions, C++ idioms exploit the language's unique features — deterministic destruction, value semantics, template metaprogramming, move semantics, and zero-overhead abstractions — to write code that is both safe and maximally efficient. Mastering these idioms is essential for writing idiomatic, maintainable, and high-performance C++17/20/23 code, particularly in environments where dynamic allocation, exceptions, or runtime overhead must be minimized.

<div class="grid cards" markdown>

- :material-swap-vertical: **[Copy and Swap](copy-and-swap.md)**

    Implement exception-safe copy assignment by constructing a temporary and swapping internals — strong safety guarantee with no self-assignment check needed.

- :material-family-tree: **[CRTP](crtp.md)**

    Achieve static polymorphism by having a derived class pass itself as a template argument to its base, eliminating virtual dispatch overhead entirely.

- :material-math-integral: **[Expression Template](expression-template.md)**

    Encode arithmetic expression trees as compile-time type hierarchies to defer and fuse evaluation, eliminating temporary allocations in numerical code.

- :material-tag: **[Named Constructor](named-constructor.md)**

    Replace ambiguous overloaded constructors with static factory methods that carry descriptive names, making object-creation intent explicit at call sites.

- :material-function-variant: **[Non-Virtual Interface (NVI)](nvi.md)**

    Expose a public non-virtual interface that calls private virtual hooks, letting the base class enforce invariants around every derived-class customization point.

- :material-transfer: **[Perfect Forwarding](perfect-forwarding.md)**

    Use forwarding references with `std::forward` to pass arguments into constructors or functions while preserving their lvalue/rvalue value category exactly.

- :material-eye-off: **[PImpl](pimpl.md)**

    Hide private implementation details behind an opaque pointer in a separate translation unit, decoupling public headers from implementation and stabilizing the ABI.

- :material-shield-lock: **[RAII](raii.md)**

    Bind resource lifetimes to object lifetimes — acquire in the constructor, release in the destructor — so cleanup is guaranteed even when exceptions are thrown.

- :material-numeric-5-circle: **[Rule of Five](rule-of-five.md)**

    When a class defines any one of destructor, copy-ctor, copy-assign, move-ctor, or move-assign, it must define all five to maintain correct ownership semantics.

- :material-numeric-0-circle: **[Rule of Zero](rule-of-zero.md)**

    Design classes so that no special member functions need to be written by delegating all resource management to RAII member types like `std::unique_ptr`.

- :material-eraser: **[Type Erasure](type-erasure.md)**

    Store and invoke objects of heterogeneous concrete types through a single uniform interface without requiring a shared base class or exposing type parameters.

</div>

## Quick Reference

| Idiom | Intent | When to Use |
|---|---|---|
| Copy and Swap | Implement the copy assignment operator in terms of copy construction and `swap` to provide strong exception safety and eliminate self-assignment checks. | When implementing value types that manage resources; when you need a simple, correct, and exception-safe copy assignment operator. |
| CRTP (Curiously Recurring Template Pattern) | Achieve static polymorphism by having a class template derive from a base class that is parameterized on the derived type, eliminating virtual dispatch overhead. | When you need polymorphic behavior at compile time with zero runtime overhead; when implementing mixins, static interfaces, or policy-based design for performance-critical code. |
| Expression Template | Represent arithmetic expressions as a tree of types at compile time, deferring evaluation and eliminating temporaries through lazy evaluation. | When implementing numerical libraries (linear algebra, DSP) where element-wise operations over arrays or vectors must be fused into a single pass to avoid allocating intermediate results. |
| Named Constructor | Use static factory methods with descriptive names instead of overloaded constructors to make object creation intent clear and unambiguous. | When a class has multiple constructors that accept the same parameter types but with different semantics; when the meaning of construction parameters is not self-evident from types alone. |
| Non-Virtual Interface (NVI) | Declare the public interface as non-virtual and use private or protected virtual functions for customization points, separating interface from implementation. | When you want to enforce pre- and post-conditions around overridable behavior; when you want to prevent derived classes from altering the overall algorithm structure while still allowing customization of specific steps. |
| Perfect Forwarding | Use forwarding references (`T&&`) with `std::forward` to pass arguments to another function while preserving their value category (lvalue or rvalue). | When writing generic wrapper functions, factory functions, or emplace-style APIs that must forward arguments to constructors or other functions without unnecessary copies. |
| PImpl (Pointer to Implementation) | Hide private implementation details behind an opaque pointer, placing the implementation in a separate translation unit to reduce compilation dependencies and binary coupling. | When you want to hide implementation details from public headers; when minimizing recompilation cascades; when providing a stable ABI across library versions. |
| RAII (Resource Acquisition Is Initialization) | Bind the lifetime of a resource to the lifetime of an object — acquire in the constructor, release in the destructor — guaranteeing cleanup even in the presence of exceptions. | Whenever a resource (memory, file handle, mutex, socket, hardware peripheral) must be acquired and deterministically released; foundational to all C++ resource management. |
| Rule of Five | If a class defines any one of destructor, copy constructor, copy assignment, move constructor, or move assignment, it should explicitly define all five to ensure correct resource ownership semantics. | When writing classes that manage resources directly (raw pointers, file descriptors, OS handles) and require custom copy or move semantics. |
| Rule of Zero | Design classes so they do not need to define any of the five special member functions by delegating resource management entirely to RAII member types such as `std::unique_ptr` or `std::vector`. | When a class's data members are themselves RAII types; preferred over the Rule of Five because it eliminates boilerplate and reduces the risk of resource management errors. |
| Type Erasure | Store and invoke objects of different concrete types through a single uniform interface without requiring a common base class, using templates and virtual dispatch internally. | When you need a polymorphic container for callable objects (`std::function`), heterogeneous type-safe storage (`std::any`), or a custom interface-based container without an inheritance hierarchy. |
