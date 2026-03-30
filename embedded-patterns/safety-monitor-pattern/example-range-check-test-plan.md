# Test Plan: example-range-check.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Safety Monitor Pattern to sensor range checking. The `SafetyMonitor` validates that each sensor reading falls within configured safe bounds. The four `Metric` phases are: `capture` (sensor value read), `validate` (bounds comparison against min/max thresholds, cost `1` — intentionally the primary check), `process` (fault reaction decision, cost `2`), and `report` (range-check result published). The output is labeled `"Safety Monitor Pattern | Range Check"`.

### What to Test & How
- Phase cost sum: assert `total == 5` from `{1,1,2,1}`.
- Range Check label: capture stdout and verify it contains `"Safety Monitor Pattern | Range Check"` — two-word label with space must be verbatim.
- Module name: verify output contains `"module=SafetyMonitor"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four phase names are present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Range Check"` verbatim with its space. The edge-case note that `"validate"` (cost `1`) represents the actual bounds comparison motivates examining the phase structure: TC-05 confirms `"validate"` is present and not renamed to `"check"` or `"bounds"`. TC-01 guards the total, where `"process"` at cost `2` represents the fault reaction decision after a bounds failure.

## Overview
Demonstrates the Safety Monitor Pattern applied to sensor range checking, where the monitor validates that sensor readings fall within safe bounds. Accumulates phase costs and prints a labeled summary.

## Unit Under Test
- **File:** `example-range-check.cpp`
- **Pattern:** Safety Monitor Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Phase cost sum is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Range Check label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Safety Monitor Pattern | Range Check"`

### TC-03: Module is SafetyMonitor
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=SafetyMonitor"`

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
- `"Range Check"` label has a space; must match verbatim
- Real range checks compare against configurable min/max bounds; this example models cost overhead only
- `"validate"` phase (cost `1`) represents the actual bounds comparison

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Safety Monitor Pattern | Range Check | total=5 | module=SafetyMonitor`
- Exit code `0`
