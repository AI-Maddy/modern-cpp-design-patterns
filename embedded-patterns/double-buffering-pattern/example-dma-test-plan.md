# Test Plan: example-dma.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Double Buffering Pattern to DMA (Direct Memory Access) ping-pong transfers. In embedded DMA double buffering, one buffer is being filled by the DMA controller while the CPU processes the other, then they are swapped at the DMA completion interrupt. The four `Metric` phases model this cycle: `capture` (DMA fills buffer), `validate` (buffer integrity check), `process` (CPU processes filled buffer, cost `2`), and `report` (results sent downstream). The output is labeled `"Double Buffering Pattern | Dma"`.

### What to Test & How
- Accumulated cost: assert `total == 5` from `{1,1,2,1}`.
- DMA label: capture stdout and verify it contains `"Double Buffering Pattern | Dma"` — Title-case `"Dma"` must match exactly.
- Module name: verify output contains `"module=DoubleBuffer"`.
- Total in output: verify output contains `"total=5"`.
- Phase names: confirm all four phases are present in `kMetrics`.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks the abbreviated Title-case label `"Dma"` (not `"DMA"`), which is the most likely source of a mismatch if a developer uses all-caps. TC-01 guards arithmetic correctness; the DMA use-case note about ping-pong transfers explains why `"process"` at cost `2` represents CPU-side processing of a filled DMA buffer. TC-03 ensures the module identifier has not been inadvertently changed from `DoubleBuffer`.

## Overview
Demonstrates the Double Buffering Pattern applied to DMA (Direct Memory Access) transfers, accumulating processing phase costs and printing a labeled summary for the DMA use case.

## Unit Under Test
- **File:** `example-dma.cpp`
- **Pattern:** Double Buffering Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Phase cost sum is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Accumulated
- **Then:** `total == 5`

### TC-02: DMA variant label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Double Buffering Pattern | Dma"`

### TC-03: Module identifier is DoubleBuffer
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=DoubleBuffer"`

### TC-04: Printed total is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: Phase names are correct
- **Given:** `kMetrics`
- **When:** Phase fields checked
- **Then:** `"capture"`, `"validate"`, `"process"`, `"report"`

### TC-06: Exits with code zero
- **Given:** Compiled binary
- **When:** Executed
- **Then:** Exit code `0`

## Edge Cases
- DMA double-buffering is used for ping-pong transfers; this example captures only cost modeling
- Label `"Dma"` is abbreviated with Title-case; must match exactly

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Double Buffering Pattern | Dma | total=5 | module=DoubleBuffer`
- Exit code `0`
