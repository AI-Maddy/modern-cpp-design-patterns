# Test Plan: example-5

## Pattern Analysis & Test Strategy

### What This Pattern Does
This file demonstrates Scenario 5 of the CRTP idiom context — the final entry in the five-scenario family — by accumulating `Step::cost` values from a `constexpr std::array<Step, 4>` using `std::accumulate` and a `const Step&`-parameterised lambda. The `"Scenario 5"` label in stdout distinguishes this file from its siblings, while the logic is structurally identical to Scenarios 1–4.

### What to Test & How
- Assert `total == 5` for `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial value `0` (in-process value check).
- Capture stdout and assert the exact string `"Curiously Recurring Template Pattern Idiom | Scenario 5 | total=5"` (stdout capture).
- Verify the `constexpr` array is evaluated at compile time: the binary should embed the data in `.rodata` rather than initialising it at runtime.
- Confirm the lambda's `const Step&` parameter avoids copying `Step` during accumulation (parameter type check via code inspection).
- Test that replacing `Step{2}` with `Step{-2}` changes `total` to `1`, confirming the sensitivity of the single non-unit cost element.

### How the Test Cases Were Developed
TC-01 is the primary correctness case for the fixed data. TC-02 validates the Scenario 5 label. TC-03 confirms compile-time data embedding to verify the `constexpr` guarantee. TC-04 checks the absence of unnecessary `Step` copies inside the lambda, which is relevant to efficiency. TC-05 and TC-06 probe the `const int total` single-assignment property and the cross-scenario consistency claim that all five scenarios behave identically modulo their labels.

## Overview
Demonstrates Scenario 5 of the CRTP idiom using the same `Step`-accumulation pattern, printing a Scenario-5-labeled total to stdout.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Curiously Recurring Template Pattern (CRTP) Idiom
- **Key Types/Functions:** `Step`, `std::accumulate`, lambda accumulator

## Test Cases

### TC-01: Standard accumulation yields total=5
- **Given:** `{Step{1}, Step{1}, Step{2}, Step{1}}` with initial accumulator `0`
- **When:** `std::accumulate` runs
- **Then:** `total == 5`

### TC-02: Scenario 5 label is printed
- **Given:** Program completes
- **When:** cout line executes
- **Then:** stdout is `"Curiously Recurring Template Pattern Idiom | Scenario 5 | total=5\n"`

### TC-03: The `flow` array is constexpr and evaluated at compile time
- **Given:** `constexpr std::array<Step, 4> flow{...}`
- **When:** Compiled with `-O0` or higher
- **Then:** No runtime initialisation of the array; values are baked into the binary

### TC-04: Lambda parameter `s` is passed by const reference — no copy of Step
- **Given:** Lambda signature `[](int sum, const Step& s)`
- **When:** Invoked during accumulation
- **Then:** `Step` is not copied; only `cost` is read via reference

### TC-05: Return value of `main` is always 0
- **Given:** No exceptional paths in the code
- **When:** Program runs normally
- **Then:** `return 0` executed; OS receives exit code `0`

### TC-06: The `total` variable is used only in the output statement
- **Given:** `const int total` computed and then streamed
- **When:** Code analysed for dead stores or unused variables
- **Then:** No dead-store warning; `total` is used exactly once after initialisation

## Edge Cases
- Change cost of `Step{2}` to `Step{-2}`: total becomes `1`
- All steps `Step{0}`: total is `0`
- Running the binary from a different locale: numeric output `5` is unaffected
- Redirecting stdout to `/dev/null`: program still exits `0`

## Expected Outputs / Assertions
- `total == 5`
- stdout: `"Curiously Recurring Template Pattern Idiom | Scenario 5 | total=5\n"`
- `main` returns `0`
