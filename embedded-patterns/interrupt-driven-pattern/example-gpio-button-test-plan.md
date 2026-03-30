# Test Plan: example-gpio-button.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Interrupt Driven Pattern to a GPIO-connected button with edge-triggered interrupts. Each button press generates an interrupt on the rising or falling edge; the interrupt handler runs the four-phase pipeline: `capture` (GPIO pin state read in ISR), `validate` (edge direction check), `process` (application-level event generation, cost `2`), and `report` (button event posted). The output is labeled `"Interrupt Driven Pattern | Gpio Button"` with the `InterruptChannel` module.

### What to Test & How
- Phase cost total: assert `total == 5` from `{1,1,2,1}`.
- GPIO Button label: capture stdout and verify it contains `"Interrupt Driven Pattern | Gpio Button"` — two-word label with space must be verbatim.
- Module name: verify output contains `"module=InterruptChannel"`.
- Total in output: verify output contains `"total=5"`.
- Phase membership: confirm all four phase names are present.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks the two-word label `"Gpio Button"` verbatim; `"GPIO Button"` or `"GpioButton"` would fail. The edge-case note about button bouncing confirms that debounce is a separate concern from this interrupt-path example — meaning the `"capture"` cost of `1` intentionally does not include debounce overhead. TC-01 guards the cost model. TC-03 ensures `InterruptChannel` is the module identifier.

## Overview
Demonstrates the Interrupt Driven Pattern applied to a GPIO-connected button with edge-triggered interrupts, accumulating processing phase costs and printing a labeled summary for the GPIO button use case.

## Unit Under Test
- **File:** `example-gpio-button.cpp`
- **Pattern:** Interrupt Driven Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Total phase cost is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: GPIO Button label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Interrupt Driven Pattern | Gpio Button"`

### TC-03: Module is InterruptChannel
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=InterruptChannel"`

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
- Button bouncing would normally be filtered with a debounce stage; this example focuses on the interrupt path cost
- `"Gpio Button"` label has a space; verbatim match required

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Interrupt Driven Pattern | Gpio Button | total=5 | module=InterruptChannel`
- Exit code `0`
