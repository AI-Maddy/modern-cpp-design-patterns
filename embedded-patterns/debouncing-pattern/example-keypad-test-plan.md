# Test Plan: example-keypad.cpp

## Pattern Analysis & Test Strategy

### What This Pattern Does
This example applies the Debouncing Pattern to keypad button inputs. The `kMetrics` phases model a keypad scan-and-debounce cycle: `capture` (matrix scan), `validate` (key-state comparison against last scan), `process` (debounce algorithm execution across multiple keys, cost `2` reflecting the matrix overhead), and `report` (key event emission). The `"Keypad"` label identifies this as a multi-key input scenario versus a single GPIO pin.

### What to Test & How
- Accumulated cost: assert `total == 5` from costs `{1,1,2,1}`.
- Keypad label: capture stdout and verify it contains `"Debouncing Pattern | Keypad"`.
- Module name: verify output contains `"module=DebounceFilter"`.
- Total in output: verify output contains `"total=5"`.
- Phase names: confirm `kMetrics` contains all four phase names.
- Exit code `0`.

### How the Test Cases Were Developed
TC-02 checks the `"Keypad"` domain label; mismatching with `"Gpio"` or `"Rotary Encoder"` would indicate the wrong example was compiled. The edge-case note explains that `"process"` cost `2` specifically represents keypad matrix scanning overhead, making TC-01 the primary regression guard against simplifying that cost. TC-03 ensures module identity is `DebounceFilter` and not inadvertently changed. TC-05/TC-06 provide completeness coverage for array integrity and process hygiene.

## Overview
Demonstrates the Debouncing Pattern applied to keypad button inputs, accumulating processing phase costs and printing a labeled summary for the keypad use case.

## Unit Under Test
- **File:** `example-keypad.cpp`
- **Pattern:** Debouncing Pattern
- **Key Types/Functions:** `Metric`, `main`

## Test Cases

### TC-01: Accumulated cost is five
- **Given:** Metrics `{capture=1, validate=1, process=2, report=1}`
- **When:** Summed
- **Then:** `total == 5`

### TC-02: Keypad variant label in output
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"Debouncing Pattern | Keypad"`

### TC-03: Module identifier is DebounceFilter
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"module=DebounceFilter"`

### TC-04: Total is printed correctly
- **Given:** Executed binary
- **When:** stdout captured
- **Then:** Contains `"total=5"`

### TC-05: All phase names present
- **Given:** `kMetrics`
- **When:** Phase strings inspected
- **Then:** `"capture"`, `"validate"`, `"process"`, `"report"` present

### TC-06: Exit code is zero
- **Given:** Compiled binary
- **When:** Executed
- **Then:** Returns `0`

## Edge Cases
- Keypad scanning typically involves matrix polling; the label implies a multi-key scenario not modeled in this example
- `"process"` cost `2` reflects higher debounce computation overhead for keypad matrix

## Expected Outputs / Assertions
- `total == 5`
- stdout: `Debouncing Pattern | Keypad | total=5 | module=DebounceFilter`
- Exit code `0`
