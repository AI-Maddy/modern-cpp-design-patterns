# Test Plan: event-queue.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
The `EventQueue` class implements the Event Queue Pattern baseline, maintaining an initialization flag and two counters. Each `step` call represents posting and draining one event: `"tick"` models a successfully enqueued and dispatched event (incrementing `processed`), `"fault"` models an event that caused a processing error or queue overflow (incrementing `faults`). The net return value reflects queue health. The pre-initialization guard (`step` returns `-1`) models the requirement that the queue must be allocated before any event can be posted.

### What to Test & How
- Initialization: call `initialize()` and verify it returns `true`.
- Enqueue/dispatch path: `step("tick")` increments only `processed()`.
- Fault path: `step("fault")` increments only `faults()`.
- Accumulation: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return `==2`.
- Pre-init guard: `step("tick")` before `initialize()` returns `-1` with counters at `0`.
- Unknown event: `step("timeout")` leaves both counters at `0` and returns `0`.
- Console output: verify `[EVENT_QUEUE_PATTERN] processed=3 faults=1`.

### How the Test Cases Were Developed
TC-01 through TC-03 cover each of the three code branches in `step`. TC-04 applies a mixed four-event sequence to verify independent counter accumulation — the chosen sequence (`3 ticks, 1 fault`) produces a net of `2`, which is easy to verify independently. The unknown event `"timeout"` in TC-06 was chosen because timeouts are a real event-queue concept; confirming it is silently dropped ensures the queue does not process unregistered event types. TC-05 probes the guard boundary at the most safety-critical point.

## Overview
Implements the Event Queue Pattern baseline via the `EventQueue` class, which counts queued ticks and fault events and guards against use before initialization, returning the net count on each step.

## Unit Under Test
- **File:** `event-queue.cpp`
- **Pattern:** Event Queue Pattern
- **Key Types/Functions:** `EventQueue`, `EventQueue::initialize`, `EventQueue::step`, `EventQueue::processed`, `EventQueue::faults`

## Test Cases

### TC-01: initialize() returns true
- **Given:** Default-constructed `EventQueue`
- **When:** `initialize()` called
- **Then:** Returns `true`

### TC-02: Tick event is enqueued/processed
- **Given:** Initialized `EventQueue`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event increments fault counter
- **Given:** Initialized `EventQueue`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Mixed sequence yields correct state
- **Given:** Initialized `EventQueue`
- **When:** `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, return `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `EventQueue`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; both counters at `0`

### TC-06: Unrecognized event type is dropped
- **Given:** Initialized `EventQueue`
- **When:** `step("timeout")` called
- **Then:** Both counters remain `0`, returns `0`

## Edge Cases
- Event queues typically have a finite capacity; the baseline does not model overflow—verify behavior when fault count exceeds processed count
- Thread-safety is not modeled in the baseline; concurrent `step` calls require external synchronization
- `initialize()` idempotency: repeated calls must not reset counters

## Expected Outputs / Assertions
- After canonical sequence: `processed() == 3`, `faults() == 1`
- Console output: `[EVENT_QUEUE_PATTERN] processed=3 faults=1`
- Uninitialized `step` returns `-1`
