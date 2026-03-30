# Test Plan: example-adc-hal.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Hardware Abstraction Layer pattern to ADC peripheral access. The four `Metric` phases model the ADC HAL operation per conversion: `capture` (trigger conversion and read result register), `validate` (voltage range check), `process` (scaling to physical units, cost `2`), and `report` (calibrated value forwarded). The `HalAdapter` module abstracts the ADC-specific register details behind the standard HAL interface, and the output is labeled `"Hardware Abstraction Layer | Adc Hal"`.

### What to Test & How
- Phase cost sum: assert `total == 5` from `{1,1,2,1}`.
- ADC HAL label: capture stdout and verify it contains `"Hardware Abstraction Layer | Adc Hal"` — mixed case with space must be exact.
- Module name: verify output contains `"module=HalAdapter"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four entries are present with correct names.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Adc Hal"` in mixed case with a space — `"ADC HAL"` or `"Adc_Hal"` would fail, making this the primary label correctness assertion. TC-01 guards the arithmetic; the edge-case note confirms ADC HAL abstracts channel multiplexing and resolution, and `"process"` at cost `2` represents the scaling computation. TC-03 ensures `HalAdapter` is the module name and not `AdcAdapter` or similar.

## Overview
Demonstrates the Hardware Abstraction Layer pattern for ADC peripheral access, summing processing phase costs and printing a labeled summary for the ADC HAL use case.

## Unit Under Test
- **File:** `example-adc-hal.cpp`
- **Pattern:** Hardware Abstraction Layer
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total phase cost is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Accumulated
- **Then:** `total == 5`

### TC-02: ADC HAL label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Hardware Abstraction Layer | Adc Hal"`

### TC-03: Module is HalAdapter
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=HalAdapter"`

### TC-04: Printed total is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: All four phases in kMetrics
- **Given:** Array
- **When:** Inspected
- **Then:** Four entries with correct names

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- `"Adc Hal"` uses mixed case with a space; match must be case-sensitive and include the space
- ADC HAL in real firmware abstracts resolution selection and channel multiplexing; this example models cost overhead only

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Hardware Abstraction Layer | Adc Hal | total=5 | module=HalAdapter`
- Exit code `0`
