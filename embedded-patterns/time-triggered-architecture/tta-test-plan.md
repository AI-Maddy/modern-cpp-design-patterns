# Test Plan: tta.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
The `TimeTriggeredKernel` class implements the Time-Triggered Architecture baseline, simulating a cooperative scheduler where tasks execute in fixed time slots. `step("tick")` models a time slot that was successfully dispatched and completed (incrementing `processed`), while `step("fault")` models a missed or overrun time slot — a deadline violation (incrementing `faults`). The net score quantifies scheduler reliability. The pre-initialization guard returning `-1` models the requirement that the kernel must be configured with a static schedule table before any time slot can be activated.

### What to Test & How
- Kernel start: call `initialize()` and verify it returns `true`.
- Successful slot: `step("tick")` increments only `processed()`.
- Overrun/missed slot: `step("fault")` increments only `faults()`.
- Accumulation: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return `==2`.
- Pre-init guard: `step("tick")` before `initialize()` returns `-1` with counters at `0`.
- Unknown event: `step("schedule")` leaves both counters at `0` and returns `0`.
- Console output: verify `[TIME_TRIGGERED_ARCHITECTURE] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 cover each branch in `step`. TC-04 uses a mixed sequence confirming independent counter accumulation with net score `2`. The unknown event `"schedule"` in TC-06 was chosen because scheduling is a real TTA concept; confirming it is silently dropped ensures the kernel does not conflate schedule-management events with slot execution events. TC-05 tests the pre-init guard — in real TTA systems, executing a task before the schedule table is loaded produces undefined behavior.

## Overview
Implements the Time-Triggered Architecture baseline via the `TimeTriggeredKernel` class, which simulates a scheduler that processes periodic tick events and fault events, tracking counts and returning a net score, with a guard against pre-initialization use.

## Unit Under Test
- **File:** `tta.cpp`
- **Pattern:** Time Triggered Architecture
- **Key Types/Functions:** `TimeTriggeredKernel`, `TimeTriggeredKernel::initialize`, `TimeTriggeredKernel::step`, `TimeTriggeredKernel::processed`, `TimeTriggeredKernel::faults`

## Test Cases

### TC-01: initialize() starts the kernel
- **Given:** Default-constructed `TimeTriggeredKernel`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event represents a scheduled time slot execution
- **Given:** Initialized `TimeTriggeredKernel`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event represents a missed or overrun time slot
- **Given:** Initialized `TimeTriggeredKernel`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Canonical mixed sequence produces correct scheduler state
- **Given:** Initialized `TimeTriggeredKernel`
- **When:** `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, net `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `TimeTriggeredKernel`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; counters remain `0`

### TC-06: Unknown event is silently ignored
- **Given:** Initialized `TimeTriggeredKernel`
- **When:** `step("schedule")` called
- **Then:** Both counters remain `0`, returns `0`

## Edge Cases
- TTA systems have strictly periodic task schedules; the baseline does not enforce timing
- Deadline violations in real TTA would trigger safety reactions; the baseline uses `"fault"` as a generic overrun signal
- `initialize()` twice must be idempotent; counters must not reset

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[TIME_TRIGGERED_ARCHITECTURE] processed=3 faults=1`
- Uninitialized `step` returns `-1`
