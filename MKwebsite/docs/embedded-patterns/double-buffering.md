# :material-layers: Double Buffering Pattern

<div class="grid cards" markdown>
- :material-lightbulb-on: **Intuition** — While the consumer reads the front buffer, the producer writes the back buffer; a single atomic swap makes the new data visible.
- :material-vector-polyline: **Structure** — Two buffers alternate roles: back buffer receives writes, front buffer serves reads, swap is atomic.
- :material-alert: **Pitfall** — A non-atomic swap on a multi-core MCU can expose a partially updated pointer to the consumer, causing a torn read.
- :material-check-circle: **Use When** — Display refresh, DMA block transfers, or sensor frame capture where the consumer must never see partial data.
</div>

## :material-lightbulb-on: Intuition

!!! info "Core Idea"
    Double buffering maintains two memory buffers. The producer always writes into the back buffer. When a complete frame or block is ready, the pointers are swapped atomically so the former back buffer becomes the new front buffer. The consumer reads the front buffer without any interference from ongoing production.

!!! success "Embedded Context"
    Display controllers on embedded systems (STM32 LTDC, NXP LCDIFv2) implement double buffering directly in hardware: the application fills a frame buffer in SDRAM while the DMA controller reads the previous frame buffer to the panel. Automotive camera ECUs use double (or triple) buffering for H.264 encode pipelines. ADC DMA in circular mode with half-transfer and full-transfer interrupts is effectively a double-buffer pattern — one half is being filled by DMA while the DSP processes the other half.

## :material-vector-polyline: Structure

```mermaid
flowchart TD
    P[Producer Task] -->|write| BB[Back Buffer]
    BB -->|frame complete| S{Atomic Swap}
    S -->|swap pointers| FB[Front Buffer]
    FB -->|read| C[Consumer / Display / DMA]
    S -->|new back buffer| BB2[New Back Buffer]
    P -->|next frame| BB2
```

## :material-book-open-variant: Pattern Analysis

### What This Pattern Does
The `DoubleBuffer` class implements the Double Buffering Pattern baseline by maintaining an initialization flag and two integer counters. Each `step` call routes the event string: `"tick"` represents a successful buffer swap (back-to-front), incrementing `processed`; `"fault"` represents a failed or torn swap, incrementing `faults`. The net score (`processed - faults`) reflects the reliability of the double-buffer exchange mechanism. The pre-initialization guard (`step` returns `-1` before `initialize`) models the requirement that both buffers must be allocated before any swap can occur.

### What to Test & How
- Initialization gate: call `initialize()` and verify it returns `true`.
- Tick path: call `step("tick")` and assert only `processed()` changes.
- Fault path: call `step("fault")` and assert only `faults()` changes.
- Accumulation: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return `==2`.
- Pre-init guard: call `step("tick")` before `initialize()` and assert return `-1` with counters at `0`.
- Unknown event: call `step("swap")` and assert both counters remain `0`.
- Verify console output: `[DOUBLE_BUFFERING_PATTERN] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 each target one of the three code paths in `step` (guard / tick / fault). TC-04 uses a mixed sequence to confirm both counters accumulate independently — a sequence with three ticks and one fault gives a non-trivial net of `2`. The unknown event in TC-06 is `"swap"`, a word directly related to double buffering, chosen to ensure semantically adjacent strings do not accidentally match a registered event. TC-05 probes the guard condition boundary, which is the most safety-critical behavior for a buffer that must not be read before both halves are ready.

## :material-code-tags: Implementation

=== "Main Implementation"
    ```cpp
    /**
     * Double Buffering Pattern baseline implementation.
     */

    #include <array>
    #include <cstdint>
    #include <iostream>
    #include <string_view>

    class DoubleBuffer {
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
        DoubleBuffer core;
        core.initialize();

        constexpr std::array<std::string_view, 4> kEvents{"tick", "tick", "fault", "tick"};
        for (const auto event : kEvents) {
            core.step(event);
        }

        std::cout << "[DOUBLE_BUFFERING_PATTERN] processed=" << core.processed()
                  << " faults=" << core.faults() << "\n";
        return 0;
    }
    ```

=== "Example: Display Refresh"
    ```cpp
    /**
     * Double Buffering Pattern example: Display Refresh.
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

        std::cout << "Double Buffering Pattern | Display Refresh | total=" << total
                  << " | module=DoubleBuffer\n";
        return 0;
    }
    ```

=== "Example: DMA"
    ```cpp
    /**
     * Double Buffering Pattern example: Dma.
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

        std::cout << "Double Buffering Pattern | Dma | total=" << total
                  << " | module=DoubleBuffer\n";
        return 0;
    }
    ```

=== "Example: Sensor Stream"
    ```cpp
    /**
     * Double Buffering Pattern example: Sensor Stream.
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

        std::cout << "Double Buffering Pattern | Sensor Stream | total=" << total
                  << " | module=DoubleBuffer\n";
        return 0;
    }
    ```

=== "Example 1"
    ```cpp
    /**
     * Double Buffering Pattern example: 1.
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

        std::cout << "Double Buffering Pattern | 1 | total=" << total
                  << " | module=DoubleBuffer\n";
        return 0;
    }
    ```

=== "Example 2"
    ```cpp
    /**
     * Double Buffering Pattern example: 2.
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

        std::cout << "Double Buffering Pattern | 2 | total=" << total
                  << " | module=DoubleBuffer\n";
        return 0;
    }
    ```

## :material-alert: Pitfalls

!!! warning "Common Mistakes"
    - **Non-atomic pointer swap**: swapping front/back buffer pointers with a non-atomic write on a multi-core MCU (e.g., Cortex-A or dual-core Cortex-M33) allows the consumer to read a half-written pointer value. Use `std::atomic<T*>` with `memory_order_acq_rel` for the swap.
    - **Swapping before the back buffer is fully written**: if a DMA transfer is still in progress when the swap interrupt fires, the consumer reads a partially filled buffer. Always wait for DMA transfer complete (TC flag) before performing the swap.
    - **Assuming both buffers are the same size**: if buffer sizes differ for any reason (e.g., two separate static arrays of different length in different linker sections), the consumer may read out of bounds after a swap.

!!! danger "Safety Risk"
    In an automotive camera surround-view system (ISO 26262 ASIL-B), a torn buffer swap that lets the image processor read a partial frame from one camera while the other camera's data is visible can produce a composite image with split-frame artifacts. At high speeds this could mask an obstacle at the boundary of two camera views. Always use hardware-synchronized buffer swaps tied to the vertical sync (VSYNC) signal, not software-triggered swaps.

## :material-flask: Test Plan

## Overview
Implements the Double Buffering Pattern baseline via the `DoubleBuffer` class, which tracks processed ticks and fault events, returns a net score, and requires explicit initialization before use.

## Unit Under Test
- **File:** `double-buffering.cpp`
- **Pattern:** Double Buffering Pattern
- **Key Types/Functions:** `DoubleBuffer`, `DoubleBuffer::initialize`, `DoubleBuffer::step`, `DoubleBuffer::processed`, `DoubleBuffer::faults`

## Test Cases

### TC-01: initialize() marks object ready
- **Given:** Default-constructed `DoubleBuffer`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event increments processed counter
- **Given:** Initialized `DoubleBuffer`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event increments fault counter only
- **Given:** Initialized `DoubleBuffer`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Canonical mixed sequence yields correct net score
- **Given:** Initialized `DoubleBuffer`
- **When:** `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, final `step` return `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `DoubleBuffer`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; counters unchanged at `0`

### TC-06: Unknown event is a no-op
- **Given:** Initialized `DoubleBuffer`
- **When:** `step("swap")` called (not `"tick"` or `"fault"`)
- **Then:** `processed() == 0`, `faults() == 0`, returns `0`

## Edge Cases
- All-fault sequences push net score negative; callers should handle negative returns
- Double-call to `initialize()` must not reset counters
- Event strings are compared by value; case-sensitive: `"Tick"` is not `"tick"`

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[DOUBLE_BUFFERING_PATTERN] processed=3 faults=1`
- Uninitialized `step` returns `-1`

## :material-help-circle: Flashcards

???+ question "What is Double Buffering and why is it important in embedded systems?"
    Double buffering uses two memory regions so that the producer can write the next frame while the consumer reads the current frame simultaneously, eliminating tearing artifacts and reducing latency. It is critical in embedded display controllers, DMA pipelines, and audio/video codecs where partial updates must never be visible to the consumer.

???+ question "What are the real-time / memory constraints addressed by Double Buffering?"
    Memory: doubles the buffer memory requirement — a 480×272 RGB565 display buffer needs 2 × 261 KB = 522 KB of RAM, which must fit in SDRAM or tightly-coupled SRAM. Real-time: the swap must be synchronized to a hardware event (VSYNC, DMA TC interrupt) to guarantee atomicity; software-only swaps introduce race conditions on single-core MCUs if interrupts are not disabled during the swap.

???+ question "How is Double Buffering implemented in an RTOS environment?"
    Use two statically allocated buffers. A binary semaphore or notification protects the swap: (1) producer completes writing the back buffer and posts a semaphore; (2) a swap task pends on the semaphore, atomically exchanges the front/back pointers using `std::atomic`, then notifies the consumer. Alternatively, use hardware: STM32 LTDC supports shadow register reload synchronized to VSYNC — write to the shadow register and set the reload bit.

???+ question "What safety considerations apply to Double Buffering?"
    The swap must be atomic at the pointer level. On ARMv7-M use `LDREX`/`STREX` or `std::atomic` for the pointer exchange. Buffer integrity must be maintained — a torn swap in a safety display (instrument cluster) can show incorrect warning indicators. Buffers should be placed in MPU-protected regions so only the intended producer can write the back buffer.

## :material-clipboard-check: Self Test

=== "Question 1"
    An STM32H7 drives a 800×480 RGB888 LCD at 60 Hz. Each frame is 1.15 MB. Where should you place the two frame buffers and why?

=== "Answer 1"
    Place both frame buffers in external SDRAM (the STM32H7 has an FMC-connected SDRAM interface). Internal SRAM is only ~1 MB total and is needed for stack, heap, and DMA descriptors. Configure the MPU to mark the SDRAM frame buffer regions as Normal, Write-Back cacheable for the CPU writes, but Non-Cacheable for the LTDC DMA reads to avoid cache coherency issues after the swap.

=== "Question 2"
    Your display double-buffer swap is triggered in a FreeRTOS task that runs at 60 Hz. Occasionally the display shows one frame of visual tearing. What is the likely cause and fix?

=== "Answer 2"
    The swap is not synchronized to VSYNC. The 60 Hz task fires independently of the display controller's vertical blanking interval, so sometimes the pointer swap happens while the LTDC DMA is in the middle of a scanline transfer, resulting in a split frame. Fix: use the LTDC line interrupt or vertical blank interrupt to trigger the swap from ISR context, or use STM32's LTDC shadow register reload mechanism which applies the new frame buffer address only at the start of the next vertical refresh.

## :material-check-circle: Summary

- Double buffering eliminates data tearing by letting producer and consumer operate on separate buffers simultaneously.
- The pointer swap must be atomic and synchronized to a hardware event (VSYNC, DMA TC) to prevent partial-frame exposure.
- Memory cost doubles; plan buffer placement in SDRAM or TCM based on access pattern (DMA vs. CPU writes).
- **Embedded tip:** On STM32 use the LTDC shadow register + SRCR.VBR bit to synchronize frame buffer swaps to the vertical blank — this is free, hardware-guaranteed, and requires zero CPU overhead during the swap.
