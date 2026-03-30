# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Zero-Copy Pattern (variant 1) with a four-phase `constexpr kMetrics` array: `capture` (buffer pointer acquired), `validate` (alignment and bounds check), `process` (in-place data transformation without copying, cost `2`), and `report` (buffer pointer passed to consumer). The accumulated cost models the per-transfer overhead of the zero-copy pipeline. The output is tagged `"Zero Copy Pattern | 1"` with the `ZeroCopyPipe` module identifier.

### What to Test & How
- Cost accumulation: assert `total == 5` from `{1,1,2,1}`.
- Variant label: capture stdout and verify it contains `"Zero Copy Pattern | 1"`.
- Module name: verify output contains `"module=ZeroCopyPipe"`.
- Total field: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has exactly four entries.
- Exit code `0`.

### How the Test Cases Were Developed
TC-01 guards arithmetic; the edge-case note that `"process"` cost `2` must remain accurate directly motivates the assertion. TC-03 confirms `ZeroCopyPipe` as the module identifier — not `RingBuffer` or another buffer class. TC-02 distinguishes variant 1 from variant 2. TC-05 guards array size.

## Overview
Demonstrates the Zero-Copy Pattern (variant 1) by accumulating processing phase costs and printing a labeled total with the `ZeroCopyPipe` module identifier.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Zero Copy Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total is five
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Variant "1" in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Zero Copy Pattern | 1"`

### TC-03: Module is ZeroCopyPipe
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=ZeroCopyPipe"`

### TC-04: Total printed is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: Four phases in kMetrics
- **Given:** Array
- **When:** Inspected
- **Then:** `4` entries

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- `"process"` cost `2` must remain accurate

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Zero Copy Pattern | 1 | total=5 | module=ZeroCopyPipe`
- Exit code `0`
