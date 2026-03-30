# Test Plan: example-automotive.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Time-Triggered Architecture to an automotive control unit, where the `TimeTriggeredKernel` schedules engine, transmission, and safety tasks in fixed time slots conforming to AUTOSAR or FlexRay timing. The four `Metric` phases model one automotive time slot: `capture` (sensor and CAN inputs sampled at slot start), `validate` (AUTOSAR timing constraints verified), `process` (ECU task execution, cost `2`), and `report` (outputs and actuator commands posted). The output is labeled `"Time Triggered Architecture | Automotive"`.

### What to Test & How
- Phase cost sum: assert `total == 5` from `{1,1,2,1}`.
- Automotive label: capture stdout and verify it contains `"Time Triggered Architecture | Automotive"`.
- Module name: verify output contains `"module=TimeTriggeredKernel"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four phase names are present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks the single-word `"Automotive"` label with exact casing. The edge-case note about FlexRay/AUTOSAR timing confirms `"process"` at cost `2` represents ECU task execution. TC-01 guards this. TC-03 ensures `TimeTriggeredKernel` is the module identifier. The three-word pattern name applies in TC-02 and must include all three words.

## Overview
Demonstrates the Time-Triggered Architecture applied to an automotive control unit, where the TTA kernel schedules engine, transmission, and safety tasks in fixed time slots conforming to AUTOSAR or similar standards. Accumulates phase costs and prints a labeled summary.

## Unit Under Test
- **File:** `example-automotive.cpp`
- **Pattern:** Time Triggered Architecture
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total phase cost is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Accumulated
- **Then:** `total == 5`

### TC-02: Automotive label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Time Triggered Architecture | Automotive"`

### TC-03: Module is TimeTriggeredKernel
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=TimeTriggeredKernel"`

### TC-04: Printed total is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: All phases present
- **Given:** `kMetrics`
- **When:** Checked
- **Then:** `"capture"`, `"validate"`, `"process"`, `"report"` present

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- Label `"Automotive"` is single-word; case must match exactly
- Automotive TTA systems follow FlexRay or AUTOSAR timing; this example models cost overhead only

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Time Triggered Architecture | Automotive | total=5 | module=TimeTriggeredKernel`
- Exit code `0`
