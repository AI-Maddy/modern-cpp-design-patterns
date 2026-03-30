# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Circular Buffer Pattern (variant 1) through a `constexpr` `kMetrics` array of four `Metric` structs representing buffer processing phases: `capture` (write), `validate` (bounds check), `process` (data transformation, cost `2`), and `report` (read-out). The program accumulates the integer costs and prints a single output line tagged with `"Circular Buffer Pattern | 1"` and the `RingBuffer` module identifier.

### What to Test & How
- Accumulation: assert `total == 5` after summing `{1,1,2,1}`.
- Variant label: capture stdout and verify it contains `"Circular Buffer Pattern | 1"`.
- Module name: verify output contains `"module=RingBuffer"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: inspect `kMetrics` for all four phase names.
- Exit code `0`.

### How the Test Cases Were Developed
TC-01 and TC-04 establish the two primary correctness claims (arithmetic and output formatting). The `"process"` cost of `2` is identified as the likely source of off-by-one error (`total=4`), motivating the explicit total assertion. TC-03 confirms the module name is `RingBuffer` (not `ActiveObject` or other), which would indicate a copy-paste from a different pattern. TC-05 confirms array integrity so that a missing or extra entry would be caught before it silently changes the total.

## Overview
Demonstrates the Circular Buffer Pattern (variant 1) by summing the costs of four processing phases and printing a labeled total with the `RingBuffer` module identifier.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Circular Buffer Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Costs sum to five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** All costs are accumulated
- **Then:** `total == 5`

### TC-02: Variant label "1" appears in output
- **Given:** Executed binary
- **When:** stdout is captured
- **Then:** Contains `"Circular Buffer Pattern | 1"`

### TC-03: Module label is RingBuffer
- **Given:** Executed binary
- **When:** stdout is captured
- **Then:** Contains `"module=RingBuffer"`

### TC-04: Printed total matches sum
- **Given:** Executed binary
- **When:** stdout is captured
- **Then:** Contains `"total=5"`

### TC-05: All four phases are in kMetrics
- **Given:** `kMetrics` constexpr array
- **When:** Phase names are checked
- **Then:** `"capture"`, `"validate"`, `"process"`, `"report"` all present

### TC-06: Clean exit
- **Given:** Compiled binary
- **When:** Executed
- **Then:** Exit code `0`

## Edge Cases
- `"process"` cost is `2`; a common off-by-one error assigns it `1`, yielding `total=4`
- `string_view` fields must not outlive their string-literal storage

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Circular Buffer Pattern | 1 | total=5 | module=RingBuffer`
- Exit code `0`
