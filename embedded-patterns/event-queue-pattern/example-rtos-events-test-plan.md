# Test Plan: example-rtos-events.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Event Queue Pattern to RTOS task notification and event dispatching. RTOS event queues allow tasks to post typed events that other tasks or ISRs consume. The four `Metric` phases represent the RTOS queue dispatch cycle: `capture` (event sent via RTOS queue primitive), `validate` (event payload check), `process` (handler execution in the receiving task, cost `2`), and `report` (completion notification). The output is labeled `"Event Queue Pattern | Rtos Events"`.

### What to Test & How
- Cost accumulation: assert `total == 5` from `{1,1,2,1}`.
- RTOS Events label: capture stdout and verify it contains `"Event Queue Pattern | Rtos Events"` — two-word label with space must appear verbatim.
- Module name: verify output contains `"module=EventQueue"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four phases are present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Rtos Events"` with its space verbatim; `"RTOS Events"` with all-caps `RTOS` would fail. TC-01 guards the cost model. The edge-case note about task notification primitives confirms that `"process"` at cost `2` represents handler execution in a separate RTOS task — the dominant overhead. TC-03 ensures the module identifier does not drift to a RTOS-primitive-specific class name.

## Overview
Demonstrates the Event Queue Pattern applied to RTOS event dispatching, accumulating processing phase costs and printing a labeled summary for the RTOS events use case.

## Unit Under Test
- **File:** `example-rtos-events.cpp`
- **Pattern:** Event Queue Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Accumulated cost is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: RTOS Events label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Event Queue Pattern | Rtos Events"`

### TC-03: Module is EventQueue
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=EventQueue"`

### TC-04: Total printed is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: All four phases present
- **Given:** `kMetrics`
- **When:** Phases checked
- **Then:** `"capture"`, `"validate"`, `"process"`, `"report"`

### TC-06: Clean exit
- **Given:** Compiled binary
- **When:** Run
- **Then:** Exit code `0`

## Edge Cases
- RTOS event queues involve task notification primitives; this example models only cost accounting
- `"Rtos Events"` label contains a space; must match verbatim

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Event Queue Pattern | Rtos Events | total=5 | module=EventQueue`
- Exit code `0`
