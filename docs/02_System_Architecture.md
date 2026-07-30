# System Architecture

## Overview

The Virtual STM32 Battery Monitor is designed using a layered embedded firmware architecture to improve modularity, maintainability, and scalability.

Instead of implementing all functionality inside the `main()` function, the firmware is divided into multiple software layers, each with clearly defined responsibilities.

This design approach closely resembles software architectures commonly used in automotive, industrial automation, and embedded product development.

---

# Architecture Diagram

![Software Architecture](../diagrams/01_Software_Architecture.svg)

---

# Layered Architecture

The firmware consists of four logical software layers.

```
Application Layer
        │
        ▼
Service Layer
        │
        ▼
Driver Layer
        │
        ▼
Hardware Layer
```

Each layer communicates only with adjacent layers, reducing software coupling and improving maintainability.

---

# Application Layer

The Application Layer contains the core business logic of the firmware.

It is responsible for scheduling firmware execution, processing battery measurements, evaluating battery conditions, and coordinating communication between software modules.

## Modules

### Battery Manager

Responsible for firmware initialization and system startup.

Responsibilities

- Firmware startup
- System initialization
- Boot information
- Firmware version reporting

---

### Scheduler

Provides periodic firmware execution using the TIM2 hardware timer interrupt.

Responsibilities

- Periodic task execution
- Scheduler flag handling
- Calling the application state machine

---

### State Machine

Acts as the central controller of the firmware.

Responsibilities

- Request battery measurements
- Evaluate battery state
- Coordinate firmware modules
- Trigger LED updates
- Trigger UART monitoring

---

### Battery Algorithm

Implements the battery state evaluation logic.

Responsibilities

- Voltage classification
- Battery profile processing
- Battery state determination
- Threshold comparison

Unlike many educational examples, voltage thresholds are not hardcoded inside the algorithm. Instead, the algorithm receives a configurable battery profile, making the implementation reusable for different battery chemistries.

---

# Service Layer

The Service Layer provides reusable software services independent of hardware implementation.

## Monitor

Responsible for formatting runtime diagnostic information.

Responsibilities

- Prepare diagnostic messages
- Display battery measurements
- Display battery state information

---

## Logger

Provides a common UART logging interface.

Responsibilities

- UART message transmission
- Debug output
- Firmware diagnostics

Separating the logger from the monitor allows different output mechanisms to be implemented without modifying application logic.

---

# Driver Layer

The Driver Layer provides hardware abstraction.

Application modules never access STM32 peripherals directly.

Instead, they communicate through reusable driver modules.

## ADC Reader

Responsibilities

- ADC conversion
- Voltage calculation
- Measurement structure generation

---

## LED Manager

Responsibilities

- Battery status indication
- GPIO control
- LED state updates

---

## STM32 HAL Drivers

Responsibilities

- ADC
- GPIO
- USART
- TIM2
- CMSIS

The HAL layer provides standardized peripheral access while hiding low-level register operations.

---

# Hardware Layer

The Hardware Layer represents the physical microcontroller and onboard peripherals.

## Target Platform

Microcontroller

STM32F103C8T6

Core

ARM Cortex-M3

Peripherals Used

- ADC
- GPIO
- USART1
- TIM2

---

# Module Communication

The firmware follows a top-down execution model.

```
Scheduler
      │
      ▼
State Machine
      │
      ▼
Battery Algorithm
      │
      ▼
Battery State
      │
 ┌────┴──────────┐
 ▼               ▼
LED Manager   Monitor
                    │
                    ▼
                 Logger
                    │
                    ▼
              UART Terminal
```

Each module performs a single responsibility and communicates through clearly defined interfaces.

---

# Design Principles

The firmware architecture was developed according to several software engineering principles.

## Separation of Concerns

Each software module performs one clearly defined responsibility.

---

## Modular Design

Every module can be modified independently without affecting unrelated firmware components.

---

## Hardware Abstraction

Application logic remains independent of STM32 peripheral implementation.

---

## Configuration-Driven Design

Battery voltage thresholds are stored in a battery profile instead of being hardcoded inside the battery algorithm.

---

## Scalability

Additional modules such as CAN communication, BLE, EEPROM storage, or LCD interfaces can be integrated with minimal architectural changes.

---

# Benefits

The selected architecture provides several advantages.

- Improved readability
- Easier debugging
- Reduced module coupling
- Better maintainability
- Simplified unit testing
- Improved scalability
- Professional firmware organization
- Reusable software components

---

# Summary

The Virtual STM32 Battery Monitor demonstrates a production-style embedded firmware architecture rather than a traditional monolithic STM32 application.

By separating application logic, services, drivers, and hardware access into independent layers, the firmware becomes easier to maintain, extend, and reuse for future embedded applications.

This architectural approach closely reflects software development practices used in automotive, industrial automation, medical electronics, and IoT firmware projects.