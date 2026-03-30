# Test Plan: watchdog.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
The `WatchdogSupervisor` class implements the Watchdog Supervision Pattern baseline, tracking successful watchdog kicks (`step("tick")` — incrementing `processed`) and missed kicks (`step("fault")` — incrementing `faults`). A missed kick in real systems triggers a hardware reset; the baseline only counts misses, returning the net supervision score. The pre-initialization guard returning `-1` models the requirement that the watchdog must be configured and started before any supervised entity can register.

### What to Test & How
- Supervisor activation: call `initialize()` and verify it returns `true`.
- Successful kick: `step("tick")` increments only `processed()`.
- Missed kick: `step("fault")` increments only `faults()`.
- Health score: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return `==2`.
- Pre-init guard: `step("tick")` before `initialize()` returns `-1` with counters at `0`.
- Unknown event: `step("timeout")` leaves both counters at `0` and returns `0`.
- Console output: verify `[WATCHDOG_SUPERVISION_PATTERN] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 cover each branch in `step`. TC-04 uses a mixed four-event sequence with net score `2` to confirm independent accumulation. The unknown event `"timeout"` in TC-06 was chosen deliberately — watchdog timeouts are a real concept, but the baseline tracks only kick events; confirming it is dropped ensures timeouts are not counted as misses. TC-05 tests the guard boundary, which in real watchdog systems prevents registering a supervised entity before the watchdog timer is running.

## Overview
Implements the Watchdog Supervision Pattern baseline via the `WatchdogSupervisor` class, which tracks serviced (processed) and missed (faults) watchdog kicks, returning a net supervision score, with a guard against pre-initialization use.

## Unit Under Test
- **File:** `watchdog.cpp`
- **Pattern:** Watchdog Supervision Pattern
- **Key Types/Functions:** `WatchdogSupervisor`, `WatchdogSupervisor::initialize`, `WatchdogSupervisor::step`, `WatchdogSupervisor::processed`, `WatchdogSupervisor::faults`

## Test Cases

### TC-01: initialize() activates the supervisor
- **Given:** Default-constructed `WatchdogSupervisor`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event represents a successful watchdog kick
- **Given:** Initialized `WatchdogSupervisor`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event models a missed watchdog service
- **Given:** Initialized `WatchdogSupervisor`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Canonical mixed sequence produces correct watchdog health
- **Given:** Initialized `WatchdogSupervisor`
- **When:** `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, net `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `WatchdogSupervisor`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; counters remain `0`

### TC-06: Unknown event is ignored
- **Given:** Initialized `WatchdogSupervisor`
- **When:** `step("timeout")` called
- **Then:** Both counters remain `0`, returns `0`

## Edge Cases
- Real watchdogs trigger a system reset if not serviced within a window; the baseline only counts misses
- Multiple faults in succession indicate a hung or crashed task; net score goes negative
- `initialize()` twice must be idempotent

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[WATCHDOG_SUPERVISION_PATTERN] processed=3 faults=1`
- Uninitialized `step` returns `-1`
