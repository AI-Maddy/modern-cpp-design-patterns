# :material-transit-connection-variant: Behavioral Patterns

!!! info "About Behavioral Patterns"
    Behavioral patterns are concerned with the assignment of responsibilities between objects and the algorithms that operate on them. Rather than focusing on how objects are created or composed, they describe the patterns of communication between classes and objects at runtime. These patterns increase flexibility in carrying out communication, reduce tight coupling between senders and receivers, and allow behaviors to vary independently of the objects that use them. In C++, behavioral patterns are frequently implemented with virtual dispatch, `std::function`, lambdas, `std::variant`, and template-based policy injection to achieve both runtime flexibility and compile-time efficiency.

<div class="grid cards" markdown>

- :material-link-variant: **[Chain of Responsibility](chain-of-responsibility.md)**

    Pass requests along a handler chain until one handles it.

- :material-play-box: **[Command](command.md)**

    Encapsulate a request as an object to support undo, queuing, and logging.

- :material-translate: **[Interpreter](interpreter.md)**

    Define a grammar and an interpreter to evaluate sentences in that language.

- :material-format-list-bulleted: **[Iterator](iterator.md)**

    Sequentially access elements of a collection without exposing its internals.

- :material-hub: **[Mediator](mediator.md)**

    Centralize complex object interactions through a single mediator object.

- :material-content-save: **[Memento](memento.md)**

    Capture and restore an object's internal state without violating encapsulation.

- :material-eye: **[Observer](observer.md)**

    Notify dependent objects automatically when a subject's state changes.

- :material-state-machine: **[State](state.md)**

    Allow an object to alter its behavior when its internal state changes.

- :material-swap-horizontal: **[Strategy](strategy.md)**

    Define a family of interchangeable algorithms and select one at runtime.

- :material-file-tree: **[Template Method](template-method.md)**

    Define an algorithm skeleton in a base class, deferring steps to subclasses.

- :material-walk: **[Visitor](visitor.md)**

    Add new operations to an object structure without modifying its classes.

</div>

| Pattern | Intent | When to Use |
|---|---|---|
| :material-link-variant: Chain of Responsibility | Pass a request along a chain of handlers, where each handler decides to process or forward it. | When more than one object may handle a request and the handler is not known a priori; when you want to issue a request without specifying the receiver explicitly. |
| :material-play-box: Command | Encapsulate a request as an object, allowing parameterization, queuing, logging, and undoable operations. | When you need to parameterize objects with operations, support undo/redo, implement transactional behavior, or queue and log requests. |
| :material-translate: Interpreter | Define a grammar for a language and provide an interpreter to deal with that grammar. | When you need to interpret sentences in a simple language, such as a scripting language, expression evaluator, or configuration parser. |
| :material-format-list-bulleted: Iterator | Provide a way to sequentially access elements of an aggregate object without exposing its underlying representation. | When you need a standard way to traverse a collection, or when you want to support multiple simultaneous traversals of a collection. |
| :material-hub: Mediator | Define an object that encapsulates how a set of objects interact, promoting loose coupling by keeping objects from referring to each other explicitly. | When many objects communicate in complex, tightly coupled ways; when reusing an object is difficult because it refers to and communicates with many other objects. |
| :material-content-save: Memento | Capture and externalize an object's internal state so the object can be restored to that state later, without violating encapsulation. | When a snapshot of an object's state must be saved to implement undo, rollback, or checkpointing operations. |
| :material-eye: Observer | Define a one-to-many dependency so that when one object changes state, all its dependents are notified and updated automatically. | When a change in one object requires changing others and you don't know how many objects need to change; when objects should be able to notify other objects without making assumptions about who those objects are. |
| :material-state-machine: State | Allow an object to alter its behavior when its internal state changes, appearing to change its class. | When an object's behavior depends on its state and must change at runtime; when operations have large multi-part conditional statements that depend on the object's state. |
| :material-swap-horizontal: Strategy | Define a family of algorithms, encapsulate each one, and make them interchangeable, letting the algorithm vary independently from clients that use it. | When you want to define a class that will have one behavior that is similar to other behaviors in a list; when you need different variants of an algorithm. |
| :material-file-tree: Template Method | Define the skeleton of an algorithm in a base class, deferring some steps to subclasses without changing the algorithm's structure. | When you want to let subclasses redefine certain steps of an algorithm without changing the algorithm's overall structure; when common behavior should be factored into a single class. |
| :material-walk: Visitor | Represent an operation to be performed on elements of an object structure, letting you define a new operation without changing the classes of the elements it operates on. | When you need to perform many distinct and unrelated operations on an object structure, and you want to avoid polluting their classes with these operations. |
