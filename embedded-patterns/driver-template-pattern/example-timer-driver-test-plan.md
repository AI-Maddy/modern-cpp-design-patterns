# Test Plan: example-timer-driver.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Driver Template Pattern to a hardware timer driver. The four `Metric` phases represent the timer driver lifecycle per tick: `capture` (timer register read), `validate` (period and prescaler bounds check), `process` (callback dispatch or compare-register update, cost `2`), and `report` (elapsed time published). The `"Timer Driver"` label identifies the use case and the `DriverTemplate` module confirms the standard lifecycle contract is applied.

### What to Test & How
- Phase cost sum: assert `total == 5` from `{1,1,2,1}`.
- Timer Driver label with space: capture stdout and verify it contains `"Driver Template Pattern | Timer Driver"`.
- Module name: verify output contains `"module=DriverTemplate"`.
- Total in output: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has exactly four entries.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks the two-word label `"Timer Driver"` with its space — parsing tools that split on spaces would misparse `"Timer"` and `"Driver"` separately. TC-01 guards the cost arithmetic; the edge-case note that timer drivers manage period and prescaler confirms `"process"` overhead at cost `2` is intentional. TC-03 and TC-05 complete the output-field and array-integrity coverage.

## Overview
Demonstrates the Driver Template Pattern applied to a hardware timer driver, accumulating phase costs and printing a labeled summary for the timer driver use case.

## Unit Under Test
- **File:** `example-timer-driver.cpp`
- **Pattern:** Driver Template Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Accumulated cost is five
- **Given:** Metrics `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Timer Driver label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Driver Template Pattern | Timer Driver"`

### TC-03: Module is DriverTemplate
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=DriverTemplate"`

### TC-04: Printed total correct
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
- `"Timer Driver"` label contains a space; test parsers must handle this
- Timer drivers typically manage period and prescaler; those details are absent here by design

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Driver Template Pattern | Timer Driver | total=5 | module=DriverTemplate`
- Exit code `0`
