# :material-arrow-right-bold: Zero-Copy Pattern

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — Instead of copying data between layers, pass a pointer or reference — the data stays in place while only ownership metadata moves.
- :material-vector-polyline: **Structure** — Data stays in a fixed buffer; only the pointer/reference passes between layers; ownership is transferred atomically via the pointer handoff.
- :material-alert: **Pitfall** — Two layers accessing the same buffer concurrently without synchronization produces data corruption — ownership must be exclusive and the transfer must be atomic.
- :material-check-circle: **Use When** — Large data volumes (video frames, network packets, audio blocks, DMA transfers) must move between components with minimal CPU overhead.
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    Zero-copy eliminates data copying between system layers by passing ownership of the buffer rather than the buffer's contents. A DMA controller fills a buffer; instead of the ISR copying that buffer to an application buffer, the ISR posts a pointer to the buffer. The application processes data directly from the DMA buffer. When done, the application returns the pointer so the DMA can refill it. No data moves — only the pointer changes hands.

!!! success "Embedded Context"
    Zero-copy is essential in high-bandwidth embedded systems: a 4K camera sensor DMA fills a 12 MB frame buffer; the image signal processor (ISP) receives the pointer and processes in-place; the display engine receives the processed pointer and scans out directly — no copies. In an Ethernet MAC, received packets are placed into descriptor ring buffers by DMA; the TCP/IP stack processes the packet header and payload at its original location, releases the descriptor, and the NIC reuses the buffer. STM32 USB device library uses zero-copy for bulk transfers — the application provides a buffer pointer that USB DMA accesses directly.

## :material-vector-polyline: Structure

```mermaid
flowchart TD
    A[DMA / Hardware fills Buffer at address 0x2000_0000] --> B[DMA complete ISR]
    B --> C[Post buffer pointer to processing queue]
    C --> D[Processing Task: receives pointer]
    D --> E[Processes data IN-PLACE at 0x2000_0000]
    E --> F[Post pointer to output queue]
    F --> G[Consumer: reads data at 0x2000_0000]
    G --> H[Release buffer pointer back to free pool]
    H --> A
    style A fill:#e8f5e9
    style E fill:#e8f5e9
    style G fill:#e8f5e9
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The `ZeroCopyPipe` class implements the Zero-Copy Pattern baseline, modeling a data transfer pipeline where data is passed by pointer or reference without copying. `step("tick")` models a successful zero-copy transfer (incrementing `processed`), and `step("fault")` models a failed or dropped transfer — e.g., ownership conflict or alignment error (incrementing `faults`). The net score reflects transfer reliability. The pre-initialization guard returning `-1` models the requirement that the pipe's shared memory region or DMA channel must be configured before any transfer.

### What to Test & How
- Pipe arming: call `initialize()` and verify it returns `true`.
- Successful transfer: `step("tick")` increments only `processed()`.
- Failed transfer: `step("fault")` increments only `faults()`.
- Accumulation: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return `==2`.
- Pre-init guard: `step("tick")` before `initialize()` returns `-1` with counters at `0`.
- Unknown event: `step("copy")` leaves both counters at `0` and returns `0`.
- Console output: verify `[ZERO_COPY_PATTERN] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 cover each branch in `step`. TC-04 uses a mixed four-event sequence with net score `2` confirming independent accumulation. The unknown event `"copy"` in TC-06 was chosen deliberately — it is the antithesis of zero-copy, and confirming it is silently dropped ensures the baseline does not conflate copy-based and zero-copy transfers. TC-05 tests the pre-init guard boundary, critical for preventing transfers before the shared memory region is mapped.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Zero Copy Pattern baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class ZeroCopyPipe {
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
        ZeroCopyPipe core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[ZERO_COPY_PATTERN] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: DMA"
    ```cpp
    /**
     * Zero Copy Pattern example: Dma.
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

        std::cout << "Zero Copy Pattern | Dma | total=" << total
                  << " | module=ZeroCopyPipe\n";
        return 0;
    }
    ```

=== "Example: Logging"
    ```cpp
    /**
     * Zero Copy Pattern example: Logging.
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

        std::cout << "Zero Copy Pattern | Logging | total=" << total
                  << " | module=ZeroCopyPipe\n";
        return 0;
    }
    ```

=== "Example: Network Stack"
    ```cpp
    /**
     * Zero Copy Pattern example: Network Stack.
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

        std::cout << "Zero Copy Pattern | Network Stack | total=" << total
                  << " | module=ZeroCopyPipe\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Zero Copy Pattern example: 1.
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

        std::cout << "Zero Copy Pattern | 1 | total=" << total
                  << " | module=ZeroCopyPipe\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Zero Copy Pattern example: 2.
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

        std::cout << "Zero Copy Pattern | 2 | total=" << total
                  << " | module=ZeroCopyPipe\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Concurrent access without ownership transfer**: if two layers both hold a pointer to the same buffer and neither has exclusive ownership, one layer can write while the other is reading, producing data corruption. Ownership must be strictly transferred — after posting the pointer, the sender must not access the buffer again.
    - **Cache coherency on multi-core or DMA systems**: on a Cortex-A or multi-core Cortex-M33 MCU with data cache, after DMA fills a buffer the CPU cache may still hold stale data from a previous fill. Always perform a cache invalidate (`SCB_InvalidateDCache_by_Addr`) before the CPU reads a DMA-filled buffer.
    - **Alignment mismatch**: DMA controllers typically require buffer addresses to be aligned to cache line boundaries (32 or 64 bytes). Passing a misaligned pointer to DMA causes a bus error. Use `alignas(32)` on the buffer declaration and verify the alignment at runtime in debug builds.

!!! danger "Safety Risk"
    In an automotive Ethernet camera system (ISO 26262 ASIL-B), a zero-copy pipeline passes raw Bayer image data from the CSI-2 receiver DMA directly to the ISP algorithm. If the DMA descriptor is released and the NIC starts overwriting the buffer while the ISP is still reading it — because a race condition bypassed the ownership check — the ISP processes corrupted image data. The surround-view obstacle detection algorithm then misidentifies a vehicle in the lane as clear space. Always use reference counting or a formal ownership protocol (e.g., `std::shared_ptr` with custom deleter returning to pool) for zero-copy buffers.

## :material-flask: Test Plan

## Overview
Implements the Zero-Copy Pattern baseline via the `ZeroCopyPipe` class, which tracks data transfers passed by reference or pointer (processed) and failed transfers (faults), returning a net score, with a guard against pre-initialization use.

## Unit Under Test
- **File:** `zero-copy.cpp`
- **Pattern:** Zero Copy Pattern
- **Key Types/Functions:** `ZeroCopyPipe`, `ZeroCopyPipe::initialize`, `ZeroCopyPipe::step`, `ZeroCopyPipe::processed`, `ZeroCopyPipe::faults`

## Test Cases

### TC-01: initialize() arms the pipe
- **Given:** Default-constructed `ZeroCopyPipe`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event represents a successful zero-copy transfer
- **Given:** Initialized `ZeroCopyPipe`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event represents a failed or dropped transfer
- **Given:** Initialized `ZeroCopyPipe`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Canonical mixed sequence produces correct pipe state
- **Given:** Initialized `ZeroCopyPipe`
- **When:** `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, net `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `ZeroCopyPipe`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; counters remain `0`

### TC-06: Unknown event is silently ignored
- **Given:** Initialized `ZeroCopyPipe`
- **When:** `step("copy")` called
- **Then:** Both counters remain `0`, returns `0`

## Edge Cases
- Real zero-copy pipes avoid buffer duplication; the baseline only counts transfer events, not actual data movement
- Buffer ownership tracking (who owns the buffer after transfer) is not modeled in the baseline
- `initialize()` twice must be idempotent; counters must not reset

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[ZERO_COPY_PATTERN] processed=3 faults=1`
- Uninitialized `step` returns `-1`

## :material-help-circle: Flashcards

???+ question "What is the Zero-Copy pattern and why is it important in embedded systems?"
    Zero-copy transfers data between system components by passing buffer ownership (a pointer or descriptor) rather than copying the data content. It is critical in high-bandwidth embedded systems (camera, audio, network, DMA pipelines) where copying would consume prohibitive CPU cycles or memory bandwidth — e.g., copying a 4K frame at 30 fps (360 MB/s) would require the CPU full-time just for memcpy operations.

???+ question "What are the real-time / memory constraints addressed by Zero-Copy?"
    CPU: eliminates `memcpy` from the data path — O(1) pointer handoff vs. O(n) byte copy. Memory bandwidth: DMA-filled buffers are not re-read by the CPU just to copy them elsewhere, freeing memory bus bandwidth for computation. Memory: requires a pool of pre-allocated buffers that are never owned by more than one layer simultaneously. Real-time: pointer handoff latency is deterministic (queue send/receive); copy latency grows with buffer size.

???+ question "How is Zero-Copy implemented in an RTOS environment?"
    Allocate a static buffer pool at startup. When DMA fills a buffer, the DMA completion ISR posts the buffer pointer (from pool) to a processing queue using `xQueueSendFromISR`. The processing task dequeues the pointer, reads data in place, then either passes the pointer downstream or returns it to the pool with `pool.release(ptr)`. Use MPU regions to ensure only the current owner can write the buffer — other tasks get read-only access.

???+ question "What safety considerations apply to Zero-Copy?"
    (1) Exclusive ownership: once a buffer pointer is passed, the sender must not touch the buffer. Enforce this with static analysis and runtime assertions (`assert(owner == current_task)`). (2) Cache coherency: on cached MCUs, invalidate or clean cache before DMA reads or after DMA writes. (3) Buffer lifetime: the buffer must remain valid for the entire processing pipeline lifetime — use reference counting if lifetime is shared. (4) Pool exhaustion: if the pipeline stalls and the pool empties, new DMA transfers have no buffer to write into — monitor pool occupancy and implement back-pressure.

## :material-clipboard-check: Self Test

=== "Question 1"
    A Cortex-M7 (with D-Cache enabled) uses DMA to fill a 1024-byte Ethernet receive buffer. The DMA interrupt signals completion and the TCP/IP stack reads the buffer. What cache operation must you perform and when?

=== "Answer 1"
    After DMA writes to the buffer and before the CPU reads it, call `SCB_InvalidateDCache_by_Addr((uint32_t*)rx_buffer, 1024)` to invalidate the D-Cache lines covering the buffer. Without invalidation, the CPU reads cached stale data from before the DMA fill, not the actual received packet. Perform the invalidation in the DMA completion ISR before posting the buffer pointer to the TCP/IP task. Note: the buffer address must be cache-line aligned (32 bytes on Cortex-M7) — use `alignas(32)`.

=== "Question 2"
    Your zero-copy video pipeline has 8 frame buffers in the pool. At 30 fps the camera fills one buffer per 33 ms. The ISP takes 25 ms to process a frame. The display takes 5 ms. Is the pool sufficient?

=== "Answer 2"
    At any instant: 1 buffer filling (DMA), 1 buffer in ISP (25 ms / 33 ms ≈ 0.76 frames in flight — so 1), 1 buffer waiting for display, 1 buffer being scanned by display = maximum 4 in-flight simultaneously. With 8 buffers the pool has 4 free — comfortable margin. However, if the display task is preempted for 66 ms (two frame periods), 2 more buffers may queue up = 6 in-flight. Still within 8. The pool is sufficient with 2 buffer margin under worst-case preemption. Monitor pool high-water mark during testing to validate.

## :material-check-circle: Summary

- Zero-copy eliminates data copying by passing buffer ownership as a pointer, critical for high-bandwidth DMA pipelines.
- Ownership must be strictly exclusive and transferred atomically — both sender and receiver must never access the same buffer simultaneously.
- Cache coherency (invalidate/clean) is mandatory on cached MCUs when DMA and CPU share a buffer.
- **Embedded tip:** Declare zero-copy buffers with `__attribute__((section(".dma_buffer")))` and place them in a non-cached MPU region on Cortex-M7. This eliminates the need for explicit cache maintenance operations on every transfer, reducing code complexity and ISR latency while ensuring the CPU always sees DMA-fresh data.
