# Embedded Patterns

Embedded patterns address the recurring architectural and implementation challenges that arise in resource-constrained, real-time, and safety-critical systems. Unlike general software design patterns, embedded patterns must contend with strict timing requirements, deterministic memory usage, interrupt service routine (ISR) safety, RTOS integration, hardware register access, and certification standards such as ISO 26262, IEC 62304, and DO-178C. Implemented in modern C++17/20/23, these patterns leverage `constexpr`, `std::atomic`, lock-free data structures, RAII wrappers for hardware resources, and zero-dynamic-allocation designs to produce firmware that is both maintainable and certifiably correct.

<div class="grid cards" markdown>

- :material-robot: **[Active Object](active-object.md)** — Decouple method invocation from execution using a private thread and message queue (actor model for embedded).

- :material-reload: **[Circular Buffer](circular-buffer.md)** — Lock-free or mutex-protected ring buffer for ISR-to-task data streaming with zero heap usage.

- :material-pulse: **[Debouncing](debouncing.md)** — Time-based or counter-based filter to suppress spurious transitions on mechanical or digital inputs.

- :material-layers: **[Double Buffering](double-buffering.md)** — Producer writes back-buffer while consumer reads front-buffer; atomic swap eliminates data tearing.

- :material-chip: **[Driver Template](driver-template.md)** — Policy-based skeleton enforcing init/read/write/deinit lifecycle for portable hardware drivers.

- :material-inbox: **[Event Queue](event-queue.md)** — ISR-safe queue that decouples event producers (ISRs, timers) from event consumers (application tasks).

- :material-layers-outline: **[HAL](hal.md)** — Hardware Abstraction Layer enabling application code to compile and test without physical hardware.

- :material-lightning-bolt: **[Interrupt-Driven](interrupt-driven.md)** — CPU-efficient I/O where peripherals signal completion via hardware interrupts instead of polling.

- :material-timer-sand: **[ISR Deferred Work](isr-deferred.md)** — Minimal ISR top-half posts work to a queue; bottom-half task handles heavy processing safely.

- :material-memory: **[Memory Pool](memory-pool.md)** — Pre-allocated fixed-size block allocator providing deterministic allocation time and no fragmentation.

- :material-broadcast: **[Publish-Subscribe](publish-subscribe.md)** — Broker-based event bus that decouples publishers from subscribers through topic-based routing.

- :material-run: **[RTOS Task](rtos-task.md)** — Independent RTOS tasks with private stacks and priorities communicating via queues and semaphores.

- :material-shield-check: **[Safety Monitor](safety-monitor.md)** — Independent monitoring entity that detects anomalies and enforces safe-state shutdown (ISO 26262).

- :material-state-machine: **[State Machine](state-machine.md)** — Discrete states with defined transitions making reactive control-flow explicit and verifiable.

- :material-clock-time-eight: **[Time-Triggered](time-triggered.md)** — Fixed cyclic schedule driven by hardware timer for deterministic, jitter-free hard real-time execution.

- :material-dog: **[Watchdog](watchdog.md)** — Hardware/software timer requiring periodic service; expiry triggers reset to recover from hangs.

- :material-arrow-right-bold: **[Zero-Copy](zero-copy.md)** — Pass pointers/references instead of copying data to minimize CPU load on large transfers.

</div>

## Pattern Summary Table

| Pattern | Intent | When to Use |
|---|---|---|
| Active Object | Decouple method execution from method invocation to achieve asynchronous behavior, running each object's methods in its own thread with a private message queue. | When an object must perform long-running or blocking operations without blocking the caller; when you need actor-style concurrency with a private thread per logical entity. |
| Circular Buffer | Implement a fixed-size, lock-free or mutex-protected ring buffer to transfer data between a producer and a consumer at different rates without dynamic allocation. | When streaming data between an ISR and a task, or between two tasks, with bounded latency and no heap usage; essential for UART, SPI, ADC sample pipelines. |
| Debouncing | Filter spurious transitions on a digital input signal (mechanical switch, encoder, GPIO) using time-based or counter-based confirmation before reporting a stable state. | When reading mechanical switches, buttons, or encoders where contact bounce causes multiple rapid transitions that must be interpreted as a single clean edge. |
| Double Buffering | Maintain two buffers — one being written by the producer and one being read by the consumer — and atomically swap them to eliminate tearing artifacts and reduce latency. | When rendering graphics to a display, transferring DMA blocks, or producing frames of data where the consumer must never see a partially updated buffer. |
| Driver Template | Define a reusable, policy-based skeleton for hardware peripheral drivers that separates the fixed driver lifecycle (init, read, write, deinit) from platform-specific register access. | When implementing drivers for multiple hardware variants that share the same logical interface but differ in register maps or communication protocols. |
| Event Queue | Maintain a thread-safe, ISR-safe queue of events or messages that decouple event producers (ISRs, peripherals, timers) from event consumers (application tasks). | When ISR execution time must be minimized by deferring work to a task context; when multiple event sources must be multiplexed onto a single processing loop. |
| Hardware Abstraction Layer (HAL) | Define a portable interface layer that abstracts all direct hardware register access, enabling the application layer to be compiled and tested independently of the target hardware. | When targeting multiple hardware platforms or simulation environments; when unit testing firmware logic without requiring physical hardware; when isolating platform-specific code for portability and certification. |
| Interrupt-Driven | Structure peripheral communication so that data transfer and event notification are driven by hardware interrupts rather than polling, freeing the CPU for other work between events. | When CPU utilization must be minimized during I/O; when latency to an external event must be bounded and predictable; when polling would waste cycles or miss events. |
| ISR Deferred Work | Minimize ISR execution time by performing only the minimum necessary work in the ISR (reading hardware registers, clearing flags) and posting the bulk of processing to a lower-priority task via a queue or semaphore. | When ISR processing is too lengthy to complete within interrupt context; when ISR work requires OS services (memory allocation, blocking calls) that are not ISR-safe. |
| Memory Pool | Pre-allocate a fixed number of fixed-size blocks at startup and dispense them from a free list, eliminating heap fragmentation and providing deterministic allocation time. | When dynamic allocation is required in a system where heap fragmentation or non-deterministic `malloc` latency is unacceptable; common in RTOS message buffers, network packet pools, and object caches. |
| Publish-Subscribe | Decouple event publishers from subscribers through a broker or message bus, where subscribers register interest in event types and publishers post events without knowledge of subscribers. | When multiple independent modules need to react to the same system events (sensor updates, fault notifications, mode changes) without creating direct dependencies between them. |
| RTOS Task | Structure application logic as independent RTOS tasks (threads), each with its own stack, priority, and periodic or event-driven activation, communicating via queues, semaphores, and mutexes. | When the application has multiple independent activities with different timing requirements that can benefit from RTOS scheduling; when response time guarantees must be made for individual activities. |
| Safety Monitor | Implement an independent monitoring entity that observes the outputs or behavior of a functional component and triggers a safe state or fault reaction when anomalies are detected. | When a system must meet functional safety requirements (ISO 26262 ASIL, IEC 62304 SIL) and needs an independent channel to verify correct operation and enforce safe shutdown. |
| State Machine | Model an object's lifecycle as a set of discrete states with defined transitions triggered by events or conditions, making complex reactive behavior explicit and verifiable. | When an object's behavior changes significantly based on its current state; when state transitions must be auditable and testable; fundamental to control software, protocol stacks, and mode management. |
| Time-Triggered Architecture | Structure the system's execution as a fixed cyclic schedule where all tasks are activated at predetermined time slots driven by a hardware timer, eliminating scheduling jitter. | When deterministic, jitter-free execution is required for hard real-time systems; when certification standards mandate analyzable worst-case execution time; in safety-critical automotive and avionics systems. |
| Watchdog Supervision | Use a hardware or software watchdog timer that must be periodically serviced (kicked) by the application; if the application hangs or enters an error state, the watchdog expires and triggers a reset or safe state. | When a system must recover autonomously from software faults, deadlocks, or runaway code; required by most functional safety standards as a hardware fault-detection mechanism. |
| Zero-Copy | Transfer data between system components by passing pointers or references to shared buffers rather than copying the data, minimizing CPU load and memory bandwidth. | When large data volumes (video frames, network packets, audio blocks) must be transferred between components with minimal latency; when DMA transfers must be integrated without intermediate buffering. |
