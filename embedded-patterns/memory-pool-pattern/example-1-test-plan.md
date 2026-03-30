# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Memory Pool Pattern (variant 1) with a four-phase `constexpr kMetrics` array: `capture` (pool block requested), `validate` (free-list integrity check), `process` (block initialization and placement, cost `2`), and `report` (pointer returned to caller). The accumulated cost models the per-allocation overhead of the memory pool. The output is tagged `"Memory Pool Pattern | 1"` with the `MemoryPool` module identifier.

### What to Test & How
- Arithmetic: assert `total == 5` from `{1,1,2,1}`.
- Variant label: capture stdout and verify it contains `"Memory Pool Pattern | 1"`.
- Module name: verify output contains `"module=MemoryPool"`.
- Total field: verify output contains `"total=5"`.
- Phase membership: confirm all four phase names are present in `kMetrics`.
- Exit code `0`.

### How the Test Cases Were Developed
TC-01 guards arithmetic; the edge-case note that `"process"` at cost `2` must not be accidentally set to `1` directly motivates the explicit `total == 5` assertion. TC-03 confirms `MemoryPool` is the module identifier — not `RingBuffer` or `DeferredQueue`. TC-02 distinguishes variant 1 from variant 2. TC-05 validates phase membership rather than just size to catch misspellings.

## Overview
Demonstrates the Memory Pool Pattern (variant 1) by accumulating processing phase costs and printing a labeled total with the `MemoryPool` module identifier.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Memory Pool Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total is five
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Variant "1" in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Memory Pool Pattern | 1"`

### TC-03: Module is MemoryPool
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=MemoryPool"`

### TC-04: Total printed is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: Four phases in kMetrics
- **Given:** Array
- **When:** Inspected
- **Then:** Four entries

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- `"process"` cost `2` must not be accidentally set to `1`

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Memory Pool Pattern | 1 | total=5 | module=MemoryPool`
- Exit code `0`
