# Test Plan: example-spi-hal.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Hardware Abstraction Layer pattern to SPI bus communication. The four `Metric` phases model a SPI HAL transaction: `capture` (CS assert and clock-out data), `validate` (received data integrity check), `process` (full-duplex data assembly, cost `2` reflecting simultaneous TX/RX handling), and `report` (data returned to caller). The `HalAdapter` module abstracts the SPI peripheral, and the output is labeled `"Hardware Abstraction Layer | Spi Hal"`.

### What to Test & How
- Phase cost sum: assert `total == 5` from `{1,1,2,1}`.
- SPI HAL label: capture stdout and verify it contains `"Hardware Abstraction Layer | Spi Hal"` — mixed case with space must appear verbatim.
- Module name: verify output contains `"module=HalAdapter"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four phase names present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Spi Hal"` in mixed case; `"SPI HAL"` or `"Spi_Hal"` would both fail. TC-01 guards the cost model; the note about full-duplex transfers justifies `"process"` at cost `2`. TC-03 ensures `HalAdapter` is used rather than a SPI-specific class. TC-05 and TC-06 complete the completeness and process guarantees.

## Overview
Demonstrates the Hardware Abstraction Layer pattern for SPI bus communication, accumulating processing phase costs and printing a labeled summary for the SPI HAL use case.

## Unit Under Test
- **File:** `example-spi-hal.cpp`
- **Pattern:** Hardware Abstraction Layer
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Accumulated phase cost is five
- **Given:** Metrics `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: SPI HAL label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Hardware Abstraction Layer | Spi Hal"`

### TC-03: Module identifier is HalAdapter
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=HalAdapter"`

### TC-04: Total is 5 in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: Four phases present
- **Given:** `kMetrics`
- **When:** Phase names checked
- **Then:** All four phases present

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- `"Spi Hal"` label uses mixed case and a space; verbatim match required
- SPI full-duplex transfers are not modeled; only cost overhead is represented

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Hardware Abstraction Layer | Spi Hal | total=5 | module=HalAdapter`
- Exit code `0`
