# Test Plan: example-uart-bottom-half.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the ISR Deferred Work Pattern to UART bottom-half processing. The UART RX ISR (top half) stores the received byte and posts a work item to the deferred queue; the deferred task (bottom half) handles protocol decoding. The four `Metric` phases model this split: `capture` (ISR stores byte, cost `1` to keep ISR minimal), `validate` (protocol header check), `process` (full frame decode, cost `2`), and `report` (decoded frame delivered). The output is labeled `"Isr Deferred Work Pattern | Uart Bottom Half"`.

### What to Test & How
- Phase cost sum: assert `total == 5` from `{1,1,2,1}`.
- UART Bottom Half label: capture stdout and verify it contains `"Isr Deferred Work Pattern | Uart Bottom Half"` — three-word sub-label with spaces must appear verbatim.
- Module name: verify output contains `"module=DeferredQueue"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four phase names are present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 is the most demanding label assertion in this pattern family: `"Uart Bottom Half"` is a three-word label with two spaces. The edge-case note about this three-word label explicitly calls out that all spaces must appear verbatim, motivating a substring match rather than a split-and-compare approach. TC-01 guards the cost model, where the ISR's `"capture"` at cost `1` and the bottom half's `"process"` at cost `2` encode the real ISR/task latency split. TC-03 ensures `DeferredQueue` is the module identifier.

## Overview
Demonstrates the ISR Deferred Work Pattern for UART bottom-half processing, where the UART RX ISR (top half) posts data to a queue and a deferred task (bottom half) handles decoding. Accumulates phase costs and prints a labeled summary.

## Unit Under Test
- **File:** `example-uart-bottom-half.cpp`
- **Pattern:** ISR Deferred Work Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total phase cost is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Accumulated
- **Then:** `total == 5`

### TC-02: UART Bottom Half label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Isr Deferred Work Pattern | Uart Bottom Half"`

### TC-03: Module is DeferredQueue
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=DeferredQueue"`

### TC-04: Printed total is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: All phases present
- **Given:** `kMetrics`
- **When:** Phase names checked
- **Then:** `"capture"`, `"validate"`, `"process"`, `"report"` present

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- `"Uart Bottom Half"` is a three-word label with spaces; all spaces must appear verbatim
- Top-half and bottom-half timing constraints differ; this example abstracts both into cost phases

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Isr Deferred Work Pattern | Uart Bottom Half | total=5 | module=DeferredQueue`
- Exit code `0`
