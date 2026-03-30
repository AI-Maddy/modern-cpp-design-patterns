# Test Plan: example-gpio-debounce.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the ISR Deferred Work Pattern to GPIO debounce processing. The ISR top half captures the raw edge event quickly, then posts a descriptor to the deferred queue; the bottom half handles the time-window debounce decision. The four `Metric` phases are: `capture` (ISR records edge, cost `1`), `validate` (edge plausibility check), `process` (debounce window evaluation, cost `2`), and `report` (stable signal delivered). The output is labeled `"Isr Deferred Work Pattern | Gpio Debounce"`.

### What to Test & How
- Phase cost sum: assert `total == 5` from `{1,1,2,1}`.
- GPIO Debounce label: capture stdout and verify it contains `"Isr Deferred Work Pattern | Gpio Debounce"` — two-word sub-label with space must be verbatim.
- Module name: verify output contains `"module=DeferredQueue"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four phase names are present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Gpio Debounce"` verbatim with its space; `"GPIO Debounce"` or `"GpioDebounce"` would fail. The edge-case note about debounce window timing confirms `"process"` at cost `2` represents the window evaluation logic, which is the primary deferred work. TC-01 guards this cost. TC-03 ensures the module remains `DeferredQueue` since this is the ISR deferred work pattern, not the interrupt-driven pattern.

## Overview
Demonstrates the ISR Deferred Work Pattern for GPIO debounce processing, where the ISR captures the edge and deferred work handles the debounce logic. Accumulates phase costs and prints a labeled summary.

## Unit Under Test
- **File:** `example-gpio-debounce.cpp`
- **Pattern:** ISR Deferred Work Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Phase cost total is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Accumulated
- **Then:** `total == 5`

### TC-02: GPIO Debounce label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Isr Deferred Work Pattern | Gpio Debounce"`

### TC-03: Module is DeferredQueue
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=DeferredQueue"`

### TC-04: Printed total is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: All four phases present
- **Given:** `kMetrics`
- **When:** Checked
- **Then:** All four phase names present

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- Label `"Gpio Debounce"` has a space; verbatim match required
- Debounce window timing is not modeled; only cost overhead is captured

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Isr Deferred Work Pattern | Gpio Debounce | total=5 | module=DeferredQueue`
- Exit code `0`
