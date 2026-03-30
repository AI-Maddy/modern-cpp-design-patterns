# Test Plan: example-dma.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Zero-Copy Pattern to DMA transfers, where data moves directly between peripherals and memory without CPU intervention or buffer duplication. The four `Metric` phases model the DMA zero-copy pipeline: `capture` (DMA source address configured), `validate` (alignment and cache-coherency check), `process` (DMA channel setup and transfer initiation, cost `2`), and `report` (completion callback invoked). The output is labeled `"Zero Copy Pattern | Dma"`.

### What to Test & How
- Phase cost sum: assert `total == 5` from `{1,1,2,1}`.
- DMA label: capture stdout and verify it contains `"Zero Copy Pattern | Dma"` — Title-case `"Dma"` must match exactly.
- Module name: verify output contains `"module=ZeroCopyPipe"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four phase names are present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Dma"` in Title-case; `"DMA"` would fail, making casing the primary risk. The edge-case note about cache coherency management confirms `"validate"` (cost `1`) represents the coherency check and `"process"` (cost `2`) represents the DMA channel setup. TC-01 guards this arithmetic. TC-03 ensures `ZeroCopyPipe` is the module identifier.

## Overview
Demonstrates the Zero-Copy Pattern applied to DMA transfers, where data is moved directly between peripherals and memory without CPU copying. Accumulates phase costs and prints a labeled summary.

## Unit Under Test
- **File:** `example-dma.cpp`
- **Pattern:** Zero Copy Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Phase cost sum is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: DMA label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Zero Copy Pattern | Dma"`

### TC-03: Module is ZeroCopyPipe
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=ZeroCopyPipe"`

### TC-04: Printed total is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: All four phases present
- **Given:** `kMetrics`
- **When:** Checked
- **Then:** `"capture"`, `"validate"`, `"process"`, `"report"` present

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- Label `"Dma"` is abbreviated with Title-case; must match exactly
- DMA transfers require cache coherency management; this example models cost overhead only

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Zero Copy Pattern | Dma | total=5 | module=ZeroCopyPipe`
- Exit code `0`
