# Test Plan: example-sensor-validity.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Safety Monitor Pattern to sensor validity checking, where the monitor detects stale, disconnected, or corrupted sensor signals. The four `Metric` phases model the validity evaluation: `capture` (latest sensor value and timestamp sampled), `validate` (freshness timeout and bit-error check), `process` (validity decision and fault escalation, cost `2`), and `report` (sensor validity status published). The output is labeled `"Safety Monitor Pattern | Sensor Validity"`.

### What to Test & How
- Accumulated cost: assert `total == 5` from `{1,1,2,1}`.
- Sensor Validity label: capture stdout and verify it contains `"Safety Monitor Pattern | Sensor Validity"` — two-word label with space must be verbatim.
- Module name: verify output contains `"module=SafetyMonitor"`.
- Total in output: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has exactly four entries.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Sensor Validity"` verbatim with its space. The edge-case note about timeout detection confirms `"process"` at cost `2` represents the validity decision and escalation logic. TC-01 guards this arithmetic. TC-03 ensures `SafetyMonitor` is preserved — not a sensor-specific validity class. TC-05 checks array size since sensor validity monitors might be extended with a `"timeout"` phase in real implementations.

## Overview
Demonstrates the Safety Monitor Pattern applied to sensor validity checking, where the monitor detects stale, disconnected, or corrupted sensor signals. Accumulates phase costs and prints a labeled summary.

## Unit Under Test
- **File:** `example-sensor-validity.cpp`
- **Pattern:** Safety Monitor Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Accumulated cost is five
- **Given:** Metrics `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Sensor Validity label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Safety Monitor Pattern | Sensor Validity"`

### TC-03: Module is SafetyMonitor
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=SafetyMonitor"`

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
- `"Sensor Validity"` label has a space; verbatim match required
- Sensor validity checks may involve timeout detection; this example models only cost

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Safety Monitor Pattern | Sensor Validity | total=5 | module=SafetyMonitor`
- Exit code `0`
