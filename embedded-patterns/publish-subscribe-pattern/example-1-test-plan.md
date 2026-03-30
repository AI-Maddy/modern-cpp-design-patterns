# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Publish-Subscribe Pattern (variant 1) with a four-phase `constexpr kMetrics` array: `capture` (message produced), `validate` (topic type check), `process` (subscriber dispatch, cost `2` reflecting fan-out overhead), and `report` (delivery acknowledged). The accumulated cost models the per-message overhead across the topic bus. The output is tagged `"Publish Subscribe Pattern | 1"` with the `TopicBus` module identifier.

### What to Test & How
- Cost total: assert `total == 5` from `{1,1,2,1}`.
- Variant label: capture stdout and verify it contains `"Publish Subscribe Pattern | 1"`.
- Module name: verify output contains `"module=TopicBus"`.
- Total field: verify output contains `"total=5"`.
- Array size: confirm `kMetrics` has exactly four entries.
- Exit code `0`.

### How the Test Cases Were Developed
TC-01 guards the arithmetic with `"process"` at cost `2` representing subscriber dispatch fan-out. TC-03 confirms `TopicBus` as the module — not `EventQueue` or another message-passing class. TC-02 distinguishes variant 1 from variant 2. The edge-case note that `"process"` cost `2` is intentional directly drives the explicit TC-01 assertion.

## Overview
Demonstrates the Publish-Subscribe Pattern (variant 1) by accumulating processing phase costs and printing a labeled total with the `TopicBus` module identifier.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Publish Subscribe Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total is five
- **Given:** Costs `{1, 1, 2, 1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Variant "1" in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Publish Subscribe Pattern | 1"`

### TC-03: Module is TopicBus
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=TopicBus"`

### TC-04: Printed total is 5
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: Four phases in kMetrics
- **Given:** Array
- **When:** Inspected
- **Then:** Four entries

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- `"process"` cost `2` is intentional

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Publish Subscribe Pattern | 1 | total=5 | module=TopicBus`
- Exit code `0`
