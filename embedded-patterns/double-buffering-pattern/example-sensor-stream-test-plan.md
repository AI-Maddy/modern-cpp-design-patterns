# Test Plan: example-sensor-stream.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Double Buffering Pattern to continuous sensor data streaming. In this use case, sensor samples continuously fill one buffer while the consumer processes the other, enabling lock-free, tear-free access to sensor data. The four `Metric` phases represent: `capture` (sensor data written to back buffer), `validate` (sample validity check), `process` (filtering/fusion in back buffer, cost `2`), and `report` (front buffer data delivered). The output is tagged `"Double Buffering Pattern | Sensor Stream"`.

### What to Test & How
- Phase cost total: assert `total == 5` from `{1,1,2,1}`.
- Sensor Stream label: capture stdout and verify it contains `"Double Buffering Pattern | Sensor Stream"` — both words and the space must appear verbatim.
- Module name: verify output contains `"module=DoubleBuffer"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four phase names are present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks the `"Sensor Stream"` two-word label verbatim — the space is the source of potential parser errors. TC-01 guards arithmetic correctness with the `"process"` cost at `2` representing the filtering operation. The edge-case note about lock-free buffer swap informs why the double-buffer pattern is appropriate here; while not testable in the cost-model example, it confirms the `"process"` phase cost is justified as the dominant computation.

## Overview
Demonstrates the Double Buffering Pattern for continuous sensor data streaming, accumulating processing phase costs and printing a labeled summary for the sensor-stream use case.

## Unit Under Test
- **File:** `example-sensor-stream.cpp`
- **Pattern:** Double Buffering Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Accumulated cost equals five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Sensor Stream label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Double Buffering Pattern | Sensor Stream"`

### TC-03: Module label is DoubleBuffer
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=DoubleBuffer"`

### TC-04: Total is printed as 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: All phases present
- **Given:** `kMetrics`
- **When:** Phase names checked
- **Then:** `"capture"`, `"validate"`, `"process"`, `"report"` all present

### TC-06: Clean exit
- **Given:** Compiled binary
- **When:** Executed
- **Then:** Exit code `0`

## Edge Cases
- `"Sensor Stream"` label contains a space; must appear verbatim
- Continuous sensor streams require lock-free buffer swap in real usage; this example models costs only

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Double Buffering Pattern | Sensor Stream | total=5 | module=DoubleBuffer`
- Exit code `0`
