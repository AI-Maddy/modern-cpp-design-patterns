# Test Plan: example-network-stack.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Zero-Copy Pattern to a network stack, where packet buffers are passed by pointer through stack layers — Ethernet, IP, TCP — without copying at each layer boundary. The four `Metric` phases model one packet's passage: `capture` (packet buffer pointer received from driver), `validate` (header integrity and checksum check), `process` (protocol layer processing with in-place header stripping, cost `2`), and `report` (payload pointer delivered to application). The output is labeled `"Zero Copy Pattern | Network Stack"`.

### What to Test & How
- Phase cost sum: assert `total == 5` from `{1,1,2,1}`.
- Network Stack label: capture stdout and verify it contains `"Zero Copy Pattern | Network Stack"` — two-word label with space must appear verbatim.
- Module name: verify output contains `"module=ZeroCopyPipe"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four phase names are present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks `"Network Stack"` verbatim with its space. The edge-case note about scatter-gather DMA and reference-counted buffers confirms `"process"` at cost `2` represents multi-layer protocol processing. TC-01 guards this cost model. TC-03 ensures `ZeroCopyPipe` is the module identifier and not a network-stack-specific class.

## Overview
Demonstrates the Zero-Copy Pattern applied to a network stack, where packet buffers are passed through stack layers without copying to minimize latency and CPU overhead. Accumulates phase costs and prints a labeled summary.

## Unit Under Test
- **File:** `example-network-stack.cpp`
- **Pattern:** Zero Copy Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total phase cost is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Accumulated
- **Then:** `total == 5`

### TC-02: Network Stack label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Zero Copy Pattern | Network Stack"`

### TC-03: Module is ZeroCopyPipe
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=ZeroCopyPipe"`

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
- `"Network Stack"` label has a space; verbatim match required
- Real zero-copy network stacks use scatter-gather DMA and reference-counted packet buffers; this example models only cost overhead

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Zero Copy Pattern | Network Stack | total=5 | module=ZeroCopyPipe`
- Exit code `0`
