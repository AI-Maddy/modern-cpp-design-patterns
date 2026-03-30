# Test Plan: example-telemetry.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Active Object Pattern to a telemetry pipeline. The `kMetrics` constexpr array models four telemetry processing stages: `capture` (sensor/system data collection), `validate` (data integrity check), `process` (encoding/packaging, cost `2`), and `report` (transmission). The accumulated cost total is emitted on a single output line tagged with `"Telemetry"` and the `ActiveObject` module identifier.

### What to Test & How
- Arithmetic correctness: assert `total == 5` after accumulating costs `{1,1,2,1}`.
- Domain label: capture stdout and verify it contains `"Active Object Pattern | Telemetry"`.
- Module field: verify output contains `"module=ActiveObject"`.
- Total field: verify output contains `"total=5"`.
- Phase ordering: inspect `kMetrics` to confirm phases appear in order `capture`, `validate`, `process`, `report`.
- Clean exit with code `0`.

### How the Test Cases Were Developed
TC-01 and TC-04/05 address the two independent correctness concerns: arithmetic and output formatting. The `"process"` cost of `2` vs `1` for all other phases is the single most likely source of a total-mismatch regression, so it is explicitly highlighted in the edge cases. TC-05 checks field order in `kMetrics` because a reordering bug would not change the total but would misrepresent which phase carries which cost. TC-06 ensures the binary terminates normally, which would fail if, for example, a `string_view` dangled.

## Overview
Demonstrates the Active Object Pattern applied to a telemetry context, accumulating processing phase costs and printing a labeled summary showing the telemetry use-case variant.

## Unit Under Test
- **File:** `example-telemetry.cpp`
- **Pattern:** Active Object Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Phase cost accumulation yields expected total
- **Given:** Four `Metric` entries with costs `{1, 1, 2, 1}`
- **When:** All costs are summed
- **Then:** `total == 5`

### TC-02: Telemetry variant label appears in output
- **Given:** Executed binary
- **When:** stdout is captured
- **Then:** Contains `"Active Object Pattern | Telemetry"`

### TC-03: Module name is correctly printed
- **Given:** Executed binary
- **When:** stdout is captured
- **Then:** Contains `"module=ActiveObject"`

### TC-04: Total value in output matches computed sum
- **Given:** Executed binary
- **When:** stdout is captured
- **Then:** Contains `"total=5"`

### TC-05: All four phases are present in the metrics array
- **Given:** `kMetrics` constexpr array
- **When:** Phase fields are inspected
- **Then:** Phases are `"capture"`, `"validate"`, `"process"`, `"report"` in order

### TC-06: Exit code is zero on successful run
- **Given:** Compiled binary
- **When:** Executed
- **Then:** Process returns `0`

## Edge Cases
- `"process"` phase has cost `2` while others have cost `1`; verify it is not accidentally treated as two separate entries
- `string_view` members reference string literals stored in read-only memory; no copies or mutations expected

## Expected Outputs / Assertions
- `total == 5`
- stdout line: `Active Object Pattern | Telemetry | total=5 | module=ActiveObject`
- Exit code `0`
