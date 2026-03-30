# Test Plan: example-rtos.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the State Machine Pattern to RTOS task state management, where the `StateEngine` tracks task lifecycle transitions: ready → running → blocked → suspended → ready. The four `Metric` phases model one task-state transition: `capture` (scheduler event received), `validate` (kernel object state consistency check), `process` (task context switch, cost `2` reflecting context-save/restore overhead), and `report` (new task state published to scheduler). The output is labeled `"State Machine Pattern | Rtos"`.

### What to Test & How
- Phase cost sum: assert `total == 5` from `{1,1,2,1}`.
- RTOS label: capture stdout and verify it contains `"State Machine Pattern | Rtos"` — Title-case `"Rtos"` must match exactly.
- Module name: verify output contains `"module=StateEngine"`.
- Total in output: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has exactly four entries.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Rtos"` in Title-case; the edge-case note explicitly warns that the label is `"Rtos"` not `"RTOS"`, making case sensitivity the primary risk for this assertion. TC-01 guards the cost model where context switch overhead justifies `"process"` at cost `2`. TC-03 ensures `StateEngine` is preserved and not replaced by an RTOS-kernel-specific class name.

## Overview
Demonstrates the State Machine Pattern integrated with an RTOS, where task states (ready, running, blocked, suspended) are managed by the state engine. Accumulates phase costs and prints a labeled summary.

## Unit Under Test
- **File:** `example-rtos.cpp`
- **Pattern:** State Machine Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Accumulated cost is five
- **Given:** Metrics `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: RTOS label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"State Machine Pattern | Rtos"`

### TC-03: Module is StateEngine
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=StateEngine"`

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
- Label is `"Rtos"` (Title-case), not `"RTOS"`; must match exactly
- RTOS task states involve kernel object manipulation; this example models only cost overhead

## Expected Outputs / Assertions
- `total == 5`
- stdout: `State Machine Pattern | Rtos | total=5 | module=StateEngine`
- Exit code `0`
