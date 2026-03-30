# Test Plan: example-sensor-fusion.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Publish-Subscribe Pattern to sensor fusion, where multiple sensor topics (e.g., accelerometer, gyroscope) are published to the `TopicBus` and a fusion algorithm subscribes to all of them. The four `Metric` phases model the per-topic-publish pipeline: `capture` (sensor data published), `validate` (topic and data type check), `process` (subscriber fusion callback invoked, cost `2`), and `report` (fused result published on output topic). The output is labeled `"Publish Subscribe Pattern | Sensor Fusion"`.

### What to Test & How
- Phase cost accumulation: assert `total == 5` from `{1,1,2,1}`.
- Sensor Fusion label: capture stdout and verify it contains `"Publish Subscribe Pattern | Sensor Fusion"` — two-word label with space must be verbatim.
- Module name: verify output contains `"module=TopicBus"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four phase names are present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Sensor Fusion"` verbatim with its space. The edge-case note about synchronized timestamps confirms `"process"` at cost `2` represents the fusion computation. TC-01 guards this. TC-03 ensures `TopicBus` is the module identifier and not a fusion-specific class. TC-05 validates phase membership to catch the case where sensor-fusion-specific phases might have been added.

## Overview
Demonstrates the Publish-Subscribe Pattern applied to sensor fusion, where multiple sensor topics are subscribed to by a fusion algorithm. Accumulates phase costs and prints a labeled summary.

## Unit Under Test
- **File:** `example-sensor-fusion.cpp`
- **Pattern:** Publish Subscribe Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total phase cost is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Accumulated
- **Then:** `total == 5`

### TC-02: Sensor Fusion label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Publish Subscribe Pattern | Sensor Fusion"`

### TC-03: Module is TopicBus
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=TopicBus"`

### TC-04: Printed total is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: All phases present
- **Given:** `kMetrics`
- **When:** Checked
- **Then:** `"capture"`, `"validate"`, `"process"`, `"report"` present

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- `"Sensor Fusion"` label has a space; verbatim match required
- Multi-sensor fusion requires synchronized timestamps; this example models only cost overhead

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Publish Subscribe Pattern | Sensor Fusion | total=5 | module=TopicBus`
- Exit code `0`
