# Test Plan: example-uart-rx.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Circular Buffer Pattern to a UART receive path. The four `Metric` phases model the stages of per-byte or per-frame UART RX processing through the ring buffer: `capture` (ISR stores byte into ring, cost `1`), `validate` (frame delimiter detection), `process` (protocol decode, cost `2`), and `report` (delivery to application layer). The `"Uart Rx"` label in the output signals that this ring buffer serves as the ISR-to-task handoff buffer for UART reception.

### What to Test & How
- Cost accumulation: assert `total == 5` from `{1,1,2,1}`.
- UART RX label: capture stdout and verify it contains `"Circular Buffer Pattern | Uart Rx"` — including the space between the two words.
- Module name: verify output contains `"module=RingBuffer"`.
- Total in output: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has exactly four entries.
- Clean exit with code `0`.

### How the Test Cases Were Developed
TC-02 is the most important domain-specific case: the `"Uart Rx"` label uses mixed-case with a space, and output parsers that split on spaces would incorrectly parse it; verbatim substring matching is required. TC-01 guards the arithmetic — the `"process"` cost of `2` captures the decode overhead, and reducing it would yield `total=4`. TC-05 checks array size because UART buffers typically need a power-of-two capacity; an extra entry would change the cost model without affecting the label.

## Overview
Demonstrates the Circular Buffer Pattern for a UART receive path, accumulating processing phase costs and printing a labeled summary for the UART RX use case.

## Unit Under Test
- **File:** `example-uart-rx.cpp`
- **Pattern:** Circular Buffer Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Cost sum is correct
- **Given:** Phase costs `{1, 1, 2, 1}`
- **When:** Accumulated
- **Then:** `total == 5`

### TC-02: UART RX variant label is present
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Circular Buffer Pattern | Uart Rx"`

### TC-03: Module label matches
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=RingBuffer"`

### TC-04: Printed total is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: Exactly four phases
- **Given:** `kMetrics` array
- **When:** Size checked
- **Then:** Four entries

### TC-06: Exits cleanly
- **Given:** Compiled binary
- **When:** Executed
- **Then:** Exit code `0`

## Edge Cases
- UART RX circular buffers typically operate under ISR pressure; this example models cost accounting only, not real ISR interaction
- Label contains a space between `"Uart"` and `"Rx"`; must appear verbatim

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Circular Buffer Pattern | Uart Rx | total=5 | module=RingBuffer`
- Exit code `0`
