# Firmware Design

## Overview

The firmware is organized as a collection of independent software modules, each implementing a single well-defined responsibility.

This modular organization improves readability, maintainability, scalability, and software reuse while reducing coupling between hardware drivers and application logic.

Each module exposes a minimal public interface through its header file (`.h`) while hiding implementation details inside its corresponding source file (`.c`).

---

# Firmware Organization

```
Application
│
├── Battery Manager
├── Scheduler
├── State Machine
└── Battery Algorithm

Services
│
├── Monitor
└── Logger

Drivers
│
├── ADC Reader
└── LED Manager

STM32 HAL
│
├── ADC
├── GPIO
├── UART
└── TIM2
```

---

# Firmware Modules

---

## Battery Manager

### Purpose

Initializes the battery monitoring firmware and displays system startup information.

### Responsibilities

- Firmware startup
- Boot information
- Version information
- System initialization

### Public Interface

```c
void BatteryManager_Init(void);
```

---

## Scheduler

### Purpose

Provides periodic firmware execution using the TIM2 hardware timer.

The scheduler executes application tasks at fixed intervals without blocking the processor.

### Responsibilities

- Periodic execution
- Scheduler timing
- Calling the State Machine

### Public Interface

```c
void Scheduler_Run(void);
```

---

## State Machine

### Purpose

Acts as the central controller of the firmware.

Every scheduler cycle passes through the state machine.

### Responsibilities

- Request battery measurement
- Evaluate battery condition
- Update LEDs
- Trigger monitoring
- Manage state transitions

### Public Interface

```c
void StateMachine_Update(void);

const char *BatteryStateToString(
    BatteryState_t state);
```

---

## Battery Algorithm

### Purpose

Converts battery voltage into logical battery states.

The algorithm is completely independent of STM32 peripherals.

### Responsibilities

- Compare voltage thresholds
- Evaluate battery condition
- Support configurable battery profiles

### Public Interface

```c
BatteryState_t BatteryAlgorithm_GetState(
    uint16_t batteryVoltage,
    const BatteryProfile_t *profile);
```

---

## ADC Reader

### Purpose

Provides hardware abstraction for ADC acquisition.

Application modules never interact with the STM32 ADC directly.

### Responsibilities

- ADC conversion
- Voltage calculation
- Measurement generation

### Public Interface

```c
BatteryMeasurement_t
ADCReader_GetMeasurement(void);
```

---

## LED Manager

### Purpose

Provides visual battery status indication.

### Responsibilities

- LED control
- GPIO updates
- Critical battery indication

### Public Interface

```c
void LEDManager_Update(
    BatteryState_t state);
```

---

## Monitor

### Purpose

Formats runtime battery information before sending it to the logger.

### Responsibilities

- Prepare UART messages
- Display battery measurements
- Display battery state

### Public Interface

```c
void Monitor_Print(
    uint32_t adcValue,
    uint16_t batteryVoltage,
    BatteryState_t state);
```

---

## Logger

### Purpose

Provides a reusable UART logging interface.

Instead of calling HAL UART functions throughout the firmware, all diagnostic messages are routed through the logger.

### Responsibilities

- UART transmission
- Firmware diagnostics
- Debug output

### Public Interface

```c
void Logger_Print(
    const char *message);
```

---

# Module Relationships

```
Battery Manager
        │
        ▼
 Scheduler
        │
        ▼
 State Machine
        │
 ┌──────┼──────────────┐
 ▼      ▼              ▼
ADC   Algorithm     LED Manager
 │        │
 └────┬───┘
      ▼
 Battery State
      │
      ▼
 Monitor
      │
      ▼
 Logger
      │
      ▼
 UART
```

---

# Execution Sequence

Each scheduler cycle executes the following sequence.

1. Scheduler is triggered by TIM2 interrupt.
2. State Machine requests an ADC measurement.
3. ADC Reader performs ADC conversion.
4. Battery Algorithm evaluates battery voltage.
5. Battery state is updated.
6. LED Manager updates GPIO outputs.
7. Monitor formats diagnostic information.
8. Logger transmits data over UART.

---

# Design Decisions

Several architectural decisions were intentionally made during development.

## Layered Architecture

Application logic is isolated from hardware-specific implementation.

---

## Hardware Abstraction

Peripheral access is encapsulated inside dedicated driver modules.

---

## Configuration-Driven Battery Profiles

Battery thresholds are stored inside a configurable battery profile instead of being hardcoded.

This allows the same algorithm to support different battery chemistries without code modification.

---

## Interrupt-Driven Scheduling

Periodic execution is performed using TIM2 interrupts rather than blocking delays.

This improves scalability and better reflects production embedded firmware.

---

## Single Responsibility Principle

Every firmware module performs exactly one primary responsibility.

This improves maintainability and simplifies debugging.

---

# Source Code Statistics

| Module | Responsibility |
|---------|----------------|
| Battery Manager | Startup |
| Scheduler | Periodic execution |
| State Machine | Firmware control |
| Battery Algorithm | Battery evaluation |
| ADC Reader | ADC acquisition |
| LED Manager | Status indication |
| Monitor | Diagnostic formatting |
| Logger | UART output |

---

# Summary

The firmware has been intentionally organized into small, reusable modules following modern embedded software engineering practices.

This modular organization improves readability, reduces software coupling, and provides a scalable foundation for future enhancements such as CAN communication, BLE connectivity, RTOS integration, EEPROM configuration, or additional sensor interfaces.