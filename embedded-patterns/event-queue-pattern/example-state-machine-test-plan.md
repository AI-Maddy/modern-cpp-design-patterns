# Test Plan: example-state-machine.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Event Queue Pattern as the event delivery mechanism feeding a state machine. Events are captured from external sources and queued; the state machine consumes them to drive transitions. The four `Metric` phases model this integration: `capture` (external event posted to queue), `validate` (event type recognized by state machine), `process` (transition handler executed, cost `2`), and `report` (new state published). The output is labeled `"Event Queue Pattern | State Machine"`.

### What to Test & How
- Phase cost sum: assert `total == 5` from `{1,1,2,1}`.
- State Machine label: capture stdout and verify it contains `"Event Queue Pattern | State Machine"` — two-word label with space must be verbatim.
- Module name: verify output contains `"module=EventQueue"`.
- Total in output: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has four entries.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"State Machine"` with its space verbatim; `"StateMachine"` without a space would fail. The edge-case note about priority inversion explains why `"process"` carries cost `2` — transition handlers are the dominant computation. TC-01 guards the arithmetic. TC-03 ensures `EventQueue` (not `StateEngine`) is the module identifier — the queue is the unit under observation, not the state machine it feeds.

## Overview
Demonstrates the Event Queue Pattern feeding a state machine, accumulating processing phase costs and printing a labeled summary for the state-machine integration use case.

## Unit Under Test
- **File:** `example-state-machine.cpp`
- **Pattern:** Event Queue Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Phase costs sum to five
- **Given:** Metrics `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: State Machine label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Event Queue Pattern | State Machine"`

### TC-03: Module label is EventQueue
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=EventQueue"`

### TC-04: Total printed correctly
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: kMetrics array size is four
- **Given:** Array
- **When:** Size checked
- **Then:** `4`

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- Label `"State Machine"` has a space; must appear verbatim
- Event queues feeding state machines can experience priority inversion; not modeled in this example

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Event Queue Pattern | State Machine | total=5 | module=EventQueue`
- Exit code `0`
