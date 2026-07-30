# Battery State Machine

## Overview

The Virtual STM32 Battery Monitor uses a **Finite State Machine (FSM)** to determine the battery condition based on measured battery voltage.

The FSM converts raw ADC measurements into meaningful battery states that can be used by the application to drive LEDs, generate UART diagnostics, and trigger future system actions.

Using a state machine improves software readability, simplifies future feature additions, and separates battery decision logic from hardware-specific code.

---

# State Machine Diagram

The battery state transitions are shown below.

> Insert the following diagram.

![Battery State Machine](../diagrams/04_State_Machine.svg)

---

# Battery States

The firmware currently supports four battery states.

| State | Description |
|--------|-------------|
| **FULL** | Battery is fully charged and operating normally. |
| **NORMAL** | Battery charge level is within the normal operating range. |
| **LOW** | Battery voltage is low and should be recharged soon. |
| **CRITICAL** | Battery voltage is critically low and immediate action is recommended. |

The firmware architecture also includes a reserved **CHARGING** state to support future charging detection logic.

---

# Battery Voltage Thresholds

The battery algorithm evaluates battery voltage using a configurable battery profile.

| Battery State | Voltage Threshold |
|----------------|------------------:|
| FULL | ≥ 4200 mV |
| NORMAL | ≥ 3700 mV |
| LOW | ≥ 3400 mV |
| CRITICAL | < 3400 mV |

Unlike hardcoded implementations, the firmware stores these thresholds inside a configurable **BatteryProfile_t** structure.

---

# Battery Profile

```c
typedef struct
{
    uint16_t fullVoltage;
    uint16_t normalVoltage;
    uint16_t lowVoltage;
    uint16_t criticalVoltage;

} BatteryProfile_t;
```

Example configuration:

```c
static const BatteryProfile_t batteryProfile =
{
    .fullVoltage     = 4200U,
    .normalVoltage   = 3700U,
    .lowVoltage      = 3400U,
    .criticalVoltage = 3200U
};
```

This design allows the battery algorithm to support different battery chemistries without modifying application logic.

---

# State Evaluation Process

Each scheduler cycle performs the following sequence.

```
ADC Measurement
       │
       ▼
Battery Voltage
       │
       ▼
Battery Algorithm
       │
       ▼
Battery State
       │
       ▼
State Machine
       │
       ├───────────────┐
       ▼               ▼
LED Manager      UART Monitor
```

---

# State Transition Logic

The battery algorithm evaluates battery voltage using descending threshold comparisons.

```
Battery Voltage
        │
        ▼
Voltage >= Full ?
        │
  Yes───┘
        ▼
      FULL

No
 │
 ▼
Voltage >= Normal ?
 │
 ▼
NORMAL

No
 │
 ▼
Voltage >= Low ?
 │
 ▼
LOW

No
 │
 ▼
CRITICAL
```

This approach minimizes comparison operations while maintaining clear and deterministic logic.

---

# Why a State Machine?

Using a finite state machine provides several advantages over directly using voltage values throughout the firmware.

## Separation of Concerns

The ADC driver measures voltage.

The battery algorithm evaluates voltage.

The state machine coordinates system behavior.

Each module has a single responsibility.

---

## Improved Readability

Application modules work with meaningful battery states instead of raw voltage values.

Example:

Instead of

```c
if (batteryVoltage < 3400)
```

the firmware uses

```c
if (currentState == BATTERY_STATE_LOW)
```

This improves code readability and maintainability.

---

## Scalability

Additional battery states can be added with minimal architectural changes.

Possible future states include:

- CHARGING
- OVERVOLTAGE
- UNDERVOLTAGE
- FAULT
- CALIBRATION
- SLEEP

---

## Hardware Independence

The state machine never accesses ADC hardware directly.

It operates only on battery voltage values supplied by the ADC Reader module.

This makes the state machine portable and easier to test.

---

# Integration with Firmware

The state machine is executed by the scheduler during every firmware cycle.

```
TIM2 Interrupt
       │
       ▼
Scheduler
       │
       ▼
StateMachine_Update()
       │
       ▼
BatteryAlgorithm_GetState()
       │
       ▼
LED Manager
       │
       ▼
Monitor
       │
       ▼
Logger
```

---

# Design Decisions

Several design decisions were intentionally made.

### Configurable Battery Profiles

Voltage thresholds are stored in a configuration structure rather than being hardcoded.

---

### Modular Design

Battery state evaluation is isolated inside the Battery Algorithm module.

---

### Layered Architecture

Application logic remains independent of STM32 hardware drivers.

---

### Production-Oriented Firmware

The state machine provides a scalable foundation suitable for future expansion into a complete Battery Management System (BMS).

---

# Summary

The finite state machine is the core decision-making component of the Virtual STM32 Battery Monitor.

By converting ADC measurements into well-defined battery states using configurable battery profiles, the firmware achieves a modular, scalable, and maintainable architecture suitable for embedded systems development.

This design reflects software engineering practices commonly used in automotive, industrial, and IoT firmware applications.