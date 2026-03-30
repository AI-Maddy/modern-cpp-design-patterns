# Test Plan: debouncing.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
The `DebounceFilter` class implements the Debouncing Pattern baseline, maintaining an initialization flag and two counters (`processed`, `faults`). Each `step` call classifies the incoming event string: `"tick"` increments `processed` (a stable, debounced signal accepted), `"fault"` increments `faults` (a bounce or glitch event detected), and any other string is silently dropped. Calling `step` before `initialize()` returns `-1`, enforcing the lifecycle gate that mirrors how a real debounce filter must be configured before it can accept signals.

### What to Test & How
- Initialization gate: call `initialize()` and verify it returns `true`; confirm subsequent `step` calls no longer return `-1`.
- Counter isolation: verify `step("tick")` increments only `processed()` and `step("fault")` increments only `faults()`.
- Net score accumulation: apply `{"tick","tick","fault","tick"}` and assert `processed()==3`, `faults()==1`, return value `==2`.
- Pre-init guard: call `step("tick")` before `initialize()` and assert return is `-1` with both counters at `0`.
- Unknown/bounce event: call `step("bounce")` on an initialized filter and assert both counters remain `0` with return `0`.
- Console output: verify `[DEBOUNCING_PATTERN] processed=3 faults=1` appears after the canonical sequence.

### How the Test Cases Were Developed
TC-01 through TC-03 cover each of the three code branches in `step` independently. TC-04 tests state accumulation with a mixed sequence that yields a net score of `2`, confirming both counters are maintained separately. The event name `"bounce"` in TC-06 was chosen deliberately — it is semantically adjacent to the debounce domain but must be a no-op — to verify the filter does not silently accept domain-sounding but unregistered event strings. TC-05 confirms the guard condition at the pre/post-`initialize` boundary.

## Overview
Implements the Debouncing Pattern baseline via the `DebounceFilter` class, which tracks processed ticks and fault events and guards against use before initialization, returning the net score (processed minus faults) on each step.

## Unit Under Test
- **File:** `debouncing.cpp`
- **Pattern:** Debouncing Pattern
- **Key Types/Functions:** `DebounceFilter`, `DebounceFilter::initialize`, `DebounceFilter::step`, `DebounceFilter::processed`, `DebounceFilter::faults`

## Test Cases

### TC-01: initialize() enables step processing
- **Given:** Default-constructed `DebounceFilter`
- **When:** `initialize()` is called
- **Then:** Returns `true`; subsequent `step` calls process normally

### TC-02: Tick increments processed counter
- **Given:** Initialized `DebounceFilter`
- **When:** `step("tick")` called once
- **Then:** `processed() == 1`, `faults() == 0`

### TC-03: Fault event increments fault counter
- **Given:** Initialized `DebounceFilter`
- **When:** `step("fault")` called once
- **Then:** `faults() == 1`, `processed() == 0`

### TC-04: Canonical event sequence produces correct counters
- **Given:** Initialized `DebounceFilter`
- **When:** Events `{"tick", "tick", "fault", "tick"}` processed
- **Then:** `processed() == 3`, `faults() == 1`, final `step` return `== 2`

### TC-05: step before initialize returns -1
- **Given:** Uninitialized `DebounceFilter`
- **When:** `step("tick")` called
- **Then:** Returns `-1`; counters remain `0`

### TC-06: Unrecognized event is ignored
- **Given:** Initialized `DebounceFilter`
- **When:** `step("bounce")` called (neither `"tick"` nor `"fault"`)
- **Then:** `processed() == 0`, `faults() == 0`, return value `0`

## Edge Cases
- Rapid alternating tick/fault sequences must not cause counter inconsistencies
- Multiple consecutive faults drive the net score negative; verify negative return values are handled correctly by callers
- `initialize()` called multiple times: idempotent behavior expected

## Expected Outputs / Assertions
- After `{"tick", "tick", "fault", "tick"}`: `processed() == 3`, `faults() == 1`
- Console output: `[DEBOUNCING_PATTERN] processed=3 faults=1`
- `step` on uninitialized object returns `-1`
