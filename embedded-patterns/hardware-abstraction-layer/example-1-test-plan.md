# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Hardware Abstraction Layer pattern (variant 1) with a four-phase `constexpr kMetrics` array modeling HAL operation cost: `capture` (register read), `validate` (value range check), `process` (data transformation, cost `2`), and `report` (value forwarded to application). The output is tagged `"Hardware Abstraction Layer | 1"` with the `HalAdapter` module identifier.

### What to Test & How
- Cost accumulation: assert `total == 5` from `{1,1,2,1}`.
- Variant label: capture stdout and verify it contains `"Hardware Abstraction Layer | 1"`.
- Module name: verify output contains `"module=HalAdapter"`.
- Total field: verify output contains `"total=5"`.
- Phase membership: confirm all four phase names are present in `kMetrics`.
- Exit code `0`.

### How the Test Cases Were Developed
TC-01 guards arithmetic correctness; reducing `"process"` cost from `2` to `1` yields `total=4`. TC-03 checks `HalAdapter` as the module name — a different name like `SpiAdapter` or `I2cAdapter` would indicate a peripheral-specific derivative rather than the generic HAL. TC-02 distinguishes variant 1 from variant 2 and from domain-specific HAL examples. TC-05 validates phase membership to catch phase name misspellings that don't affect the sum.

## Overview
Demonstrates the HAL pattern (variant 1) by summing phase costs and printing a labeled total with the `HalAdapter` module identifier.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Hardware Abstraction Layer
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total phase cost is five
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Variant "1" in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Hardware Abstraction Layer | 1"`

### TC-03: Module is HalAdapter
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=HalAdapter"`

### TC-04: Printed total is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: Four phases in kMetrics
- **Given:** Array
- **When:** Phases inspected
- **Then:** `"capture"`, `"validate"`, `"process"`, `"report"`

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- `"process"` cost `2` must not be lowered

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Hardware Abstraction Layer | 1 | total=5 | module=HalAdapter`
- Exit code `0`
