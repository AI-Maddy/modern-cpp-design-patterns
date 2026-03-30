# Test Plan: example-rotary-encoder.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Debouncing Pattern to rotary encoder inputs. The four `Metric` phases model the quadrature-signal debounce pipeline: `capture` (A/B channel edge sample), `validate` (quadrature direction check), `process` (step count update and glitch filtering, cost `2` to reflect quadrature state machine logic), and `report` (position delta output). The output is labeled `"Debouncing Pattern | Rotary Encoder"` to identify this use case.

### What to Test & How
- Phase cost total: assert `total == 5` from `{1,1,2,1}`.
- Domain label with space: capture stdout and verify it contains `"Debouncing Pattern | Rotary Encoder"` — the two-word label with a space must appear verbatim.
- Module name: verify output contains `"module=DebounceFilter"`.
- Total in output: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has exactly four entries.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 is the critical domain case: `"Rotary Encoder"` is a two-word label with a space — output parsers that split on `|` and then on spaces would mangle it. TC-01 guards the cost arithmetic; the edge-case note that encoders produce quadrature signals (not just edges) motivates keeping `"process"` at cost `2`. TC-05 guards array size — rotary encoders have a well-defined two-phase signal, and the four processing phases are fixed; adding or removing a phase would change the cost total.

## Overview
Demonstrates the Debouncing Pattern applied to rotary encoder inputs, summing phase costs and printing a labeled summary for the rotary-encoder use case.

## Unit Under Test
- **File:** `example-rotary-encoder.cpp`
- **Pattern:** Debouncing Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total phase cost is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Accumulated
- **Then:** `total == 5`

### TC-02: Rotary Encoder label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Debouncing Pattern | Rotary Encoder"`

### TC-03: Module label matches
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=DebounceFilter"`

### TC-04: Total printed correctly
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: Four phases in kMetrics
- **Given:** `kMetrics`
- **When:** Size checked
- **Then:** Four entries

### TC-06: Binary exits cleanly
- **Given:** Compiled binary
- **When:** Run
- **Then:** Exit code `0`

## Edge Cases
- Multi-word label `"Rotary Encoder"` must appear verbatim with space
- Rotary encoders produce quadrature signals requiring edge-counting; this example models cost only

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Debouncing Pattern | Rotary Encoder | total=5 | module=DebounceFilter`
- Exit code `0`
