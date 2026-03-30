# Test Plan: example-sensor-task.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the RTOS Task Pattern to a sensor acquisition task. The task blocks on a data-ready signal, then runs the four-phase pipeline: `capture` (sensor data read from peripheral), `validate` (range and plausibility check), `process` (filtering or unit conversion, cost `2`), and `report` (processed value posted to shared memory or queue). The output is labeled `"Rtos Task Pattern | Sensor Task"` with the `TaskContract` module identifier.

### What to Test & How
- Cost accumulation: assert `total == 5` from `{1,1,2,1}`.
- Sensor Task label: capture stdout and verify it contains `"Rtos Task Pattern | Sensor Task"` — two-word label with space must appear verbatim.
- Module name: verify output contains `"module=TaskContract"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four phase names are present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Sensor Task"` verbatim with its space. The edge-case note that sensor tasks block on data-ready signals confirms `"capture"` at cost `1` represents reading from a hardware interface, while `"process"` at cost `2` represents filtering. TC-01 guards this cost model. TC-03 ensures `TaskContract` is the module identifier and not a sensor-specific class.

## Overview
Demonstrates the RTOS Task Pattern applied to a sensor acquisition task, accumulating processing phase costs and printing a labeled summary for the sensor-task use case.

## Unit Under Test
- **File:** `example-sensor-task.cpp`
- **Pattern:** RTOS Task Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total phase cost is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Accumulated
- **Then:** `total == 5`

### TC-02: Sensor Task label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Rtos Task Pattern | Sensor Task"`

### TC-03: Module is TaskContract
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=TaskContract"`

### TC-04: Printed total is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: All phases present
- **Given:** `kMetrics`
- **When:** Phase names checked
- **Then:** `"capture"`, `"validate"`, `"process"`, `"report"` present

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- `"Sensor Task"` label has a space; must appear verbatim
- Sensor tasks typically block on data-ready signals; this example models cost overhead only

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Rtos Task Pattern | Sensor Task | total=5 | module=TaskContract`
- Exit code `0`
