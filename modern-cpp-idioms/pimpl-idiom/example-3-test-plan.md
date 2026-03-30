# Test Plan: example-3

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 3 of the Pimpl idiom context by accumulating four `Step::cost` values from a `constexpr` array and printing the result with a `"Scenario 3"` label. The lambda's empty capture list `[]` ensures it has no external dependencies, and the output format uses `|` separators with precise spacing — both properties relevant to the Pimpl pattern's goal of clean, predictable external interfaces.

### What to Test & How
- Assert `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Pimpl Idiom | Scenario 3 | total=5"` (stdout capture).
- Verify the lambda is stateless with an empty capture list: it is callable repeatedly with no side effects.
- Confirm the `constexpr` array can be constant-folded: the entire accumulation may be optimised to the compile-time value `5`.
- Verify the output format includes the exact `|` separators: `"Pimpl Idiom | Scenario 3 | total=5"` (format check).

### How the Test Cases Were Developed
TC-01 is the canonical correctness case. TC-02 validates the Scenario 3 label. TC-03 tests lambda statelessness. TC-04 confirms compile-time constant-folding eligibility from the `constexpr` qualifier. TC-05 checks the absence of command-line arguments (no `argc`/`argv` handling). TC-06 verifies the exact pipe-separator format to catch label formatting regressions.

## Overview
Demonstrates Scenario 3 of the Pimpl idiom with the Step-accumulation pipeline, printing a Scenario-3-labeled total to stdout.

## Unit Under Test
- **File:** `example-3.cpp`
- **Pattern:** Pimpl Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Accumulation gives total=5
- **Given:** `{Step{1}, Step{1}, Step{2}, Step{1}}`
- **When:** Accumulated from `0`
- **Then:** `total == 5`

### TC-02: Scenario 3 label in output
- **Given:** Normal execution
- **When:** Output printed
- **Then:** stdout is `"Pimpl Idiom | Scenario 3 | total=5\n"`

### TC-03: Stateless lambda used as binary op
- **Given:** `[]` capture with no external dependencies
- **When:** Passed to `std::accumulate`
- **Then:** Callable repeatedly without side effects

### TC-04: `constexpr` array is evaluated at compile time
- **Given:** `constexpr std::array<Step, 4> flow`
- **When:** Compiler processes the file
- **Then:** Array data embedded in binary; no runtime initialisation needed

### TC-05: Program requires no command-line arguments
- **Given:** `int main()` with no parameters
- **When:** Executed with no args
- **Then:** Behaves correctly

### TC-06: Output format uses `|` separators between fields
- **Given:** Format string `"Pimpl Idiom | Scenario 3 | total="`
- **When:** Output compared to expected
- **Then:** Exact match including spaces around `|` and `=` suffix

## Edge Cases
- Negative cost replaces `Step{1}`: total may drop to `4` or lower
- Cost `100` replaces `Step{2}`: total becomes `103`
- `flow` with duplicate Step objects: allowed; same cost counted twice
- Mixed zero and non-zero costs: non-zero elements dominate

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Pimpl Idiom | Scenario 3 | total=5\n"`
- `main` returns `0`
