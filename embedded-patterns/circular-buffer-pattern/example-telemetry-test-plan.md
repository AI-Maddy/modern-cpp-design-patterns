# Test Plan: example-telemetry.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Circular Buffer Pattern to a telemetry data pipeline. The four `Metric` phases represent the stages for buffering telemetry samples: `capture` (sensor sample into ring), `validate` (sample plausibility), `process` (compression/encoding, cost `2`), and `report` (downstream transmission). The `constexpr` `kMetrics` array makes the cost model compile-time deterministic, and the output line identifies this as the `"Telemetry"` variant of the `RingBuffer` module.

### What to Test & How
- Accumulation: assert `total == 5` from costs `{1,1,2,1}`.
- Telemetry label: capture stdout and verify it contains `"Circular Buffer Pattern | Telemetry"`.
- Module field: verify output contains `"module=RingBuffer"`.
- Total field: verify output contains `"total=5"`.
- Phase names: confirm all four names are present in `kMetrics`.
- Exit code `0`.

### How the Test Cases Were Developed
TC-01 targets arithmetic correctness; the immutability of `constexpr` costs means this is a deterministic property across any platform. TC-02 checks the domain label — the key differentiator between this file and other circular-buffer examples. TC-03 ensures the module name has not been inadvertently changed to a different pattern's class. The edge-case note about burst data motivates keeping TC-01 focused on steady-state cost: variable-rate behavior is outside scope for this example.

## Overview
Demonstrates the Circular Buffer Pattern in a telemetry data pipeline context, summing the costs of four processing phases and printing a labeled summary.

## Unit Under Test
- **File:** `example-telemetry.cpp`
- **Pattern:** Circular Buffer Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Phase costs sum to five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Telemetry variant label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Circular Buffer Pattern | Telemetry"`

### TC-03: Module label is RingBuffer
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=RingBuffer"`

### TC-04: Printed total matches expected value
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: All phase names present
- **Given:** `kMetrics` constexpr array
- **When:** Phase names checked
- **Then:** `"capture"`, `"validate"`, `"process"`, `"report"` present

### TC-06: Binary exits with code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** Exit code `0`

## Edge Cases
- Telemetry pipelines often deal with burst data; this example models steady-state cost only
- All metrics are immutable (`constexpr`); no mutation test applies to this example

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Circular Buffer Pattern | Telemetry | total=5 | module=RingBuffer`
- Exit code `0`
