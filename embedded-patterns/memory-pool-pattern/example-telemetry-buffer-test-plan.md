# Test Plan: example-telemetry-buffer.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Memory Pool Pattern to a telemetry buffer, where pool blocks hold telemetry frames awaiting transmission. Fixed-size pool allocation prevents heap fragmentation during high-frequency telemetry bursts. The four `Metric` phases model a telemetry buffer lifecycle: `capture` (telemetry data written to pool block), `validate` (frame integrity check), `process` (encoding and scheduling, cost `2`), and `report` (block pointer queued for transmission). The output is labeled `"Memory Pool Pattern | Telemetry Buffer"`.

### What to Test & How
- Phase cost total: assert `total == 5` from `{1,1,2,1}`.
- Telemetry Buffer label: capture stdout and verify it contains `"Memory Pool Pattern | Telemetry Buffer"` — two-word label with space must appear verbatim.
- Module name: verify output contains `"module=MemoryPool"`.
- Total in output: verify output contains `"total=5"`.
- Phase names: confirm all four phase names are present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Telemetry Buffer"` with its space verbatim. The edge-case note about pool block reuse across multiple telemetry frames confirms `"process"` at cost `2` represents the encoding and transmission scheduling overhead. TC-01 guards this arithmetic. TC-03 ensures `MemoryPool` is the module identifier rather than a telemetry-specific class name.

## Overview
Demonstrates the Memory Pool Pattern applied to a telemetry buffer, where pool blocks hold telemetry frames awaiting transmission. Accumulates phase costs and prints a labeled summary.

## Unit Under Test
- **File:** `example-telemetry-buffer.cpp`
- **Pattern:** Memory Pool Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Accumulated cost is five
- **Given:** Metrics `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Telemetry Buffer label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Memory Pool Pattern | Telemetry Buffer"`

### TC-03: Module is MemoryPool
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=MemoryPool"`

### TC-04: Total printed is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: Four phases present
- **Given:** `kMetrics`
- **When:** Phase names checked
- **Then:** `"capture"`, `"validate"`, `"process"`, `"report"` present

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- `"Telemetry Buffer"` label has a space; must match verbatim
- Pool block reuse across multiple telemetry frames is not modeled; only cost is captured

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Memory Pool Pattern | Telemetry Buffer | total=5 | module=MemoryPool`
- Exit code `0`
