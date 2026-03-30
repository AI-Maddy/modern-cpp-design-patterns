# Test Plan: example-automotive.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the State Machine Pattern to an automotive ECU, where the `StateEngine` manages transitions between vehicle operating states such as park, drive, neutral, or fault-recovery modes. The four `Metric` phases model one ECU state transition: `capture` (CAN signal or sensor event received), `validate` (ISO 26262 guard conditions checked), `process` (state transition action executed, cost `2`), and `report` (new vehicle state broadcast). The output is labeled `"State Machine Pattern | Automotive"`.

### What to Test & How
- Phase cost sum: assert `total == 5` from `{1,1,2,1}`.
- Automotive label: capture stdout and verify it contains `"State Machine Pattern | Automotive"`.
- Module name: verify output contains `"module=StateEngine"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four phase names are present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks the single-word label `"Automotive"` with exact casing. The edge-case note about ISO 26262 compliance confirms `"validate"` (cost `1`) represents safety guard conditions and `"process"` (cost `2`) represents the transition action. TC-01 guards this cost model. TC-03 ensures `StateEngine` is the module identifier and not an automotive-specific class.

## Overview
Demonstrates the State Machine Pattern applied to an automotive ECU, where the engine manages gear states, drive mode transitions, or fault recovery. Accumulates phase costs and prints a labeled summary.

## Unit Under Test
- **File:** `example-automotive.cpp`
- **Pattern:** State Machine Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Accumulated cost is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Automotive label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"State Machine Pattern | Automotive"`

### TC-03: Module is StateEngine
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=StateEngine"`

### TC-04: Total of 5 in output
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
- Automotive state machines must be ISO 26262-compliant in real applications; this example models cost phases only
- Label `"Automotive"` is single-word; case must match exactly

## Expected Outputs / Assertions
- `total == 5`
- stdout: `State Machine Pattern | Automotive | total=5 | module=StateEngine`
- Exit code `0`
