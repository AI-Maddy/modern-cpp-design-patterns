# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the ISR Deferred Work Pattern (variant 1) with a four-phase `constexpr kMetrics` array: `capture` (ISR records the event descriptor, cost `1` — must be fast), `validate` (descriptor integrity check), `process` (bottom-half handler execution, cost `2`), and `report` (result forwarded). The output is tagged `"Isr Deferred Work Pattern | 1"` with the `DeferredQueue` module identifier.

### What to Test & How
- Cost accumulation: assert `total == 5` from `{1,1,2,1}`.
- Variant label: capture stdout and verify it contains `"Isr Deferred Work Pattern | 1"`.
- Module name: verify output contains `"module=DeferredQueue"`.
- Total field: verify output contains `"total=5"`.
- Phase membership: confirm `kMetrics` contains all four named phases in order.
- Exit code `0`.

### How the Test Cases Were Developed
The edge-case note about the pattern name using the full title `"Isr Deferred Work Pattern"` directly motivated TC-02: the three-word prefix `"Isr Deferred Work"` must appear exactly, as opposed to an acronym form. TC-01 guards the arithmetic with `"process"` at cost `2` representing bottom-half execution. TC-03 confirms `DeferredQueue` is the module identifier rather than `EventQueue` or `InterruptChannel`.

## Overview
Demonstrates the ISR Deferred Work Pattern (variant 1) by accumulating processing phase costs and printing a labeled total with the `DeferredQueue` module identifier.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** ISR Deferred Work Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total is five
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Variant "1" in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Isr Deferred Work Pattern | 1"`

### TC-03: Module is DeferredQueue
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=DeferredQueue"`

### TC-04: Total printed is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: Four phases present
- **Given:** `kMetrics`
- **When:** Inspected
- **Then:** `4` entries with `"capture"`, `"validate"`, `"process"`, `"report"`

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- Pattern name uses full title `"Isr Deferred Work Pattern"`; must match precisely

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Isr Deferred Work Pattern | 1 | total=5 | module=DeferredQueue`
- Exit code `0`
