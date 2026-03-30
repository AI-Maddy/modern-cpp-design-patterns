# Test Plan: example-medical-device.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the State Machine Pattern to a medical device, managing transitions between operational modes: standby, active treatment, alarming, and maintenance. The four `Metric` phases model one operational mode transition: `capture` (clinical event received), `validate` (IEC 62304 guard conditions and safety interlock check), `process` (mode transition action and patient data update, cost `2`), and `report` (new operational mode published). The output is labeled `"State Machine Pattern | Medical Device"`.

### What to Test & How
- Phase cost accumulation: assert `total == 5` from `{1,1,2,1}`.
- Medical Device label: capture stdout and verify it contains `"State Machine Pattern | Medical Device"` — two-word label with space must be verbatim.
- Module name: verify output contains `"module=StateEngine"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four phase names are present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Medical Device"` verbatim with its space. The edge-case note about IEC 62304 compliance and patient data processing confirms `"process"` at cost `2` is intentional and represents the highest-complexity step. TC-01 guards this cost. TC-03 ensures `StateEngine` is the module — medical device domains might tempt renaming to `MedicalStateMachine`.

## Overview
Demonstrates the State Machine Pattern applied to a medical device, where the engine manages device operational modes (standby, active, alarming, maintenance). Accumulates phase costs and prints a labeled summary.

## Unit Under Test
- **File:** `example-medical-device.cpp`
- **Pattern:** State Machine Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total phase cost is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Accumulated
- **Then:** `total == 5`

### TC-02: Medical Device label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"State Machine Pattern | Medical Device"`

### TC-03: Module is StateEngine
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=StateEngine"`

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
- `"Medical Device"` label has a space; verbatim match required
- Medical devices require IEC 62304 compliance in real applications; this example models cost overhead only
- `"process"` cost `2` reflects higher computational overhead for patient data processing

## Expected Outputs / Assertions
- `total == 5`
- stdout: `State Machine Pattern | Medical Device | total=5 | module=StateEngine`
- Exit code `0`
