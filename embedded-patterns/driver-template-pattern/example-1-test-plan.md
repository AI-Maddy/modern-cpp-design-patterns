# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Driver Template Pattern (variant 1) with a four-phase `constexpr kMetrics` array: `capture` (hardware read), `validate` (data sanity check), `process` (data interpretation, cost `2`), and `report` (results forwarded). The accumulated cost represents the per-call computational overhead of the driver template lifecycle. The output is tagged `"Driver Template Pattern | 1"` with the `DriverTemplate` module identifier.

### What to Test & How
- Arithmetic: assert `total == 5` from costs `{1,1,2,1}`.
- Variant label: capture stdout and verify it contains `"Driver Template Pattern | 1"`.
- Module name: verify output contains `"module=DriverTemplate"`.
- Total field: verify output contains `"total=5"`.
- Phase membership: confirm all four phase names are present in `kMetrics`.
- Exit code `0`.

### How the Test Cases Were Developed
TC-01 guards against regressions that reduce `"process"` cost from `2` to `1` (yielding `total=4`). TC-03 confirms the module name is `DriverTemplate`, which prevents a copy-paste error from another pattern's module name. TC-02 checks the variant label `"1"` to distinguish from variant 2. TC-05 validates array membership rather than just size to catch phase name misspellings that would not affect the total.

## Overview
Demonstrates the Driver Template Pattern (variant 1) by accumulating phase costs and printing a labeled summary with the `DriverTemplate` module identifier.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Driver Template Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total is five
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Variant "1" in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Driver Template Pattern | 1"`

### TC-03: Module is DriverTemplate
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=DriverTemplate"`

### TC-04: Total printed is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: All phases present
- **Given:** `kMetrics`
- **When:** Phases checked
- **Then:** `"capture"`, `"validate"`, `"process"`, `"report"` present

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- Process cost `2` must not be halved during future refactors

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Driver Template Pattern | 1 | total=5 | module=DriverTemplate`
- Exit code `0`
