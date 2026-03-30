# Test Plan: example-adc-driver.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Driver Template Pattern to an ADC (Analog-to-Digital Converter) driver. The four `Metric` phases model the ADC driver lifecycle per conversion: `capture` (trigger conversion and read result register), `validate` (range and noise check), `process` (scaling/calibration computation, cost `2`), and `report` (publish converted value). The output is tagged `"Driver Template Pattern | Adc Driver"` with the `DriverTemplate` module identifier.

### What to Test & How
- Cost accumulation: assert `total == 5` from `{1,1,2,1}`.
- ADC Driver label: capture stdout and verify it contains `"Driver Template Pattern | Adc Driver"` — Title-case with space must be exact.
- Module name: verify output contains `"module=DriverTemplate"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm `kMetrics` has all four named phases.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Adc Driver"` with its mixed-case and space — `"ADC Driver"` or `"Adc_Driver"` would fail this case. TC-01 guards against simplifying `"process"` from cost `2` to `1`, which would represent removing calibration overhead. TC-03 ensures the module identifier is `DriverTemplate` and not a peripheral-specific class. TC-05 and TC-06 provide completeness and process hygiene coverage.

## Overview
Demonstrates the Driver Template Pattern applied to an ADC (Analog-to-Digital Converter) driver, summing processing phase costs and printing a labeled summary for the ADC driver use case.

## Unit Under Test
- **File:** `example-adc-driver.cpp`
- **Pattern:** Driver Template Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total phase cost is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Accumulated
- **Then:** `total == 5`

### TC-02: ADC Driver label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Driver Template Pattern | Adc Driver"`

### TC-03: Module label is DriverTemplate
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=DriverTemplate"`

### TC-04: Correct total printed
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: All phases present
- **Given:** `kMetrics`
- **When:** Phases checked
- **Then:** `"capture"`, `"validate"`, `"process"`, `"report"` all present

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- Label `"Adc Driver"` uses Title-case and a space; must appear verbatim
- ADC drivers in real systems handle sampling rate, resolution, and calibration; this example models cost overhead only

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Driver Template Pattern | Adc Driver | total=5 | module=DriverTemplate`
- Exit code `0`
