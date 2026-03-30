# Test Plan: example-1.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Active Object Pattern (variant 1) using a `constexpr` array of `Metric` structs, each holding a `phase` name (`string_view`) and an integer `cost`. The `main` function iterates over `kMetrics` — four phases: `capture`, `validate`, `process`, `report` with costs `{1,1,2,1}` — accumulating a `total`, then prints a single labeled line identifying the pattern, variant, total, and module (`ActiveObject`).

### What to Test & How
- Accumulation arithmetic: assert that summing costs `{1,1,2,1}` yields `total == 5` — verifiable at compile time or via unit assertion.
- Output format completeness: capture stdout and confirm the single output line contains all four fields: pattern label `"Active Object Pattern | 1"`, `"total=5"`, and `"module=ActiveObject"`.
- Phase membership: inspect the `kMetrics` array to confirm all four phases (`capture`, `validate`, `process`, `report`) are present exactly once.
- Exit code: verify the process exits with code `0`.

### How the Test Cases Were Developed
TC-01 and TC-05 target the arithmetic and the array contents — the only runtime-variable aspects of the program. TC-02 through TC-04 decompose the single output line into its three independently verifiable substrings, making it easy to diagnose which field is wrong if a test fails. TC-06 guards against platform-specific abnormal termination. The `"process"` cost of `2` (vs `1` for others) was identified as the most likely source of an off-by-one error (`total=4` instead of `5`), driving the explicit total assertion in TC-01.

## Overview
Demonstrates the Active Object Pattern by accumulating the integer cost of four named processing phases (capture, validate, process, report) and printing the total alongside a module identifier.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Active Object Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Phase costs are accumulated correctly
- **Given:** The four `Metric` entries with costs `{1, 1, 2, 1}`
- **When:** Each cost is summed into `total`
- **Then:** `total` equals `5`

### TC-02: All phases are represented in the constexpr array
- **Given:** The `kMetrics` array
- **When:** Phase names are inspected
- **Then:** Phases `"capture"`, `"validate"`, `"process"`, and `"report"` are all present exactly once

### TC-03: Output tag identifies the correct pattern and variant
- **Given:** A compiled and executed binary
- **When:** Standard output is captured
- **Then:** Output contains `"Active Object Pattern | 1"`

### TC-04: Output includes correct module name
- **Given:** A compiled and executed binary
- **When:** Standard output is captured
- **Then:** Output contains `"module=ActiveObject"`

### TC-05: Output total matches arithmetic sum of costs
- **Given:** A compiled and executed binary
- **When:** Standard output is captured
- **Then:** Output contains `"total=5"`

### TC-06: No runtime errors or non-zero exit code
- **Given:** A compiled binary on a conforming C++17 platform
- **When:** The binary is executed
- **Then:** Process exits with code `0`

## Edge Cases
- The `kMetrics` array is `constexpr`; costs are compile-time constants, so the sum is deterministic across platforms
- Phase string_view members point to string literals; ensure no dangling references in extended-lifetime scenarios
- Any modification to cost values in the array must be reflected in the expected `total` assertion

## Expected Outputs / Assertions
- `total == 5`
- stdout line: `Active Object Pattern | 1 | total=5 | module=ActiveObject`
- Exit code `0`
