# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Interrupt Driven Pattern (variant 1) with a four-phase `constexpr kMetrics` array: `capture` (ISR latency and data read), `validate` (interrupt source verification), `process` (deferred handler execution, cost `2`), and `report` (results forwarded). The accumulated cost models the per-interrupt computational budget through capture-to-completion. The output is tagged `"Interrupt Driven Pattern | 1"` with the `InterruptChannel` module identifier.

### What to Test & How
- Cost total: assert `total == 5` from `{1,1,2,1}`.
- Variant label: capture stdout and verify it contains `"Interrupt Driven Pattern | 1"`.
- Module name: verify output contains `"module=InterruptChannel"`.
- Total field: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has four entries.
- Exit code `0`.

### How the Test Cases Were Developed
TC-01 guards the cost arithmetic — `"process"` at cost `2` represents deferred handler execution, which is the dominant cost in interrupt-driven systems. TC-03 checks `InterruptChannel` as the module name; using `EventQueue` or `DeferredQueue` instead would indicate incorrect module attribution. TC-02 distinguishes variant 1 from variant 2. The edge-case note that `"process"` cost must not be incorrectly assigned `1` directly motivates the explicit `total == 5` assertion.

## Overview
Demonstrates the Interrupt Driven Pattern (variant 1) by accumulating processing phase costs and printing a labeled total with the `InterruptChannel` module identifier.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Interrupt Driven Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total is five
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Variant "1" in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Interrupt Driven Pattern | 1"`

### TC-03: Module is InterruptChannel
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=InterruptChannel"`

### TC-04: Printed total is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: Four phases in kMetrics
- **Given:** Array
- **When:** Inspected
- **Then:** `4` entries

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- `"process"` cost `2` must not be incorrectly assigned `1`

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Interrupt Driven Pattern | 1 | total=5 | module=InterruptChannel`
- Exit code `0`
