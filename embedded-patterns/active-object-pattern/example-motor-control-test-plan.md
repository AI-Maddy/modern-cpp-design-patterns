# Test Plan: example-motor-control.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Active Object Pattern to a motor-control domain context. The `kMetrics` array models the four phases of a motor-control processing cycle — `capture` (sensor read), `validate` (range check), `process` (PID/control law, cost `2`), and `report` (output command) — and the total cost represents the computational budget consumed per control iteration. The output line is tagged with `"Motor Control"` to identify the use-case variant.

### What to Test & How
- Accumulated total: assert `total == 5` after summing the four phase costs `{1,1,2,1}`.
- Domain label: capture stdout and verify it contains `"Active Object Pattern | Motor Control"` with the space preserved exactly.
- Module identifier: verify output contains `"module=ActiveObject"`.
- Total field in output: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` contains exactly four `Metric` elements.
- Clean exit: verify exit code `0`.

### How the Test Cases Were Developed
TC-01 and TC-04 anchor the arithmetic and output total — the core correctness claims. TC-02 is domain-specific: `"Motor Control"` is a multi-word label with a space, so it can be silently truncated or split by a naive log parser; the test explicitly requires the space to be present verbatim. TC-03 and TC-05 complete the output-line coverage. The `"process"` phase cost of `2` reflects that control-law computation dominates the cycle; TC-05 confirms the array has exactly four phases so that no duplicate or missing entry could silently change the total.

## Overview
Demonstrates the Active Object Pattern in a motor-control domain context, accumulating phase costs across four processing stages and printing a labeled total.

## Unit Under Test
- **File:** `example-motor-control.cpp`
- **Pattern:** Active Object Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Correct total for motor-control phase costs
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Costs are accumulated
- **Then:** `total == 5`

### TC-02: Motor Control variant label is in output
- **Given:** Executed binary
- **When:** stdout is captured
- **Then:** Contains `"Active Object Pattern | Motor Control"`

### TC-03: Module identifier is printed correctly
- **Given:** Executed binary
- **When:** stdout is captured
- **Then:** Contains `"module=ActiveObject"`

### TC-04: Printed total matches sum
- **Given:** Executed binary
- **When:** stdout is captured
- **Then:** Contains `"total=5"`

### TC-05: Array contains exactly four phases
- **Given:** `kMetrics` array
- **When:** Size is checked
- **Then:** Exactly four `Metric` elements

### TC-06: Binary exits with code zero
- **Given:** Compiled binary
- **When:** Run to completion
- **Then:** Exit code `0`

## Edge Cases
- Domain label `"Motor Control"` contains a space; ensure the output parser does not split it incorrectly in downstream log analysis
- Phase costs are compile-time constants; any test harness injecting different values must recompile

## Expected Outputs / Assertions
- `total == 5`
- stdout line: `Active Object Pattern | Motor Control | total=5 | module=ActiveObject`
- Exit code `0`
