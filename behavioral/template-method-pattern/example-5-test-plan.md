# Test Plan: example-5

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 5 file is the final Template Method pattern demonstration and confirms that the three-step skeleton always produces exactly one newline-terminated output line — the print step (step 3) of the template is the fixed output contract, and no path exists through the template that would skip or duplicate the print step, making the output format unconditional.

### What to Test & How
- Verify the Scenario 5 template execution of `{1, 1, 2, 1}` produces total=5 — accumulate result comparison.
- Verify the Scenario 5 label appears in stdout — exact string check.
- Verify the final scenario confirms the template is the last in the series — all five scenarios are consistent.
- Verify stdout contains "Template Method Pattern | Scenario 5 | total=5" — stdout capture.
- Verify the print step always produces exactly one `\n`-terminated line — no extra blank lines or trailing characters.
- Verify the template's fixed output format holds for any total value — the format string is `<Pattern> | <Scenario> | total=<N>`.

### How the Test Cases Were Developed
TC-01 is the canonical template result for the final scenario. TC-02 checks the Scenario 5 label. TC-03 confirms this is the terminal scenario in the five-scenario Template Method series. TC-04 validates the complete output format. TC-05 checks the exact line-count of stdout — the Template Method's print step is unconditional and produces exactly one line; verifying this confirms no conditional branching in step 3 was accidentally introduced. TC-06 confirms the format-string contract holds for any total value, not just 5 — the template skeleton's output format is stable across different data inputs.

## Overview
Demonstrates Scenario 5 of the Template Method pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-5.cpp`
- **Pattern:** Template Method
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: Output label is "Scenario 5"
- **Given:** The program runs
- **When:** stdout is captured
- **Then:** The line contains "Scenario 5"

### TC-03: Example-5 is the last in the template-method series
- **Given:** Five example files exist for the template-method pattern
- **When:** All are run
- **Then:** Example-5 produces the same total as 1-4; only the label differs

### TC-04: Printed output contains the Scenario 5 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Template Method Pattern | Scenario 5 | total=5`

### TC-05: The template method skeleton always ends with a single newline-terminated output line
- **Given:** `std::cout << "..." << total << "\n"`
- **When:** The program runs
- **Then:** Exactly one `\n` is printed; no extra blank lines appear

### TC-06: The template guarantees the same output structure regardless of total value
- **Given:** The same cout format string with different total values
- **When:** Different flow arrays are used (hypothetically)
- **Then:** The output format is always `<Pattern> | <Scenario> | total=<N>` followed by newline

## Edge Cases
- A total of 0 is a valid result; the template still prints correctly
- A negative total is printable and correct
- The fixed template skeleton means no code path exists where output is skipped

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Template Method Pattern | Scenario 5 | total=5\n`
- Program exits with return code 0
