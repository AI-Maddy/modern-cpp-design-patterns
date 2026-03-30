# Test Plan: example-sensor-frame.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Memory Pool Pattern to sensor data frames, where fixed-size pool blocks are allocated for each sensor packet to avoid heap fragmentation. The four `Metric` phases model a sensor frame lifecycle: `capture` (sensor data written to pool block), `validate` (checksum or range check), `process` (frame assembly and metadata attachment, cost `2`), and `report` (pool block pointer passed to consumer). The output is labeled `"Memory Pool Pattern | Sensor Frame"`.

### What to Test & How
- Cost accumulation: assert `total == 5` from `{1,1,2,1}`.
- Sensor Frame label: capture stdout and verify it contains `"Memory Pool Pattern | Sensor Frame"` — two-word label with space must be verbatim.
- Module name: verify output contains `"module=MemoryPool"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four named entries are present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Sensor Frame"` with its space verbatim; `"SensorFrame"` without a space would fail. The edge-case note about fixed-size pool allocation for variable-payload frames confirms that `"process"` at cost `2` represents the metadata attachment overhead that makes fixed-size pools practical here. TC-01 guards this arithmetic. TC-03 ensures `MemoryPool` is the module identifier.

## Overview
Demonstrates the Memory Pool Pattern applied to sensor data frames, where a fixed-size pool provides zero-fragmentation allocation for sensor packets. Accumulates phase costs and prints a labeled summary.

## Unit Under Test
- **File:** `example-sensor-frame.cpp`
- **Pattern:** Memory Pool Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total phase cost is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Accumulated
- **Then:** `total == 5`

### TC-02: Sensor Frame label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Memory Pool Pattern | Sensor Frame"`

### TC-03: Module is MemoryPool
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=MemoryPool"`

### TC-04: Printed total is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: All phases in kMetrics
- **Given:** Array
- **When:** Inspected
- **Then:** Four entries with correct phase names

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- `"Sensor Frame"` label has a space; verbatim match required
- Sensor frames often have variable payload size; fixed-size pool allocation for this is intentional to avoid heap fragmentation

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Memory Pool Pattern | Sensor Frame | total=5 | module=MemoryPool`
- Exit code `0`
