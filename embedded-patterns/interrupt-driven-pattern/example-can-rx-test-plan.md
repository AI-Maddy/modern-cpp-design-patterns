# Test Plan: example-can-rx.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Interrupt Driven Pattern to CAN bus receive interrupts. The four `Metric` phases model the CAN RX interrupt pipeline: `capture` (read message from mailbox on interrupt), `validate` (message ID filter check), `process` (frame parsing and data extraction, cost `2`), and `report` (message delivered to application queue). The output is labeled `"Interrupt Driven Pattern | Can Rx"` with the `InterruptChannel` module identifier.

### What to Test & How
- Phase cost sum: assert `total == 5` from `{1,1,2,1}`.
- CAN RX label: capture stdout and verify it contains `"Interrupt Driven Pattern | Can Rx"` — mixed case with space must be verbatim.
- Module name: verify output contains `"module=InterruptChannel"`.
- Total in output: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has exactly four entries.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Can Rx"` with mixed case and a space; `"CAN RX"` or `"Can_Rx"` would fail. TC-01 guards arithmetic; the edge-case note about CAN mailbox management confirms `"process"` at cost `2` represents frame parsing. TC-03 ensures `InterruptChannel` remains the module name and is not replaced by a CAN-specific class. TC-05 confirms the phase count has not changed to account for CAN-specific phases not present in the base model.

## Overview
Demonstrates the Interrupt Driven Pattern applied to CAN bus receive interrupts, accumulating processing phase costs and printing a labeled summary for the CAN RX use case.

## Unit Under Test
- **File:** `example-can-rx.cpp`
- **Pattern:** Interrupt Driven Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Accumulated cost is five
- **Given:** Metrics `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: CAN RX label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Interrupt Driven Pattern | Can Rx"`

### TC-03: Module is InterruptChannel
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=InterruptChannel"`

### TC-04: Total is 5 in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: Four phases in kMetrics
- **Given:** Array
- **When:** Size checked
- **Then:** `4`

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- CAN frame reception involves mailbox management; this example models only phase costs
- `"Can Rx"` label uses mixed case with a space; must match verbatim

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Interrupt Driven Pattern | Can Rx | total=5 | module=InterruptChannel`
- Exit code `0`
