# Test Plan: driver-template.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
The `DriverTemplate` class implements the Driver Template Pattern baseline, providing a standardized hardware driver lifecycle contract: `initialize` must be called before `step`, and `step` routes incoming event strings to either the `processed` or `faults` counter. This models the mandatory `open → read/write → close` lifecycle that all hardware drivers are expected to follow in embedded systems. The `-1` sentinel from pre-initialized `step` calls enforces that no driver operation can proceed until hardware resources are allocated.

### What to Test & How
- Lifecycle contract: call `initialize()` first and verify it returns `true`; confirm subsequent `step` calls succeed.
- Event routing: verify `step("tick")` increments only `processed()` and `step("fault")` increments only `faults()`.
- Net score: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return `==2`.
- Guard enforcement: call `step("tick")` before `initialize()` and assert return `-1` with counters at `0`.
- Unknown event: call `step("reset")` and verify both counters remain `0` with return `0`.
- Console output: verify `[DRIVER_TEMPLATE_PATTERN] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 map directly to the three code branches (pre-init guard / tick / fault). TC-04 verifies independent counter accumulation with a mixed four-event sequence producing net score `2`. The unknown event in TC-06 is `"reset"`, which is a real driver operation concept, chosen to confirm the template does not accidentally handle hardware-sounding strings beyond `"tick"` and `"fault"`. TC-05 confirms the guard boundary — critical for ensuring no driver function executes against uninitialized hardware state.

## Overview
Implements the Driver Template Pattern baseline via the `DriverTemplate` class, providing a standard lifecycle (initialize / step / query) that all hardware drivers are expected to implement, with guards against pre-initialization use.

## Unit Under Test
- **File:** `driver-template.cpp`
- **Pattern:** Driver Template Pattern
- **Key Types/Functions:** `DriverTemplate`, `DriverTemplate::initialize`, `DriverTemplate::step`, `DriverTemplate::processed`, `DriverTemplate::faults`

## Test Cases

### TC-01: initialize() succeeds on first call
- **Given:** Default-constructed `DriverTemplate`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event increments processed counter
- **Given:** Initialized `DriverTemplate`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event increments fault counter only
- **Given:** Initialized `DriverTemplate`
- **When:** `step("fault")` called
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Canonical sequence produces correct state
- **Given:** Initialized `DriverTemplate`
- **When:** Events `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, net score `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `DriverTemplate`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; both counters remain `0`

### TC-06: Unrecognized event is silently ignored
- **Given:** Initialized `DriverTemplate`
- **When:** `step("reset")` called
- **Then:** `processed() == 0`, `faults() == 0`, returns `0`

## Edge Cases
- Driver implementations extending this template must call `initialize()` before `step`
- `initialize()` called twice must be idempotent
- Event matching is case-sensitive: `"Tick"` is not handled

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[DRIVER_TEMPLATE_PATTERN] processed=3 faults=1`
- Pre-init `step` returns `-1`
