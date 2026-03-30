# Test Plan: example-safety-loop.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Watchdog Supervision Pattern to a safety loop, where the `WatchdogSupervisor` verifies that the safety monitoring loop completes within its required period on every cycle. The four `Metric` phases model the supervision per safety-loop iteration: `capture` (loop completion signal received), `validate` (timing constraint check against deadline), `process` (watchdog window refresh and escalation decision, cost `2`), and `report` (supervision health updated). The output is labeled `"Watchdog Supervision Pattern | Safety Loop"`.

### What to Test & How
- Phase cost total: assert `total == 5` from `{1,1,2,1}`.
- Safety Loop label: capture stdout and verify it contains `"Watchdog Supervision Pattern | Safety Loop"` — two-word label with space must be verbatim.
- Module name: verify output contains `"module=WatchdogSupervisor"`.
- Total in output: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has exactly four entries.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Safety Loop"` verbatim with its space. The edge-case note that safety loops have the tightest watchdog deadlines confirms `"process"` at cost `2` represents the escalation decision — the highest-consequence step. TC-01 guards this arithmetic. TC-03 ensures `WatchdogSupervisor` is the module identifier rather than a safety-loop-specific class.

## Overview
Demonstrates the Watchdog Supervision Pattern applied to a safety loop, where the watchdog supervisor verifies that the safety monitoring loop completes within its required period. Accumulates phase costs and prints a labeled summary.

## Unit Under Test
- **File:** `example-safety-loop.cpp`
- **Pattern:** Watchdog Supervision Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Accumulated cost is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Safety Loop label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Watchdog Supervision Pattern | Safety Loop"`

### TC-03: Module is WatchdogSupervisor
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=WatchdogSupervisor"`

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
- `"Safety Loop"` label has a space; verbatim match required
- Safety loops typically have the tightest watchdog deadlines; a single overrun triggers a reset in real systems
- This example models cost accounting only; no real timing verification occurs

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Watchdog Supervision Pattern | Safety Loop | total=5 | module=WatchdogSupervisor`
- Exit code `0`
