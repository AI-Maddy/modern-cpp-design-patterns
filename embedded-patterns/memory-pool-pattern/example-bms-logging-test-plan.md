# Test Plan: example-bms-logging.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Memory Pool Pattern to Battery Management System (BMS) logging, where fixed-size pool blocks are used for log records to guarantee deterministic allocation latency. The four `Metric` phases model per-log-record lifecycle: `capture` (BMS fault event captured), `validate` (severity/type check), `process` (log record formatted and written to pool block, cost `2`), and `report` (block pointer passed to log sink). The output is labeled `"Memory Pool Pattern | Bms Logging"`.

### What to Test & How
- Phase cost sum: assert `total == 5` from `{1,1,2,1}`.
- BMS Logging label: capture stdout and verify it contains `"Memory Pool Pattern | Bms Logging"` — two-word label with space must be verbatim.
- Module name: verify output contains `"module=MemoryPool"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four phase names are present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Bms Logging"` with its mixed case and space; `"BMS Logging"` or `"Bms_Logging"` would fail. The edge-case note about BMS deterministic latency confirms the memory pool is chosen to avoid heap fragmentation; `"process"` at cost `2` represents the formatting overhead. TC-01 guards this cost model. TC-03 ensures `MemoryPool` is the module identifier, preserving the pattern attribution.

## Overview
Demonstrates the Memory Pool Pattern applied to Battery Management System (BMS) logging, where fixed-size pool blocks are used for log records. Accumulates phase costs and prints a labeled summary.

## Unit Under Test
- **File:** `example-bms-logging.cpp`
- **Pattern:** Memory Pool Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Phase cost sum is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: BMS Logging label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Memory Pool Pattern | Bms Logging"`

### TC-03: Module is MemoryPool
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=MemoryPool"`

### TC-04: Printed total is 5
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
- `"Bms Logging"` label contains a space; must match verbatim
- BMS logging demands deterministic latency; pool allocation avoids heap fragmentation—this example models overhead cost only

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Memory Pool Pattern | Bms Logging | total=5 | module=MemoryPool`
- Exit code `0`
