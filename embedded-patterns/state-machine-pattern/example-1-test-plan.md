# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the State Machine Pattern (variant 1) with a four-phase `constexpr kMetrics` array modeling one state-transition cycle: `capture` (event received by engine), `validate` (guard condition check), `process` (transition action execution, cost `2`), and `report` (new state published). The output is tagged `"State Machine Pattern | 1"` with the `StateEngine` module identifier.

### What to Test & How
- Cost accumulation: assert `total == 5` from `{1,1,2,1}`.
- Variant label: capture stdout and verify it contains `"State Machine Pattern | 1"`.
- Module name: verify output contains `"module=StateEngine"`.
- Total field: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has exactly four entries.
- Exit code `0`.

### How the Test Cases Were Developed
TC-01 guards arithmetic; the edge-case note that `"process"` phase cost `2` must not be reduced directly motivates the assertion. TC-03 confirms `StateEngine` as the module — not `TaskContract` or another sequential execution class. TC-02 distinguishes variant 1 from variant 2. TC-05 guards array size since state machine implementations might tempt adding a `"guard"` phase.

## Overview
Demonstrates the State Machine Pattern (variant 1) by accumulating processing phase costs and printing a labeled total with the `StateEngine` module identifier.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** State Machine Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total is five
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Variant "1" in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"State Machine Pattern | 1"`

### TC-03: Module is StateEngine
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=StateEngine"`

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
- `"process"` phase cost `2` must not be reduced

## Expected Outputs / Assertions
- `total == 5`
- stdout: `State Machine Pattern | 1 | total=5 | module=StateEngine`
- Exit code `0`
