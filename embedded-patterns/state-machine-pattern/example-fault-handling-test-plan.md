# Test Plan: example-fault-handling.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the State Machine Pattern to fault handling, where the `StateEngine` manages transitions between normal, degraded, and fault states based on detected errors. The four `Metric` phases model one fault-handling transition: `capture` (fault signal detected), `validate` (fault type and severity check), `process` (fault response action — shutdown, safe-mode, or recovery, cost `2`), and `report` (fault state published). The output is labeled `"State Machine Pattern | Fault Handling"`.

### What to Test & How
- Phase cost total: assert `total == 5` from `{1,1,2,1}`.
- Fault Handling label: capture stdout and verify it contains `"State Machine Pattern | Fault Handling"` — two-word label with space must be verbatim.
- Module name: verify output contains `"module=StateEngine"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four phase names are present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Fault Handling"` verbatim with its space. The edge-case note about latched faults requiring explicit reset confirms `"process"` at cost `2` represents the response action, not just detection. TC-01 guards this. TC-03 ensures `StateEngine` is the module identifier and not a fault-specific class.

## Overview
Demonstrates the State Machine Pattern applied to fault handling, where the engine transitions between normal, degraded, and fault states based on detected errors. Accumulates phase costs and prints a labeled summary.

## Unit Under Test
- **File:** `example-fault-handling.cpp`
- **Pattern:** State Machine Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Phase cost total is five
- **Given:** Metrics `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Fault Handling label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"State Machine Pattern | Fault Handling"`

### TC-03: Module is StateEngine
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=StateEngine"`

### TC-04: Total printed is 5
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
- `"Fault Handling"` label has a space; verbatim match required
- Real fault-handling states include latched faults that require explicit reset; not modeled here

## Expected Outputs / Assertions
- `total == 5`
- stdout: `State Machine Pattern | Fault Handling | total=5 | module=StateEngine`
- Exit code `0`
