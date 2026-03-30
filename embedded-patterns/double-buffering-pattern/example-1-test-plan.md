# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Double Buffering Pattern (variant 1) using a four-phase `constexpr kMetrics` array: `capture` (write to back buffer), `validate` (content check), `process` (transformation in back buffer, cost `2`), and `report` (front buffer read). The accumulated cost models the per-frame computational budget before a buffer swap. The output line is tagged `"Double Buffering Pattern | 1"` with the `DoubleBuffer` module identifier.

### What to Test & How
- Arithmetic: assert `total == 5` from costs `{1,1,2,1}`.
- Variant label: capture stdout and verify it contains `"Double Buffering Pattern | 1"`.
- Module name: verify output contains `"module=DoubleBuffer"`.
- Total field: verify output contains `"total=5"`.
- Phase membership: inspect `kMetrics` for all four phase names.
- Exit code `0`.

### How the Test Cases Were Developed
TC-01 guards the arithmetic; the `"process"` cost of `2` vs `1` is the primary off-by-one risk. TC-02 checks the variant label `"1"` to distinguish from variant 2. TC-03 confirms the module identifier is `DoubleBuffer` and not accidentally changed to another pattern. The edge-case note about `"process"` cost `2` vs `1` drove the explicit arithmetic assertion in TC-01 rather than relying only on the output total.

## Overview
Demonstrates the Double Buffering Pattern (variant 1) by summing processing phase costs and printing a labeled total with the `DoubleBuffer` module identifier.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Double Buffering Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Phase costs accumulate to five
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Variant "1" label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Double Buffering Pattern | 1"`

### TC-03: Module is DoubleBuffer
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=DoubleBuffer"`

### TC-04: Total matches expected
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: All phases present
- **Given:** `kMetrics`
- **When:** Phase names inspected
- **Then:** `"capture"`, `"validate"`, `"process"`, `"report"` present

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- `"process"` cost `2` vs `1` for others; total is `5` not `4`

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Double Buffering Pattern | 1 | total=5 | module=DoubleBuffer`
- Exit code `0`
