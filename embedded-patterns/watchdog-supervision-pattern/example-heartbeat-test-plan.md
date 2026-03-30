# Test Plan: example-heartbeat.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Watchdog Supervision Pattern to heartbeat monitoring, where each supervised component actively sends a periodic heartbeat signal to the `WatchdogSupervisor`. Unlike kick-based watchdogs, the supervised entity initiates the signal rather than receiving a service. The four `Metric` phases model the heartbeat handling pipeline: `capture` (heartbeat signal received), `validate` (signal frequency and authenticity check), `process` (liveness window update, cost `2`), and `report` (supervision status updated). The output is labeled `"Watchdog Supervision Pattern | Heartbeat"`.

### What to Test & How
- Phase cost sum: assert `total == 5` from `{1,1,2,1}`.
- Heartbeat label: capture stdout and verify it contains `"Watchdog Supervision Pattern | Heartbeat"`.
- Module name: verify output contains `"module=WatchdogSupervisor"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four phase names are present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks the single-word `"Heartbeat"` label with exact casing. The edge-case note that heartbeat-based watchdogs differ from kick-based ones (active vs. passive signaling) confirms that `"process"` at cost `2` represents window update logic rather than a timer kick. TC-01 guards this cost. TC-03 ensures `WatchdogSupervisor` is the module and not a heartbeat-specific class.

## Overview
Demonstrates the Watchdog Supervision Pattern applied to heartbeat monitoring, where each supervised component periodically sends a heartbeat signal to the watchdog supervisor to confirm liveness. Accumulates phase costs and prints a labeled summary.

## Unit Under Test
- **File:** `example-heartbeat.cpp`
- **Pattern:** Watchdog Supervision Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Phase cost total is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Heartbeat label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Watchdog Supervision Pattern | Heartbeat"`

### TC-03: Module is WatchdogSupervisor
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=WatchdogSupervisor"`

### TC-04: Printed total is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: All four phases present
- **Given:** `kMetrics`
- **When:** Phase names checked
- **Then:** `"capture"`, `"validate"`, `"process"`, `"report"` present

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- Label `"Heartbeat"` is single-word; case must match exactly
- Heartbeat-based watchdogs differ from kick-based: the supervised entity actively sends signals rather than receiving service; this example models only cost overhead
- A missed heartbeat in real systems would trigger escalation; not modeled here

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Watchdog Supervision Pattern | Heartbeat | total=5 | module=WatchdogSupervisor`
- Exit code `0`
