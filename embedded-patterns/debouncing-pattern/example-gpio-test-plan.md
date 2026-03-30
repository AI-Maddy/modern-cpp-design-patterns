# Test Plan: example-gpio.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Debouncing Pattern to GPIO input signals. The four `Metric` phases represent the GPIO debounce pipeline: `capture` (GPIO register read), `validate` (edge vs. level detection), `process` (time-window filter decision, cost `2`), and `report` (debounced signal delivery). The output line is tagged `"Debouncing Pattern | Gpio"` with the `DebounceFilter` module identifier, representing a single GPIO pin's debounce cost budget.

### What to Test & How
- Phase cost sum: assert `total == 5` from `{1,1,2,1}`.
- GPIO label: capture stdout and verify it contains `"Debouncing Pattern | Gpio"` — Title-case must be preserved exactly.
- Module name: verify output contains `"module=DebounceFilter"`.
- Total field: verify output contains `"total=5"`.
- Phase names: confirm all four phase names are present in `kMetrics`.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 is the domain-specific differentiator: `"Gpio"` uses Title-case (not `"GPIO"`), and a case-insensitive match would not catch a casing regression. TC-01 and TC-04 cover the two primary correctness claims. The edge-case note about time-window filtering motivates keeping TC-01 focused on cost-model arithmetic rather than timing behavior, which is not modeled. TC-05 ensures the phase array has not been accidentally modified to reflect a different GPIO scenario (e.g., adding an `"irq"` phase).

## Overview
Demonstrates the Debouncing Pattern applied to GPIO input signals, accumulating processing-phase costs and printing a labeled summary for the GPIO use case.

## Unit Under Test
- **File:** `example-gpio.cpp`
- **Pattern:** Debouncing Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Phase cost sum is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: GPIO variant label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Debouncing Pattern | Gpio"`

### TC-03: Module label is DebounceFilter
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=DebounceFilter"`

### TC-04: Printed total matches
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: All four phases present
- **Given:** `kMetrics`
- **When:** Phase names inspected
- **Then:** `"capture"`, `"validate"`, `"process"`, `"report"` all present

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- GPIO debouncing in real hardware requires time-window filtering; this example models cost phases, not time
- Label `"Gpio"` is Title-case; must match exactly (case-sensitive comparison)

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Debouncing Pattern | Gpio | total=5 | module=DebounceFilter`
- Exit code `0`
