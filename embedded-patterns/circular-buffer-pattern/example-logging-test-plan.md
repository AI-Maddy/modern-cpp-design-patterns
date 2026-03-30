# Test Plan: example-logging.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Circular Buffer Pattern to a logging use case. The four `Metric` phases model the log-record lifecycle in a ring buffer: `capture` (record creation), `validate` (log-level or format check), `process` (log serialization/formatting, cost `2` reflecting higher overhead), and `report` (write to output sink). The variant label `"Logging"` in the output signals that this ring buffer is sized and managed for log-record throughput.

### What to Test & How
- Phase cost sum: assert `total == 5` after accumulating `{1,1,2,1}`.
- Domain label: capture stdout and verify it contains `"Circular Buffer Pattern | Logging"`.
- Module name: verify output contains `"module=RingBuffer"`.
- Total in output: verify output contains `"total=5"`.
- Phase names: confirm `kMetrics` contains `capture`, `validate`, `process`, `report`.
- Exit code `0`.

### How the Test Cases Were Developed
TC-01 and TC-04 cover the two core correctness invariants for this pattern. The edge-case note about `"process"` cost `2` representing log-formatting overhead directly drives the specificity of TC-01: a regression that reduces `process` to `1` would give `total=4`. TC-02 checks the `"Logging"` label, which signals use-case intent; a mismatch would indicate the wrong example file is under test. TC-03 confirms `RingBuffer` is the correct module identifier for this pattern family.

## Overview
Demonstrates the Circular Buffer Pattern in a logging use case, accumulating costs of four processing phases and printing a labeled total that identifies the logging scenario.

## Unit Under Test
- **File:** `example-logging.cpp`
- **Pattern:** Circular Buffer Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Accumulated phase costs equal five
- **Given:** Metrics with costs `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: "Logging" variant label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Circular Buffer Pattern | Logging"`

### TC-03: Module label is RingBuffer
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=RingBuffer"`

### TC-04: Printed total is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: Phase names are correct
- **Given:** `kMetrics` array
- **When:** Phase strings inspected
- **Then:** Phases are `capture`, `validate`, `process`, `report`

### TC-06: Process exits with code 0
- **Given:** Compiled binary
- **When:** Executed
- **Then:** Exit code `0`

## Edge Cases
- In a real logging circular buffer, overflow/wrap-around behavior is key; this example does not model it but the label signals intent for integration tests
- `"process"` cost is intentionally `2` to represent higher overhead of log formatting

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Circular Buffer Pattern | Logging | total=5 | module=RingBuffer`
- Exit code `0`
