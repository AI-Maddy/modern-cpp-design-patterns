# Test Plan: example-telemetry.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Publish-Subscribe Pattern to telemetry data distribution. Sensor readings are published on the `TopicBus` and multiple subscribers (logger, controller, diagnostics) receive them. The four `Metric` phases model the per-publication pipeline: `capture` (telemetry value published), `validate` (value range check), `process` (subscriber dispatch to all receivers, cost `2`), and `report` (delivery completion). The output is labeled `"Publish Subscribe Pattern | Telemetry"`.

### What to Test & How
- Accumulated cost: assert `total == 5` from `{1,1,2,1}`.
- Telemetry label: capture stdout and verify it contains `"Publish Subscribe Pattern | Telemetry"`.
- Module name: verify output contains `"module=TopicBus"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four entries in `kMetrics` are correct.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Telemetry"` as a single-word label; the edge-case note confirms there are no space issues here, making this a simpler label assertion than multi-word examples. TC-01 guards the cost model; telemetry dispatch to multiple subscribers justifies `"process"` at cost `2`. TC-03 ensures `TopicBus` is the module identifier. TC-05 verifies all four entries are present since telemetry might tempt developers to add phases like `"transmit"`.

## Overview
Demonstrates the Publish-Subscribe Pattern applied to telemetry data distribution, where sensor readings are published and multiple subscribers (e.g., logger, controller) receive them. Accumulates phase costs and prints a labeled summary.

## Unit Under Test
- **File:** `example-telemetry.cpp`
- **Pattern:** Publish Subscribe Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Accumulated cost is five
- **Given:** Metrics `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Telemetry label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Publish Subscribe Pattern | Telemetry"`

### TC-03: Module is TopicBus
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=TopicBus"`

### TC-04: Total of 5 in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: All phases in kMetrics
- **Given:** Array
- **When:** Checked
- **Then:** Four entries with correct names

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- Telemetry bursts can saturate the topic bus; this example models steady-state cost only
- Label is single-word `"Telemetry"`; no space issues

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Publish Subscribe Pattern | Telemetry | total=5 | module=TopicBus`
- Exit code `0`
