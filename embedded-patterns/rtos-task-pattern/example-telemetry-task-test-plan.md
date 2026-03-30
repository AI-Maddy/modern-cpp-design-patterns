# Test Plan: example-telemetry-task.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the RTOS Task Pattern to a telemetry reporting task. The task periodically collects system metrics and transmits them. The four `Metric` phases model one task iteration: `capture` (collect metrics from shared state), `validate` (data integrity check), `process` (serialization and transmission, cost `2`), and `report` (transmission acknowledged). The output is labeled `"Rtos Task Pattern | Telemetry Task"` with the `TaskContract` module identifier.

### What to Test & How
- Phase cost sum: assert `total == 5` from `{1,1,2,1}`.
- Telemetry Task label: capture stdout and verify it contains `"Rtos Task Pattern | Telemetry Task"` — two-word label with space must be verbatim.
- Module name: verify output contains `"module=TaskContract"`.
- Total in output: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has exactly four entries.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Telemetry Task"` verbatim with its space. The edge-case note about lower priority than control tasks confirms this task's `"process"` cost of `2` represents serialization overhead, not a hard-deadline computation. TC-01 guards this. TC-03 ensures `TaskContract` remains the module identifier. TC-05 guards array size since telemetry tasks might tempt developers to add a `"transmit"` phase.

## Overview
Demonstrates the RTOS Task Pattern applied to a telemetry reporting task, accumulating processing phase costs and printing a labeled summary for the telemetry-task use case.

## Unit Under Test
- **File:** `example-telemetry-task.cpp`
- **Pattern:** RTOS Task Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Accumulated cost is five
- **Given:** Metrics `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Telemetry Task label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Rtos Task Pattern | Telemetry Task"`

### TC-03: Module is TaskContract
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=TaskContract"`

### TC-04: Total of 5 in output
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
- `"Telemetry Task"` label has a space; verbatim match required
- Telemetry tasks may be lower priority than control tasks; this example does not model task scheduling priority

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Rtos Task Pattern | Telemetry Task | total=5 | module=TaskContract`
- Exit code `0`
