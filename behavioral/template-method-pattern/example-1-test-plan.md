# Test Plan: example-1

## Pattern Analysis & Test Strategy

### What This Pattern Does
This Scenario 1 file demonstrates the Template Method pattern where `main()` defines a fixed three-step skeleton: (1) define the data (`constexpr std::array<Step, 4>`), (2) apply the algorithm (`std::accumulate` with the lambda hook), and (3) output the result (`std::cout`). The lambda is the "hook" step whose implementation can vary without changing the skeleton's structure — the template is the fixed sequence, and the algorithm step is the customisable element.

### What to Test & How
- Verify the complete template execution for `{1, 1, 2, 1}` produces total=5 — accumulate result comparison.
- Verify the three-step template skeleton: data-define → accumulate → print — confirm each step executes in order.
- Verify the lambda hook correctly aggregates each step cost — unit test: sum=3, Step{2} → result=5.
- Verify stdout contains "Template Method Pattern | Scenario 1 | total=5" — stdout capture.
- Verify the accumulate hook (step 2) processes exactly 4 elements — lambda called 4 times.
- Verify replacing the accumulate hook with a different algorithm (e.g., `std::max_element`) would give a different result type/value.

### How the Test Cases Were Developed
TC-01 exercises the complete three-step template from `main()`. TC-02 verifies the structural skeleton by confirming the template's fixed steps execute in the defined order. TC-03 isolates the lambda hook to test it independently. TC-04 checks the Scenario 1 label. TC-05 verifies step 2 of the template (the accumulate hook) processes all 4 elements. TC-06 demonstrates the hook's variability by comparing `std::accumulate` to `std::max_element` — different hooks produce different results from the same data, confirming step 2 is the variable component of the template.

## Overview
Demonstrates Scenario 1 of the Template Method pattern using a fixed array of `Step` structs whose `cost` fields are summed via `std::accumulate`, printing the total to stdout.

## Unit Under Test
- **File:** `example-1.cpp`
- **Pattern:** Template Method
- **Key Types/Functions:** `Step`, `std::accumulate`, `main`

## Test Cases

### TC-01: Correct total for the canonical four-step flow
- **Given:** A `constexpr std::array<Step, 4>` with costs `{1, 1, 2, 1}`
- **When:** `std::accumulate` is called with initial value 0
- **Then:** The computed total equals 5

### TC-02: The template for processing the flow is: iterate → accumulate → print
- **Given:** The main function structure
- **When:** It is executed
- **Then:** Steps follow the fixed template: (1) define data, (2) apply algorithm, (3) output result

### TC-03: Lambda correctly sums the cost field at each step of the template
- **Given:** Running sum=3 and `Step{2}`
- **When:** Lambda is applied
- **Then:** Returns 5

### TC-04: Printed output contains the Scenario 1 label and correct total
- **Given:** The program executes `main()`
- **When:** The program runs to completion
- **Then:** stdout contains `Template Method Pattern | Scenario 1 | total=5`

### TC-05: The accumulate step of the template processes exactly 4 elements
- **Given:** A four-element array
- **When:** Accumulate runs over `[begin, end)`
- **Then:** Lambda is called 4 times; all elements are included

### TC-06: Replacing the accumulate step with a different reduction gives a different result
- **Given:** Same array but using `std::max_element` instead
- **When:** The algorithm step of the template is varied
- **Then:** Result would be an iterator to cost=2, not 5, showing the step is variable

## Edge Cases
- An empty array causes the accumulate step to return 0 immediately
- Costs of 0 contribute nothing in the accumulate step
- Negative costs reduce the running total in the accumulate step

## Expected Outputs / Assertions
- `total == 5` for the canonical `{1, 1, 2, 1}` input
- stdout line: `Template Method Pattern | Scenario 1 | total=5\n`
- Program exits with return code 0
