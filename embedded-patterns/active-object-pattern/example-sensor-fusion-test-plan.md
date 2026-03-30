# Test Plan: example-sensor-fusion.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Active Object Pattern to a sensor-fusion pipeline. The four `Metric` phases represent the stages of a fusion cycle: `capture` (raw sensor reads), `validate` (signal plausibility checks), `process` (fusion algorithm execution, cost `2` to reflect higher computation), and `report` (fused output publication). The `kMetrics` array is `constexpr`, making the accumulated cost compile-time deterministic, and the output line is tagged with `"Sensor Fusion"` to identify this use case.

### What to Test & How
- Cost accumulation: assert `total == 5` after iterating all four phase costs `{1,1,2,1}`.
- Domain label with space: capture stdout and verify it contains `"Active Object Pattern | Sensor Fusion"` — the two-word label must appear verbatim.
- Module field: verify output contains `"module=ActiveObject"`.
- Total field: verify output contains `"total=5"`.
- Phase membership: confirm `kMetrics` contains `"capture"`, `"validate"`, `"process"`, `"report"`.
- Exit code `0`.

### How the Test Cases Were Developed
TC-01 establishes the arithmetic baseline; the `"process"` cost of `2` (not `1`) is the primary source of off-by-one risk and is explicitly flagged in the edge-case note. TC-02 is the domain-specific differentiator: `"Sensor Fusion"` contains a space that could be split or dropped by output parsers, so verbatim substring matching is required. TC-03 through TC-05 decompose the output line for fine-grained diagnostics. TC-06 guards against abnormal termination on any conforming platform.

## Overview
Demonstrates the Active Object Pattern in a sensor-fusion context, summing phase costs over four processing stages and printing a labeled summary with the sensor-fusion use-case variant.

## Unit Under Test
- **File:** `example-sensor-fusion.cpp`
- **Pattern:** Active Object Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Phase cost accumulation is correct
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** All costs summed
- **Then:** `total == 5`

### TC-02: Sensor Fusion variant label appears in output
- **Given:** Executed binary
- **When:** stdout is captured
- **Then:** Contains `"Active Object Pattern | Sensor Fusion"`

### TC-03: Module label is correct
- **Given:** Executed binary
- **When:** stdout is captured
- **Then:** Contains `"module=ActiveObject"`

### TC-04: Printed total is accurate
- **Given:** Executed binary
- **When:** stdout is captured
- **Then:** Contains `"total=5"`

### TC-05: Phases are all represented
- **Given:** `kMetrics` array
- **When:** Phase names checked
- **Then:** `"capture"`, `"validate"`, `"process"`, `"report"` all present

### TC-06: Exit code is zero
- **Given:** Compiled binary
- **When:** Executed
- **Then:** Returns `0`

## Edge Cases
- Multi-word domain label `"Sensor Fusion"` must appear verbatim with the space preserved
- `"process"` cost is `2`, not `1`; total would be `4` if mistakenly assigned `1`

## Expected Outputs / Assertions
- `total == 5`
- stdout line: `Active Object Pattern | Sensor Fusion | total=5 | module=ActiveObject`
- Exit code `0`
