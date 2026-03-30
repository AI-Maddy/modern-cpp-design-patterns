# Test Plan: example-interrupt-events.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Event Queue Pattern to interrupt-driven event posting, where ISR context posts lightweight event descriptors into a lock-free queue for deferred handling in task context. The four `Metric` phases model this pipeline: `capture` (ISR posts event to queue), `validate` (event type validation), `process` (handler invocation in task context, cost `2`), and `report` (acknowledgement back to ISR context). The output is labeled `"Event Queue Pattern | Interrupt Events"`.

### What to Test & How
- Phase cost total: assert `total == 5` from `{1,1,2,1}`.
- Interrupt Events label: capture stdout and verify it contains `"Event Queue Pattern | Interrupt Events"` — two-word label with space must be verbatim.
- Module name: verify output contains `"module=EventQueue"`.
- Total field: verify output contains `"total=5"`.
- Phase names: confirm all four phase names are present in `kMetrics`.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks the two-word label `"Interrupt Events"` verbatim; a parser splitting on spaces after `|` would produce `"Interrupt"` and `"Events"` separately. TC-01 guards the cost model; the edge-case note about ISR lock-free access explains why `"capture"` has cost `1` (ISR work must be minimal) while `"process"` has cost `2` (task-level dispatch). TC-03 ensures `EventQueue` is the module and not an ISR-specific class.

## Overview
Demonstrates the Event Queue Pattern for interrupt-driven event posting, accumulating processing phase costs and printing a labeled summary for the interrupt-events use case.

## Unit Under Test
- **File:** `example-interrupt-events.cpp`
- **Pattern:** Event Queue Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Accumulated cost equals five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Interrupt Events label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Event Queue Pattern | Interrupt Events"`

### TC-03: Module label is EventQueue
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=EventQueue"`

### TC-04: Printed total is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: All phases present in kMetrics
- **Given:** Array
- **When:** Phase names checked
- **Then:** `"capture"`, `"validate"`, `"process"`, `"report"` present

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- ISR-posted events require lock-free queue access; this example abstracts that away
- `"Interrupt Events"` label contains a space; verbatim match required

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Event Queue Pattern | Interrupt Events | total=5 | module=EventQueue`
- Exit code `0`
