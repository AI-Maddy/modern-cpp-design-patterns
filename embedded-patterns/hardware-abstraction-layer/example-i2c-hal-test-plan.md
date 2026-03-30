# Test Plan: example-i2c-hal.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Hardware Abstraction Layer pattern to I2C bus communication. The four `Metric` phases model a single I2C transaction via the HAL: `capture` (I2C START and address phase), `validate` (ACK/NACK check), `process` (register read/write and data assembly, cost `2`), and `report` (data returned to caller). The `HalAdapter` module abstracts the I2C peripheral registers, and the output is labeled `"Hardware Abstraction Layer | I2c Hal"`.

### What to Test & How
- Cost accumulation: assert `total == 5` from `{1,1,2,1}`.
- I2C HAL label: capture stdout and verify it contains `"Hardware Abstraction Layer | I2c Hal"` — mixed case with space.
- Module name: verify output contains `"module=HalAdapter"`.
- Total in output: verify output contains `"total=5"`.
- Phase names: confirm all four phase names are present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"I2c Hal"` in mixed case — `"I2C HAL"` or `"i2c hal"` would both fail, making case sensitivity the primary risk. TC-01 guards the cost arithmetic; the edge-case note that I2C HAL exposes read/write register primitives confirms `"process"` at cost `2` represents the register access and data assembly logic. TC-03 ensures the generic `HalAdapter` identifier is preserved rather than being replaced by `I2cAdapter`.

## Overview
Demonstrates the Hardware Abstraction Layer pattern for I2C bus communication, accumulating processing phase costs and printing a labeled summary for the I2C HAL use case.

## Unit Under Test
- **File:** `example-i2c-hal.cpp`
- **Pattern:** Hardware Abstraction Layer
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Phase cost total is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: I2C HAL label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Hardware Abstraction Layer | I2c Hal"`

### TC-03: Module is HalAdapter
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=HalAdapter"`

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
- `"I2c Hal"` label uses mixed case and a space; must match exactly
- Real I2C HAL would expose read/write register primitives; this example abstracts those into cost phases

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Hardware Abstraction Layer | I2c Hal | total=5 | module=HalAdapter`
- Exit code `0`
