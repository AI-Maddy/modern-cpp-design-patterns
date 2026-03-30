# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Event Queue Pattern (variant 1) with a four-phase `constexpr kMetrics` array: `capture` (event posted to queue), `validate` (event type check), `process` (event handler dispatch, cost `2`), and `report` (completion acknowledgement). The accumulated cost represents the per-event computational overhead through the queue dispatch pipeline. The output is tagged `"Event Queue Pattern | 1"` with the `EventQueue` module identifier.

### What to Test & How
- Cost accumulation: assert `total == 5` from `{1,1,2,1}`.
- Variant label: capture stdout and verify it contains `"Event Queue Pattern | 1"`.
- Module name: verify output contains `"module=EventQueue"`.
- Total field: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has exactly four entries.
- Exit code `0`.

### How the Test Cases Were Developed
TC-01 and TC-04 are the primary correctness claims; the note about compile-time constants confirms TC-01 is deterministic. TC-03 confirms `EventQueue` is the correct module identifier — not `TopicBus` or another pub-sub class. TC-02 checks `"| 1 |"` specifically to distinguish from variant 2. TC-05 guards array size since the four phases are fixed for this queue dispatch model.

## Overview
Demonstrates the Event Queue Pattern (variant 1) by accumulating processing phase costs and printing a labeled total with the `EventQueue` module identifier.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Event Queue Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Phase costs total five
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Variant "1" in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Event Queue Pattern | 1"`

### TC-03: Module label is EventQueue
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=EventQueue"`

### TC-04: Total printed is 5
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
- Phases are compile-time; no dynamic event dispatching occurs here

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Event Queue Pattern | 1 | total=5 | module=EventQueue`
- Exit code `0`
