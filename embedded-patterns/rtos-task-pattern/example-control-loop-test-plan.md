# Test Plan: example-control-loop.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the RTOS Task Pattern to a periodic control loop task. The four `Metric` phases model one execution of the control loop: `capture` (read sensor/setpoint inputs), `validate` (input range check), `process` (control law computation — PID or state feedback, cost `2`), and `report` (actuator command output). The output is labeled `"Rtos Task Pattern | Control Loop"` with the `TaskContract` module identifier.

### What to Test & How
- Phase cost sum: assert `total == 5` from `{1,1,2,1}`.
- Control Loop label: capture stdout and verify it contains `"Rtos Task Pattern | Control Loop"` — two-word label with space must be verbatim.
- Module name: verify output contains `"module=TaskContract"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four phase names are present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Control Loop"` verbatim with its space. The edge-case note about a real control loop having a fixed period confirms `"process"` at cost `2` represents the control law, which is the dominant computation per iteration. TC-01 guards this cost. TC-03 ensures `TaskContract` is the module identifier rather than a control-specific class.

## Overview
Demonstrates the RTOS Task Pattern applied to a periodic control loop task, accumulating phase costs and printing a labeled summary for the control-loop use case.

## Unit Under Test
- **File:** `example-control-loop.cpp`
- **Pattern:** RTOS Task Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Phase cost sum is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Control Loop label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Rtos Task Pattern | Control Loop"`

### TC-03: Module is TaskContract
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=TaskContract"`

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
- `"Control Loop"` label has a space; must match verbatim
- A real control loop task would have a fixed period (e.g., 1 ms); this example models cost overhead only

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Rtos Task Pattern | Control Loop | total=5 | module=TaskContract`
- Exit code `0`
