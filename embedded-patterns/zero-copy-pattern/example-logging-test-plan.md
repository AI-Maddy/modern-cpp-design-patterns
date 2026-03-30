# Test Plan: example-logging.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Zero-Copy Pattern to zero-copy logging, where log records are passed by reference to a log sink to avoid duplicating potentially large log buffers. The four `Metric` phases model the zero-copy log pipeline: `capture` (log record reference acquired from pool), `validate` (log level and buffer bounds check), `process` (log sink invocation with record reference, cost `2`), and `report` (sink completion and reference released). The output is labeled `"Zero Copy Pattern | Logging"`.

### What to Test & How
- Accumulated cost: assert `total == 5` from `{1,1,2,1}`.
- Logging label: capture stdout and verify it contains `"Zero Copy Pattern | Logging"`.
- Module name: verify output contains `"module=ZeroCopyPipe"`.
- Total in output: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has exactly four entries.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks the single-word `"Logging"` label with exact casing. The edge-case note that zero-copy logging requires the sink to not hold the buffer after the call returns confirms that `"process"` at cost `2` represents the sink invocation that must complete before the buffer reference can be released. TC-01 guards this. TC-03 ensures `ZeroCopyPipe` is the module identifier.

## Overview
Demonstrates the Zero-Copy Pattern applied to zero-copy logging, where log records are passed by reference to a log sink to avoid copying large buffers. Accumulates phase costs and prints a labeled summary.

## Unit Under Test
- **File:** `example-logging.cpp`
- **Pattern:** Zero Copy Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Accumulated cost is five
- **Given:** Metrics `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Logging label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Zero Copy Pattern | Logging"`

### TC-03: Module is ZeroCopyPipe
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=ZeroCopyPipe"`

### TC-04: Total of 5 in output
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
- Label `"Logging"` is single-word; case must match exactly
- Zero-copy logging requires the log sink to not hold the buffer after the call returns; not modeled here

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Zero Copy Pattern | Logging | total=5 | module=ZeroCopyPipe`
- Exit code `0`
