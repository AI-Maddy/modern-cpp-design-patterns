# :material-creation: Creational Patterns

!!! info "About Creational Patterns"
    Creational patterns abstract the object instantiation process, decoupling a system from how its objects are created, composed, and represented. They give the program more flexibility in deciding which objects need to be created for a given situation. By encapsulating the knowledge about which concrete classes are used and hiding how instances are created and assembled, creational patterns make systems easier to configure, test, and extend. In modern C++, they are commonly implemented using factory functions, `std::make_unique`, `std::make_shared`, builder method chaining, template parameters for policy injection, and `constexpr` factories for compile-time instantiation.

<div class="grid cards" markdown>

- :material-factory: **[Abstract Factory](abstract-factory.md)**

    Create families of related objects without specifying their concrete classes.

- :material-wrench: **[Builder](builder.md)**

    Separate complex object construction from its representation, step by step.

- :material-cog: **[Factory Method](factory-method.md)**

    Let subclasses decide which class to instantiate via a deferred factory method.

- :material-content-copy: **[Prototype](prototype.md)**

    Create new objects by cloning a prototypical instance.

- :material-numeric-1-circle: **[Singleton](singleton.md)**

    Ensure a class has exactly one instance with a global access point.

</div>

## Pattern Comparison

| Pattern | Intent | When to Use |
|---|---|---|
| Abstract Factory | Provide an interface for creating families of related or dependent objects without specifying their concrete classes. | When a system must be independent of how its products are created; when you need to enforce constraints on related products that must be used together; when you want to provide a class library of products and reveal only their interfaces. |
| Builder | Separate the construction of a complex object from its representation, allowing the same construction process to create different representations. | When the algorithm for creating a complex object should be independent of the parts that make up the object; when the construction process must allow different representations for the object being built; when you want to construct objects step by step. |
| Factory Method | Define an interface for creating an object, but let subclasses decide which class to instantiate, deferring instantiation to subclasses. | When a class cannot anticipate the class of objects it must create; when a class wants its subclasses to specify the objects it creates; when you want to localize the knowledge of which class gets created. |
| Prototype | Specify the kinds of objects to create using a prototypical instance, and create new objects by cloning this prototype. | When the classes to instantiate are specified at runtime; when you want to avoid building a class hierarchy of factories; when instances of a class can have only one of a few different combinations of state and it is more convenient to clone a prototype. |
| Singleton | Ensure a class has only one instance and provide a global point of access to it. | When exactly one object is needed to coordinate actions across a system, such as a logger, configuration manager, thread pool, or hardware register accessor; when the single instance must be accessible from a well-known access point. |
