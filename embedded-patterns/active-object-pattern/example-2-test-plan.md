# Test Plan: example-2.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example demonstrates the Active Object Pattern (variant 2) using the same `Metric`/`kMetrics` structure as variant 1 — four phases with costs `{1,1,2,1}` — but prints the variant label `"2"` instead of `"1"`. The only behavioral difference from example-1 is the variant discriminator embedded in the output line, making this a label-variant test of the same accumulation pattern.

### What to Test & How
- Accumulation result: assert `total == 5` after iterating all four `Metric` costs.
- Output label discrimination: capture stdout and verify it contains `"Active Object Pattern | 2"` (not `"| 1"`), confirming the variant label is correct.
- Module name: verify output contains `"module=ActiveObject"`.
- Total in output: verify output contains `"total=5"`.
- Array integrity: confirm `kMetrics` has exactly four entries.
- Exit code `0`.

### How the Test Cases Were Developed
The test cases for variant 2 are structurally isomorphic to variant 1 (TC-01 through TC-06) because the code paths are identical — the only change is the variant label constant. TC-03 is the critical differentiating case: it checks that the `| 2 |` label is emitted and not `| 1 |`, catching a copy-paste error where variant 1 code is accidentally used. The shared cost structure means any arithmetic regression would produce the same off-by-one (`total=4`) visible in TC-01 and TC-05.

## Overview
Demonstrates the Active Object Pattern (variant 2) by accumulating the integer cost of four named processing phases and printing the total with a pattern/variant/module label.

## Unit Under Test
- **File:** `example-2.cpp`
- **Pattern:** Active Object Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Phase costs sum to the correct total
- **Given:** Costs `{capture=1, validate=1, process=2, report=1}`
- **When:** Accumulated into `total`
- **Then:** `total == 5`

### TC-02: All four phases are present in kMetrics
- **Given:** The compile-time `kMetrics` array
- **When:** Each `Metric::phase` is checked
- **Then:** Contains exactly `"capture"`, `"validate"`, `"process"`, `"report"`

### TC-03: Output tag identifies variant 2
- **Given:** Executed binary
- **When:** stdout is captured
- **Then:** Contains `"Active Object Pattern | 2"`

### TC-04: Output includes module label
- **Given:** Executed binary
- **When:** stdout is captured
- **Then:** Contains `"module=ActiveObject"`

### TC-05: Output total is correct
- **Given:** Executed binary
- **When:** stdout is captured
- **Then:** Contains `"total=5"`

### TC-06: Program exits cleanly
- **Given:** Any conforming C++17 platform
- **When:** Binary runs to completion
- **Then:** Exit code is `0`

## Edge Cases
- Costs are constexpr integers; behavior is entirely deterministic
- Output format distinguishes this variant from example-1 only by the `| 2 |` label
- No dynamic allocation; no initialization order issues

## Expected Outputs / Assertions
- `total == 5`
- stdout line: `Active Object Pattern | 2 | total=5 | module=ActiveObject`
- Exit code `0`
