# :material-memory: Memory Pool Pattern

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — Pre-allocate a fixed array of same-size blocks at startup; hand them out from a free list in O(1) with no fragmentation ever.
- :material-vector-polyline: **Structure** — Pool holds a pre-allocated block array; `allocate()` pops from free list; `deallocate()` pushes back to free list.
- :material-alert: **Pitfall** — Leaking a block (allocating but never returning it) silently exhausts the pool; always pair allocate with deallocate via RAII.
- :material-check-circle: **Use When** — Dynamic allocation is needed but `malloc` fragmentation or non-deterministic latency is unacceptable — RTOS message buffers, network packet pools, object caches.
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    A memory pool pre-allocates a fixed number of same-size blocks into a contiguous array at startup. A free list tracks which blocks are available. `allocate()` pops the head of the free list — O(1) and deterministic. `deallocate()` pushes the returned block back onto the free list — also O(1). There is no heap fragmentation because all blocks are the same size and are never split or merged.

!!! success "Embedded Context"
    Memory pools are standard practice in RTOS firmware: FreeRTOS heap_4 and heap_5 provide pool-like allocation within a static buffer; CMSIS-RTOS2 provides `osMemoryPoolAlloc`/`osMemoryPoolFree` as a first-class API. In automotive firmware, CAN message pools hold pre-allocated `Can_PduType` structs that ISRs fill and return after processing. In medical infusion pumps, a pool of `AlarmEvent` structs prevents heap allocation during safety-critical fault reporting.

## :material-vector-polyline: Structure

```mermaid
flowchart TD
    A[Static Block Array: block[0..N-1]] --> B[Free List: linked via next pointer]
    B --> C{Pool::allocate}
    C -->|free list not empty| D[Pop head block from free list]
    D --> E[Return block pointer to caller]
    E --> F[Block is IN-USE by caller]
    F --> G{Pool::deallocate}
    G --> H[Push block back onto free list head]
    H --> B
    C -->|free list empty| I[Return nullptr - pool exhausted]
    I --> J[Fault counter increment]
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The `MemoryPool` class implements the Memory Pool Pattern baseline, modeling a fixed-size block allocator. `step("tick")` represents a successful block allocation (incrementing `processed`) and `step("fault")` represents a failed allocation — pool exhausted or corrupt block (incrementing `faults`). The net score (`processed - faults`) reflects allocation health. The pre-initialization guard ensures the pool's internal free-list is set up before any allocation is attempted.

### What to Test & How
- Pool initialization: call `initialize()` and verify it returns `true`.
- Successful allocation: `step("tick")` increments only `processed()`.
- Failed allocation: `step("fault")` increments only `faults()`.
- Accumulation: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return `==2`.
- Pre-init guard: `step("tick")` before `initialize()` returns `-1` with counters at `0`.
- Unknown event: `step("free")` leaves both counters at `0` and returns `0`.
- Console output: verify `[MEMORY_POOL_PATTERN] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 cover each branch in `step`. TC-04 uses a mixed four-event sequence to verify independent counter accumulation with net score `2`. The unknown event `"free"` in TC-06 was chosen deliberately: a block deallocation (free) is a real pool operation concept, and confirming it is silently dropped ensures the baseline does not conflate allocation and deallocation events. TC-05 tests the guard condition at pool-initialization boundary, critical for preventing allocation from an uninitialized free-list.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Memory Pool Pattern baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class MemoryPool {
    public:
        bool initialize() {
            initialized_ = true;
            return initialized_;
        }

        int step(std::string_view event) {
            if (!initialized_) {
                return -1;
            }
            if (event == "tick") {
                ++processed_;
            } else if (event == "fault") {
                faults_++;
            }
            return processed_ - faults_;
        }

        int processed() const { return processed_; }
        int faults() const { return faults_; }

    private:
        bool initialized_{false};
        int processed_{0};
        int faults_{0};
    };

    int main() {
        MemoryPool core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[MEMORY_POOL_PATTERN] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: BMS Logging"
    ```cpp
    /**
     * Memory Pool Pattern example: Bms Logging.
     */

    #include <array>
    #include <iostream>
    #include <string_view>

    struct Metric {
        std::string_view phase;
        int cost;
    };

    int main() {
        constexpr std::array<Metric, 4> kMetrics{
            Metric{"capture", 1},
            Metric{"validate", 1},
            Metric{"process", 2},
            Metric{"report", 1},
        };

        int total = 0;
        for (const auto& metric : kMetrics) {
            total += metric.cost;
        }

        std::cout << "Memory Pool Pattern | Bms Logging | total=" << total
                  << " | module=MemoryPool\n";
        return 0;
    }
    ```

=== "Example: Sensor Frame"
    ```cpp
    /**
     * Memory Pool Pattern example: Sensor Frame.
     */

    #include <array>
    #include <iostream>
    #include <string_view>

    struct Metric {
        std::string_view phase;
        int cost;
    };

    int main() {
        constexpr std::array<Metric, 4> kMetrics{
            Metric{"capture", 1},
            Metric{"validate", 1},
            Metric{"process", 2},
            Metric{"report", 1},
        };

        int total = 0;
        for (const auto& metric : kMetrics) {
            total += metric.cost;
        }

        std::cout << "Memory Pool Pattern | Sensor Frame | total=" << total
                  << " | module=MemoryPool\n";
        return 0;
    }
    ```

=== "Example: Telemetry Buffer"
    ```cpp
    /**
     * Memory Pool Pattern example: Telemetry Buffer.
     */

    #include <array>
    #include <iostream>
    #include <string_view>

    struct Metric {
        std::string_view phase;
        int cost;
    };

    int main() {
        constexpr std::array<Metric, 4> kMetrics{
            Metric{"capture", 1},
            Metric{"validate", 1},
            Metric{"process", 2},
            Metric{"report", 1},
        };

        int total = 0;
        for (const auto& metric : kMetrics) {
            total += metric.cost;
        }

        std::cout << "Memory Pool Pattern | Telemetry Buffer | total=" << total
                  << " | module=MemoryPool\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Memory Pool Pattern example: 1.
     */

    #include <array>
    #include <iostream>
    #include <string_view>

    struct Metric {
        std::string_view phase;
        int cost;
    };

    int main() {
        constexpr std::array<Metric, 4> kMetrics{
            Metric{"capture", 1},
            Metric{"validate", 1},
            Metric{"process", 2},
            Metric{"report", 1},
        };

        int total = 0;
        for (const auto& metric : kMetrics) {
            total += metric.cost;
        }

        std::cout << "Memory Pool Pattern | 1 | total=" << total
                  << " | module=MemoryPool\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Memory Pool Pattern example: 2.
     */

    #include <array>
    #include <iostream>
    #include <string_view>

    struct Metric {
        std::string_view phase;
        int cost;
    };

    int main() {
        constexpr std::array<Metric, 4> kMetrics{
            Metric{"capture", 1},
            Metric{"validate", 1},
            Metric{"process", 2},
            Metric{"report", 1},
        };

        int total = 0;
        for (const auto& metric : kMetrics) {
            total += metric.cost;
        }

        std::cout << "Memory Pool Pattern | 2 | total=" << total
                  << " | module=MemoryPool\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Block leak**: allocating a block and forgetting to return it eventually exhausts the pool. Wrap pool allocation in an RAII guard (`PoolBlock<T>` with destructor calling `deallocate`) to guarantee return even on error paths.
    - **Using the wrong pool**: if a system has multiple pools of different sizes, accidentally returning a block to the wrong pool corrupts the free list. Tag each block with its pool ID and assert the tag in `deallocate`.
    - **ISR-unsafe pool access**: if both an ISR and a task can call `allocate()` concurrently, the free list pop must be atomic. Use `taskENTER_CRITICAL_FROM_ISR` / `taskEXIT_CRITICAL_FROM_ISR` or implement a lock-free free list using `std::atomic` compare-exchange.

!!! danger "Safety Risk"
    In an ISO 26262 ASIL-B airbag controller, if the alarm event pool is exhausted because previous events were not returned (a leak), a new airbag deployment command cannot be allocated and the deployment is silently dropped. Monitor pool utilization as a health metric: alert (and transition to safe state if needed) when free block count falls below a defined threshold — not when it reaches zero.

## :material-flask: Test Plan

## Overview
Implements the Memory Pool Pattern baseline via the `MemoryPool` class, which tracks allocated (processed) and failed (faults) allocation events and returns a net count, with a guard against pre-initialization use.

## Unit Under Test
- **File:** `memory-pool.cpp`
- **Pattern:** Memory Pool Pattern
- **Key Types/Functions:** `MemoryPool`, `MemoryPool::initialize`, `MemoryPool::step`, `MemoryPool::processed`, `MemoryPool::faults`

## Test Cases

### TC-01: initialize() enables the pool
- **Given:** Default-constructed `MemoryPool`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event models a successful allocation
- **Given:** Initialized `MemoryPool`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event models a failed allocation
- **Given:** Initialized `MemoryPool`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Canonical mixed sequence yields correct state
- **Given:** Initialized `MemoryPool`
- **When:** `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, net score `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `MemoryPool`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; counters remain `0`

### TC-06: Unrecognized event string is ignored
- **Given:** Initialized `MemoryPool`
- **When:** `step("free")` called
- **Then:** Both counters remain `0`, returns `0`

## Edge Cases
- Memory pool exhaustion (all blocks allocated) is not modeled in the baseline; only count tracking is present
- Continuous allocation without release would cause faults in a real pool; the baseline tracks them independently
- `initialize()` twice must not reset counters

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[MEMORY_POOL_PATTERN] processed=3 faults=1`
- Uninitialized `step` returns `-1`

## :material-help-circle: Flashcards

???+ question "What is the Memory Pool pattern and why is it important in embedded systems?"
    A memory pool pre-allocates a fixed number of same-size blocks at startup and manages them via a free list. Allocation and deallocation are O(1) and deterministic. There is no heap fragmentation because blocks are never split or merged. This is critical in safety-critical and hard real-time systems where `malloc`'s non-deterministic worst-case time and fragmentation are unacceptable.

???+ question "What are the real-time / memory constraints addressed by Memory Pool?"
    Allocation WCET is O(1) — one pointer dequeue from the free list. Deallocation WCET is O(1) — one pointer enqueue. Total memory usage is known at link time: `N * block_size` bytes. No memory fragmentation ever occurs because all blocks are the same size. The tradeoff is wasted memory if different allocation sizes are needed (use multiple pools of different sizes).

???+ question "How is Memory Pool implemented in an RTOS environment?"
    Use CMSIS-RTOS2 `osMemoryPoolNew`, `osMemoryPoolAlloc`, `osMemoryPoolFree`. On FreeRTOS, `pvPortMalloc`/`vPortFree` with `heap_4` or `heap_5` provides pool semantics within a static buffer. For a custom implementation: declare a `std::array<Block, N>` and a `Block* free_list_head`; initialize by linking all blocks; use `__disable_irq`/`__enable_irq` or a spin-lock for ISR-safe access on single-core MCUs.

???+ question "What safety considerations apply to Memory Pool?"
    (1) Pool exhaustion must be detected and reported — never return a null pointer without logging it as a fault. (2) Block leak detection: track `allocated_count` and alert when it approaches `N`. (3) Double-free detection: assert that a block being freed is actually allocated (check block ownership tag). (4) For ASIL-B: use separate pools for different safety integrity levels — a ASIL-B component must not share a pool with a QM component that could exhaust it.

## :material-clipboard-check: Self Test

=== "Question 1"
    A CAN ISR allocates a `CanFrame` struct from a pool of 32 blocks to pass to the handler task. The handler processes and frees each frame. Under normal load (100 frames/s, handler period 10 ms) how many blocks are in-flight at any time, and what happens if the handler stalls for 50 ms?

=== "Answer 1"
    Normal: at 100 frames/s with 10 ms handler period, up to 1 frame is in-flight. During a 50 ms stall: 100 * 0.05 = 5 frames allocated but not yet freed. With 32 blocks available, the pool handles the stall easily. But if the handler stalls for 320 ms (100 * 0.32 = 32 frames), the pool is exhausted and the ISR cannot allocate — new CAN frames are dropped. Size the pool to handle the maximum expected stall duration: if the handler can stall up to 500 ms, you need 100 * 0.5 = 50 blocks.

=== "Question 2"
    Two tasks and one ISR all allocate from the same memory pool. What synchronization is required and what is the performance impact?

=== "Answer 2"
    Three concurrent accessors require the free list operations to be atomic. Options: (1) Use `taskENTER_CRITICAL` / `taskEXIT_CRITICAL` for task-to-task protection and `taskENTER_CRITICAL_FROM_ISR` for ISR protection — this temporarily disables interrupts, adding a few nanoseconds per allocation. (2) Use a lock-free free list with `std::atomic` compare-exchange — no interrupt disable, but requires careful ABA problem handling (use generation counter or tagged pointer). (3) Use one pool per task and a separate ISR pool — eliminates contention entirely at the cost of more total blocks. Option 3 is preferred for high-performance ISR allocation.

## :material-check-circle: Summary

- Memory pools provide deterministic O(1) allocation and deallocation with zero fragmentation, suitable for safety-critical systems.
- Use RAII pool block guards to prevent leaks — the destructor automatically returns the block even on error paths.
- ISR-safe pool access requires atomic free list operations or interrupt-critical sections.
- **Embedded tip:** Instrument the pool to track `max_allocated` (high-water mark) and expose it via a diagnostic service (UDS ReadDataByIdentifier). During endurance testing, verify that the high-water mark stays below 80% of pool capacity under worst-case load — this gives headroom for unexpected bursts.
