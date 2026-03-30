# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Debouncing Pattern (variant 1) using a `constexpr` `kMetrics` array of four `Metric` structs modeling a debounce processing pipeline: `capture` (raw signal sample), `validate` (window-comparison check), `process` (stable-state decision, cost `2`), and `report` (debounced signal output). The program accumulates costs and prints a single output line tagged `"Debouncing Pattern | 1"` with the `DebounceFilter` module identifier.

### What to Test & How
- Arithmetic: assert `total == 5` after summing `{1,1,2,1}`.
- Variant label: capture stdout and verify it contains `"Debouncing Pattern | 1"`.
- Module name: verify output contains `"module=DebounceFilter"`.
- Total field: verify output contains `"total=5"`.
- Phase membership: confirm `kMetrics` contains all four phase names.
- Exit code `0`.

### How the Test Cases Were Developed
TC-01 and TC-04 cover arithmetic and output formatting — the two independently testable properties of this program. The `"process"` cost of `2` carries the highest risk of regression if a developer refactors costs to be uniform; TC-01 catches that. TC-03 confirms the module identifier is `DebounceFilter` (not `ActiveObject` or `RingBuffer`), which would reveal a copy-paste from another pattern. TC-06 guards against lifetime issues with `string_view` members pointing to string literals.

## Overview
Demonstrates the Debouncing Pattern (variant 1) by accumulating the costs of four named processing phases and printing a labeled total with the `DebounceFilter` module identifier.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Debouncing Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Phase cost total is five
- **Given:** Phase costs `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Variant "1" label appears in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Debouncing Pattern | 1"`

### TC-03: Module label is DebounceFilter
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=DebounceFilter"`

### TC-04: Printed total is correct
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: kMetrics contains four phases
- **Given:** Compile-time `kMetrics`
- **When:** Inspected
- **Then:** Phases `"capture"`, `"validate"`, `"process"`, `"report"` present

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Executed
- **Then:** Returns `0`

## Edge Cases
- `"process"` cost `2` must not be accidentally reduced to `1`
- String-view members are non-owning; literal data must outlive any reads

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Debouncing Pattern | 1 | total=5 | module=DebounceFilter`
- Exit code `0`
