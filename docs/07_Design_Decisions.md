# Design Decisions

## Overview

The Virtual STM32 Battery Monitor was intentionally designed using software engineering principles commonly adopted in professional embedded systems development.

Rather than focusing solely on functionality, the project emphasizes maintainability, modularity, scalability, and code readability. Each architectural decision was made to demonstrate best practices that are applicable to automotive, industrial automation, medical devices, and IoT firmware.

---

# Layered Software Architecture

## Decision

The firmware is divided into four logical layers:

- Application Layer
- Service Layer
- Driver Layer
- Hardware Layer

## Why?

Separating software into layers prevents application logic from becoming tightly coupled to hardware peripherals.

This makes the firmware easier to maintain, extend, and reuse across different hardware platforms.

## Benefit

- Improved maintainability
- Better scalability
- Easier debugging
- Clear separation of responsibilities

---

# Modular Design

## Decision

Each software module performs one specific responsibility.

Examples include:

- Scheduler
- ADC Reader
- Battery Algorithm
- State Machine
- Logger
- Monitor
- LED Manager

## Why?

Small modules are easier to understand, test, and modify.

Changes in one module are less likely to affect other parts of the firmware.

## Benefit

- Reduced software coupling
- Improved readability
- Easier maintenance
- Better code reuse

---

# Hardware Abstraction

## Decision

Application modules never access STM32 peripherals directly.

Instead, dedicated driver modules encapsulate hardware interactions.

## Why?

Keeping hardware-specific code isolated allows application logic to remain portable and hardware-independent.

## Benefit

- Improved portability
- Cleaner application code
- Easier migration to different STM32 devices

---

# Interrupt-Driven Scheduling

## Decision

Firmware execution is controlled using a TIM2 hardware timer interrupt.

## Why?

Using hardware interrupts provides deterministic periodic execution without relying on blocking delays.

This approach is commonly used in real-time embedded systems.

## Benefit

- Non-blocking execution
- Consistent timing
- Better scalability
- Efficient CPU utilization

---

# Finite State Machine

## Decision

Battery condition is represented using a finite state machine.

## Why?

State machines convert raw measurements into meaningful system states that simplify application logic.

Instead of comparing voltages throughout the codebase, modules operate on well-defined battery states.

## Benefit

- Simplified logic
- Improved readability
- Easier feature expansion
- Cleaner decision-making

---

# Configuration-Driven Battery Profiles

## Decision

Battery voltage thresholds are stored in a `BatteryProfile_t` structure instead of being hardcoded.

## Why?

Separating configuration from logic allows the battery algorithm to support different battery chemistries without code changes.

## Benefit

- Increased flexibility
- Better scalability
- Easier maintenance
- Reusable algorithm

---

# UART Logging Service

## Decision

All diagnostic messages are routed through a dedicated Logger module.

## Why?

Centralizing UART communication avoids duplicate code and allows output mechanisms to be replaced or extended in the future.

## Benefit

- Consistent logging
- Reduced duplication
- Easier debugging
- Improved maintainability

---

# ADC Driver Abstraction

## Decision

The ADC Reader module returns processed battery measurements rather than raw ADC values alone.

## Why?

Higher-level modules should work with meaningful data instead of hardware-specific details.

The ADC Reader is responsible for converting raw ADC readings into battery voltage.

## Benefit

- Cleaner interfaces
- Reduced duplication
- Better abstraction

---

# LED Management

## Decision

LED control is isolated inside a dedicated LED Manager.

## Why?

The state machine should determine *what* should happen, while the LED Manager determines *how* it is displayed.

This separation keeps business logic independent of hardware control.

## Benefit

- Easier hardware modifications
- Improved readability
- Better modularity

---

# Single Responsibility Principle

## Decision

Each module has one primary responsibility.

Examples:

| Module | Responsibility |
|---------|----------------|
| Scheduler | Periodic execution |
| ADC Reader | Voltage acquisition |
| Battery Algorithm | Battery evaluation |
| State Machine | Application coordination |
| Monitor | Diagnostic formatting |
| Logger | UART communication |
| LED Manager | Status indication |

## Why?

Following the Single Responsibility Principle reduces complexity and simplifies debugging.

## Benefit

- Easier testing
- Cleaner code
- Better maintainability

---

# Bare-Metal Firmware

## Decision

The project uses a bare-metal architecture instead of an RTOS.

## Why?

The application is relatively small and does not require task scheduling, synchronization primitives, or inter-task communication.

A bare-metal implementation reduces complexity while clearly demonstrating embedded fundamentals.

## Benefit

- Simpler architecture
- Lower memory usage
- Easier understanding
- Strong demonstration of core embedded concepts

---

# Scalability Considerations

The architecture was intentionally designed to support future enhancements with minimal structural changes.

Possible extensions include:

- CAN communication
- Bluetooth Low Energy (BLE)
- EEPROM configuration storage
- LCD or OLED displays
- Multiple battery profiles
- Battery charging detection
- Data logging to external memory
- RTOS migration

---

# Summary

The architectural decisions in this project prioritize software quality over implementation speed.

By adopting modular design, layered architecture, hardware abstraction, interrupt-driven execution, and configuration-driven logic, the firmware demonstrates engineering practices commonly used in professional embedded software development.

These decisions make the project easier to understand, maintain, test, and extend while providing a strong foundation for future embedded applications.