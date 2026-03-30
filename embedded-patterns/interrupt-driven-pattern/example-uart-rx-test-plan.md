# Test Plan: example-uart-rx.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Interrupt Driven Pattern to UART receive interrupts. Each received byte fires an RX interrupt; the interrupt pipeline has four phases: `capture` (read byte from RX FIFO in ISR, cost `1` — must be minimal), `validate` (framing/parity error check), `process` (protocol decode or buffer management, cost `2`), and `report` (byte delivered to application). The output is labeled `"Interrupt Driven Pattern | Uart Rx"` with the `InterruptChannel` module.

### What to Test & How
- Phase cost sum: assert `total == 5` from `{1,1,2,1}`.
- UART RX label: capture stdout and verify it contains `"Interrupt Driven Pattern | Uart Rx"` — mixed case with space must be verbatim.
- Module name: verify output contains `"module=InterruptChannel"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four phases are present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Uart Rx"` with its mixed case and space — `"UART RX"` or `"UartRx"` would both fail. The edge-case note that UART RX ISRs must not block confirms `"capture"` at cost `1` (not `2`), which is verified by TC-01 asserting the total is `5` and not `6`. TC-03 ensures the module remains `InterruptChannel` and not a UART-specific derivative.

## Overview
Demonstrates the Interrupt Driven Pattern applied to UART receive interrupts, accumulating processing phase costs and printing a labeled summary for the UART RX interrupt use case.

## Unit Under Test
- **File:** `example-uart-rx.cpp`
- **Pattern:** Interrupt Driven Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Phase cost sum is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: UART RX label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Interrupt Driven Pattern | Uart Rx"`

### TC-03: Module is InterruptChannel
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=InterruptChannel"`

### TC-04: Total printed is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: All four phases present
- **Given:** `kMetrics`
- **When:** Checked
- **Then:** `"capture"`, `"validate"`, `"process"`, `"report"` present

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- UART RX ISRs must not block; ISR cost is modeled as `capture=1`
- `"Uart Rx"` label contains a space; verbatim match required

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Interrupt Driven Pattern | Uart Rx | total=5 | module=InterruptChannel`
- Exit code `0`
