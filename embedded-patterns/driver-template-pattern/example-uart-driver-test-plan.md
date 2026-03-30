# Test Plan: example-uart-driver.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Driver Template Pattern to a UART peripheral driver. The four `Metric` phases model the UART driver's per-frame lifecycle: `capture` (receive FIFO drain or transmit queue fill), `validate` (parity/framing error check), `process` (baud-rate-aware data decode or encode, cost `2`), and `report` (data delivered to application). The output is tagged `"Driver Template Pattern | Uart Driver"` with the `DriverTemplate` module identifier.

### What to Test & How
- Accumulated cost: assert `total == 5` from `{1,1,2,1}`.
- UART Driver label: capture stdout and verify it contains `"Driver Template Pattern | Uart Driver"` — including the space between the two words.
- Module name: verify output contains `"module=DriverTemplate"`.
- Total in output: verify output contains `"total=5"`.
- Phase names: confirm all four phases are present in `kMetrics`.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 is the domain-specific check: `"Uart Driver"` uses mixed case with a space, and `"UART Driver"` or `"Uart_Driver"` would fail. TC-01 guards arithmetic; baud-rate-aware decode is the dominant cost so `"process"` at `2` is justified. TC-03 confirms `DriverTemplate` is the correct module identifier — not a UART-specific class — preserving the pattern's abstraction intention. TC-05 and TC-06 round out the correctness and process guarantees.

## Overview
Demonstrates the Driver Template Pattern applied to a UART peripheral driver, accumulating processing phase costs and printing a labeled summary for the UART driver use case.

## Unit Under Test
- **File:** `example-uart-driver.cpp`
- **Pattern:** Driver Template Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Phase costs sum to five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: UART Driver label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Driver Template Pattern | Uart Driver"`

### TC-03: Module is DriverTemplate
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=DriverTemplate"`

### TC-04: Printed total is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: All four phases present
- **Given:** `kMetrics`
- **When:** Phases checked
- **Then:** `"capture"`, `"validate"`, `"process"`, `"report"`

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- Label `"Uart Driver"` has a space; must match verbatim in output assertions
- UART driver would include baud-rate configuration in a real implementation; this example models cost only

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Driver Template Pattern | Uart Driver | total=5 | module=DriverTemplate`
- Exit code `0`
