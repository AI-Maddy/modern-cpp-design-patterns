# Test Plan: example-display-refresh.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Double Buffering Pattern to display refresh, a canonical use case where the back buffer is rendered into while the front buffer is being scanned out, preventing frame tearing. The four `Metric` phases model a display frame cycle: `capture` (scene data write to back buffer), `validate` (pixel format check), `process` (rendering/compositing, cost `2`), and `report` (vsync-triggered swap to front buffer). The output is tagged `"Double Buffering Pattern | Display Refresh"`.

### What to Test & How
- Phase cost sum: assert `total == 5` from `{1,1,2,1}`.
- Domain label with space: capture stdout and verify it contains `"Double Buffering Pattern | Display Refresh"` — the two-word label with a space must appear verbatim.
- Module name: verify output contains `"module=DoubleBuffer"`.
- Total in output: verify output contains `"total=5"`.
- Phase count: confirm `kMetrics` has four entries.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 is the domain-specific differentiator: `"Display Refresh"` is a two-word label, and the space must be preserved verbatim for downstream log parsing. TC-01 guards the cost arithmetic against regressions. The edge-case note about frame-tearing prevention confirms that this use-case motivates using double buffering; while not testable in the cost-model example, it informs why the `"process"` phase (rendering) has the highest cost.

## Overview
Demonstrates the Double Buffering Pattern for display-refresh scenarios, accumulating costs of four processing phases and printing a labeled summary for the display refresh use case.

## Unit Under Test
- **File:** `example-display-refresh.cpp`
- **Pattern:** Double Buffering Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total phase cost is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Display Refresh label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Double Buffering Pattern | Display Refresh"`

### TC-03: Module is DoubleBuffer
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=DoubleBuffer"`

### TC-04: Correct total printed
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: All four phases in metrics array
- **Given:** `kMetrics`
- **When:** Phases checked
- **Then:** Four phases present

### TC-06: Exit code zero
- **Given:** Compiled binary
- **When:** Run
- **Then:** `0`

## Edge Cases
- Multi-word label `"Display Refresh"` must appear verbatim including the space
- Frame-tearing prevention is the real-world motivation; not modeled beyond label

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Double Buffering Pattern | Display Refresh | total=5 | module=DoubleBuffer`
- Exit code `0`
