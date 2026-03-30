# Test Plan: example-fault-tree.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Safety Monitor Pattern to fault tree analysis. The `SafetyMonitor` evaluates a hierarchy of fault conditions where AND/OR gate logic determines whether the top-level fault event is triggered. The four `Metric` phases model the fault tree evaluation: `capture` (system signals sampled), `validate` (individual gate conditions checked), `process` (fault tree logic evaluation, cost `2` reflecting tree traversal), and `report` (system safety decision published). The output is labeled `"Safety Monitor Pattern | Fault Tree"`.

### What to Test & How
- Phase cost total: assert `total == 5` from `{1,1,2,1}`.
- Fault Tree label: capture stdout and verify it contains `"Safety Monitor Pattern | Fault Tree"` — two-word label with space must be verbatim.
- Module name: verify output contains `"module=SafetyMonitor"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four phase names are present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Fault Tree"` verbatim with its space. The edge-case note about AND/OR gate logic confirms `"process"` at cost `2` represents tree traversal — the dominant computation in fault tree evaluation. TC-01 guards this cost model. TC-03 ensures `SafetyMonitor` is the module identifier and not a fault-tree-specific analysis class.

## Overview
Demonstrates the Safety Monitor Pattern applied to fault tree analysis, where the monitor evaluates a hierarchy of fault conditions to determine system safety state. Accumulates phase costs and prints a labeled summary.

## Unit Under Test
- **File:** `example-fault-tree.cpp`
- **Pattern:** Safety Monitor Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total phase cost is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Accumulated
- **Then:** `total == 5`

### TC-02: Fault Tree label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Safety Monitor Pattern | Fault Tree"`

### TC-03: Module is SafetyMonitor
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=SafetyMonitor"`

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
- `"Fault Tree"` label has a space; verbatim match required
- Fault tree evaluation involves AND/OR gate logic across fault events; this example models computational cost overhead only

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Safety Monitor Pattern | Fault Tree | total=5 | module=SafetyMonitor`
- Exit code `0`
