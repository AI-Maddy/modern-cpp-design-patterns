# Test Plan: example-task-monitor.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Watchdog Supervision Pattern to task-level monitoring, where each RTOS task must register a heartbeat with the `WatchdogSupervisor` within its allowed supervision window. The four `Metric` phases model per-task supervision: `capture` (task heartbeat received), `validate` (task ID and window check), `process` (per-task liveness record update, cost `2` reflecting per-task state management), and `report` (task supervision status published). The output is labeled `"Watchdog Supervision Pattern | Task Monitor"`.

### What to Test & How
- Phase cost sum: assert `total == 5` from `{1,1,2,1}`.
- Task Monitor label: capture stdout and verify it contains `"Watchdog Supervision Pattern | Task Monitor"` — two-word label with space must be verbatim.
- Module name: verify output contains `"module=WatchdogSupervisor"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four phase names are present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Task Monitor"` verbatim with its space. The edge-case note about per-task timers confirms `"process"` at cost `2` represents updating a per-task record rather than a single global counter. TC-01 guards this cost model. TC-03 ensures `WatchdogSupervisor` is preserved and not replaced by a task-monitoring-specific class. The note about escalation to a system-level watchdog reset motivates TC-05 ensuring exactly four phases — no escalation phase should be added.

## Overview
Demonstrates the Watchdog Supervision Pattern applied to task-level monitoring, where each RTOS task must register a heartbeat with the watchdog supervisor within its allowed window. Accumulates phase costs and prints a labeled summary.

## Unit Under Test
- **File:** `example-task-monitor.cpp`
- **Pattern:** Watchdog Supervision Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Phase cost total is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Task Monitor label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Watchdog Supervision Pattern | Task Monitor"`

### TC-03: Module is WatchdogSupervisor
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=WatchdogSupervisor"`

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
- `"Task Monitor"` label has a space; verbatim match required
- Task-level watchdog monitoring requires per-task timers; this example models cost overhead only
- A missed heartbeat in a real system would escalate to a system-level watchdog reset

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Watchdog Supervision Pattern | Task Monitor | total=5 | module=WatchdogSupervisor`
- Exit code `0`
