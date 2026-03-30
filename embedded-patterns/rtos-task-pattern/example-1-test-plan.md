# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the RTOS Task Pattern (variant 1) with a four-phase `constexpr kMetrics` array modeling one task iteration: `capture` (acquire input data), `validate` (input range/sanity check), `process` (task-specific computation, cost `2`), and `report` (output data posted). The output is tagged `"Rtos Task Pattern | 1"` with the `TaskContract` module identifier.

### What to Test & How
- Cost accumulation: assert `total == 5` from `{1,1,2,1}`.
- Variant label: capture stdout and verify it contains `"Rtos Task Pattern | 1"`.
- Module name: verify output contains `"module=TaskContract"`.
- Total field: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has exactly four entries.
- Exit code `0`.

### How the Test Cases Were Developed
TC-01 guards the arithmetic with `"process"` at cost `2`. The edge-case note about the pattern name using `"Rtos"` (Title-case, not `"RTOS"`) directly motivated TC-02 requiring exact casing. TC-03 confirms `TaskContract` as the module identifier — not `ActiveObject` or another concurrent-task class. TC-05 guards array integrity since the four phases are canonical for a task iteration model.

## Overview
Demonstrates the RTOS Task Pattern (variant 1) by accumulating processing phase costs and printing a labeled total with the `TaskContract` module identifier.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** RTOS Task Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total is five
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Variant "1" in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Rtos Task Pattern | 1"`

### TC-03: Module is TaskContract
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=TaskContract"`

### TC-04: Printed total is 5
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
- Pattern name uses `"Rtos"` (Title-case), not `"RTOS"`; must match exactly

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Rtos Task Pattern | 1 | total=5 | module=TaskContract`
- Exit code `0`
