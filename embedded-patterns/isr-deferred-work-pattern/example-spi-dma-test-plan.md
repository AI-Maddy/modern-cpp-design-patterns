# Test Plan: example-spi-dma.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the ISR Deferred Work Pattern to SPI DMA completion handling. The DMA-done ISR top half posts a work item to the deferred queue; the bottom half processes the transferred data. The four `Metric` phases model this: `capture` (DMA-complete ISR posts descriptor, cost `1`), `validate` (transfer integrity check), `process` (SPI payload decode, cost `2`), and `report` (data delivered). The output is labeled `"Isr Deferred Work Pattern | Spi Dma"`.

### What to Test & How
- Cost accumulation: assert `total == 5` from `{1,1,2,1}`.
- SPI DMA label: capture stdout and verify it contains `"Isr Deferred Work Pattern | Spi Dma"` — mixed case with space must be verbatim.
- Module name: verify output contains `"module=DeferredQueue"`.
- Total in output: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has exactly four entries.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Spi Dma"` in mixed case with a space — `"SPI DMA"` or `"Spi_Dma"` would both fail. TC-01 guards the cost model; the note about aligned memory buffers for DMA confirms `"process"` at cost `2` represents payload decode rather than the DMA transfer itself. TC-03 ensures `DeferredQueue` is preserved rather than a DMA-specific module name.

## Overview
Demonstrates the ISR Deferred Work Pattern for SPI DMA completion handling, where the DMA-done ISR posts work items to a deferred queue for processing at task level. Accumulates phase costs and prints a labeled summary.

## Unit Under Test
- **File:** `example-spi-dma.cpp`
- **Pattern:** ISR Deferred Work Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Phase costs accumulate to five
- **Given:** Metrics `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: SPI DMA label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Isr Deferred Work Pattern | Spi Dma"`

### TC-03: Module is DeferredQueue
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=DeferredQueue"`

### TC-04: Total is 5 in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: Four phases in kMetrics
- **Given:** Array
- **When:** Size checked
- **Then:** `4`

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- SPI DMA transfers require aligned memory buffers; this example models only cost accounting
- `"Spi Dma"` label uses mixed case and a space; must match verbatim

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Isr Deferred Work Pattern | Spi Dma | total=5 | module=DeferredQueue`
- Exit code `0`
