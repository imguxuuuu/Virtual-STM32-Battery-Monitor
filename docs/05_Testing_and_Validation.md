# Testing and Validation

## Overview

The Virtual STM32 Battery Monitor was validated through a combination of firmware compilation, functional verification, peripheral testing, and runtime observation.

The objective of the testing process was to verify that each firmware module operates correctly both independently and as part of the complete embedded application.

Testing focused on firmware functionality rather than hardware performance.

---

# Test Environment

| Item | Description |
|------|-------------|
| Target MCU | STM32F103C8T6 |
| Core | ARM Cortex-M3 |
| IDE | STM32CubeIDE |
| Language | Embedded C |
| Framework | STM32 HAL |
| Compiler | GNU Arm Embedded Toolchain |
| Scheduler | TIM2 Interrupt |
| Debug Interface | UART |

---

# Validation Strategy

The firmware was validated using incremental module integration.

Instead of implementing the entire application at once, each module was developed, compiled, and verified before integrating it into the complete system.

This reduced debugging complexity and ensured software stability throughout development.

---

# Module Validation

## Battery Manager

### Objective

Verify firmware startup sequence.

### Expected Result

- Firmware initializes successfully.
- Startup banner is printed.
- Version information is displayed.

**Status:** ✅ PASS

---

## Scheduler

### Objective

Verify periodic execution using TIM2 interrupts.

### Expected Result

- TIM2 interrupt executes periodically.
- Scheduler flag is set.
- Scheduler_Run() executes once per timer event.

**Status:** ✅ PASS

---

## ADC Reader

### Objective

Verify ADC conversion and voltage calculation.

### Expected Result

- ADC conversion completes successfully.
- ADC value is read correctly.
- Battery voltage is calculated correctly.

**Status:** ✅ PASS

---

## Battery Algorithm

### Objective

Verify battery state classification.

### Expected Result

Battery voltage is correctly classified using configured battery thresholds.

**Status:** ✅ PASS

---

## State Machine

### Objective

Verify firmware decision logic.

### Expected Result

- Battery state updates correctly.
- State transitions occur as expected.
- Modules are coordinated correctly.

**Status:** ✅ PASS

---

## LED Manager

### Objective

Verify GPIO status indication.

### Expected Result

Correct LED is activated according to battery state.

**Status:** ✅ PASS

---

## Monitor

### Objective

Verify runtime diagnostic formatting.

### Expected Result

Battery information is formatted correctly before transmission.

**Status:** ✅ PASS

---

## Logger

### Objective

Verify UART transmission.

### Expected Result

Diagnostic messages are transmitted successfully through USART1.

**Status:** ✅ PASS

---

# Functional Test Cases

| Test ID | Test Description | Expected Result | Status |
|----------|------------------|-----------------|--------|
| TC-001 | Project builds successfully | No compilation errors | ✅ PASS |
| TC-002 | Firmware starts correctly | Startup banner displayed | ✅ PASS |
| TC-003 | TIM2 interrupt executes | Scheduler triggered | ✅ PASS |
| TC-004 | ADC conversion | Voltage acquired | ✅ PASS |
| TC-005 | Battery algorithm | Correct battery state | ✅ PASS |
| TC-006 | State machine | Correct module coordination | ✅ PASS |
| TC-007 | LED indication | Correct LED activated | ✅ PASS |
| TC-008 | UART diagnostics | Messages transmitted | ✅ PASS |

---

# Build Verification

The firmware was compiled using STM32CubeIDE.

Validation confirmed:

- Successful project compilation
- No linker errors
- No compiler errors
- No compiler warnings

> Insert build screenshot below.

![Build Output](../images/build/build_success.png)

---

# Runtime Verification

During runtime the firmware performs the following sequence.

1. Firmware initialization
2. Timer interrupt execution
3. ADC acquisition
4. Battery voltage calculation
5. Battery state evaluation
6. LED update
7. UART diagnostic output

The execution sequence was verified through UART output and debugger observation.

---

# Expected UART Output

Example runtime output:

```text
====================================
Virtual STM32 Battery Monitor
Firmware Version : 1.0.0
System Boot Successful
====================================

ADC:4095 Voltage:4200 mV State:FULL
ADC:3890 Voltage:3965 mV State:NORMAL
ADC:3420 Voltage:3475 mV State:LOW
ADC:3150 Voltage:3190 mV State:CRITICAL
```

> Insert UART screenshot below.

![UART Output](../images/uart/uart_terminal.png)

---

# Code Quality Verification

The firmware was reviewed against the following quality objectives.

| Objective | Result |
|-----------|--------|
| Modular Architecture | ✅ |
| Layered Design | ✅ |
| Hardware Abstraction | ✅ |
| Driver Separation | ✅ |
| Readable Code | ✅ |
| Single Responsibility Principle | ✅ |
| Configuration-Driven Design | ✅ |

---

# Known Limitations

Current Version (v1.0.0)

- Battery voltage is simulated through ADC input.
- Battery charging detection is not implemented.
- Hysteresis is not applied during state transitions.
- Single battery profile configuration.
- Bare-metal scheduler (no RTOS).

These limitations are intentional and provide opportunities for future development.

---

# Future Validation

Future versions may include:

- Unit testing
- Hardware-in-the-loop (HIL) testing
- Continuous Integration (CI)
- Static code analysis
- Memory usage analysis
- Execution time profiling
- Power consumption measurements

---

# Summary

Testing verified that all firmware modules operate correctly both independently and as an integrated embedded application.

The project successfully demonstrates professional embedded software development practices including incremental integration, modular verification, interrupt-driven execution, and runtime diagnostics.

The firmware is considered stable for **Version 1.0.0**.