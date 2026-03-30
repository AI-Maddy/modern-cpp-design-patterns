# Test Plan: example-event-router.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Publish-Subscribe Pattern with an event router, where the `TopicBus` dispatches published events to dynamically registered subscribers per topic. The four `Metric` phases model routing overhead: `capture` (event published to router), `validate` (topic routing table lookup), `process` (subscriber callbacks invoked, cost `2` reflecting fan-out), and `report` (routing completion acknowledged). The output is labeled `"Publish Subscribe Pattern | Event Router"`.

### What to Test & How
- Phase cost sum: assert `total == 5` from `{1,1,2,1}`.
- Event Router label: capture stdout and verify it contains `"Publish Subscribe Pattern | Event Router"` — two-word label with space must be verbatim.
- Module name: verify output contains `"module=TopicBus"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four phase names are present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Event Router"` with its space verbatim. The edge-case note about a real event router maintaining a subscriber list per topic confirms `"process"` at cost `2` represents callback dispatch across potentially multiple subscribers. TC-01 guards this arithmetic. TC-03 ensures `TopicBus` is the module identifier rather than a router-specific class name.

## Overview
Demonstrates the Publish-Subscribe Pattern with an event router, where the topic bus routes published events to registered subscribers. Accumulates phase costs and prints a labeled summary.

## Unit Under Test
- **File:** `example-event-router.cpp`
- **Pattern:** Publish Subscribe Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Phase cost sum is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Event Router label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Publish Subscribe Pattern | Event Router"`

### TC-03: Module is TopicBus
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=TopicBus"`

### TC-04: Total printed is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: All four phases present
- **Given:** `kMetrics`
- **When:** Phase names checked
- **Then:** `"capture"`, `"validate"`, `"process"`, `"report"` present

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- `"Event Router"` label has a space; must match verbatim
- A real event router maintains a subscriber list per topic; this example models cost overhead only

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Publish Subscribe Pattern | Event Router | total=5 | module=TopicBus`
- Exit code `0`
