# Future Improvements

## Overview

Version 1.0 of the Virtual STM32 Battery Monitor demonstrates a complete, modular embedded firmware architecture suitable for educational and portfolio purposes.

The software architecture was intentionally designed with scalability in mind, allowing additional features to be integrated with minimal structural changes.

The following enhancements represent logical next steps for extending the project toward a production-ready embedded battery monitoring system.

---

# Battery Monitoring Enhancements

## Battery Charging Detection

### Description

Detect when the battery is actively charging and introduce a dedicated `CHARGING` state.

### Benefits

- More accurate battery status
- Improved user feedback
- Better state management

---

## Battery Percentage Estimation

### Description

Estimate the battery's state of charge (SoC) as a percentage based on voltage.

Example:

```text
Voltage: 3.95 V
Battery Level: 82%
```

### Benefits

- User-friendly output
- Improved monitoring
- Common feature in battery-powered devices

---

## Battery Health Estimation

### Description

Estimate long-term battery health by monitoring voltage behavior over time.

Possible metrics include:

- Capacity degradation
- Charge efficiency
- Voltage stability

### Benefits

- Predictive maintenance
- Improved diagnostics

---

# Firmware Enhancements

## State Transition Hysteresis

### Description

Introduce hysteresis around battery voltage thresholds.

This prevents rapid oscillation between adjacent battery states when the measured voltage fluctuates near a threshold.

### Benefits

- Stable state transitions
- Reduced LED flicker
- Improved robustness

---

## Event Management System

### Description

Introduce an event-based communication mechanism between software modules.

Instead of directly calling service modules, the state machine could publish events that other modules subscribe to.

### Benefits

- Reduced module coupling
- Improved scalability
- Easier feature expansion

---

## Configuration Storage

### Description

Store battery profile parameters in non-volatile memory such as EEPROM or Flash.

### Benefits

- User-configurable thresholds
- Persistent configuration
- Easier calibration

---

# Communication Enhancements

## CAN Bus Interface

### Description

Transmit battery information over a Controller Area Network (CAN) bus.

### Benefits

- Automotive compatibility
- Industrial communication
- Distributed monitoring

---

## Bluetooth Low Energy (BLE)

### Description

Provide wireless battery monitoring using a BLE module.

### Benefits

- Mobile device integration
- Remote diagnostics
- Reduced wiring

---

## USB Communication

### Description

Replace or supplement UART diagnostics with USB virtual COM communication.

### Benefits

- Improved compatibility with modern computers
- Higher data throughput

---

# User Interface Enhancements

## OLED Display

### Description

Display battery information on a small OLED screen.

Example information:

- Battery voltage
- Battery state
- Battery percentage
- System status

---

## LCD Display

### Description

Support character or graphical LCD modules.

### Benefits

- Improved visualization
- Standalone operation

---

# Data Logging

## External Memory Logging

### Description

Store battery measurements on an SD card or external Flash memory.

Possible logged data:

- Timestamp
- Battery voltage
- Battery state
- ADC value

### Benefits

- Historical analysis
- Fault investigation
- Performance monitoring

---

# RTOS Migration

### Description

Migrate the firmware from a bare-metal scheduler to FreeRTOS.

Possible task structure:

- ADC Task
- Battery Task
- Logging Task
- Communication Task
- User Interface Task

### Benefits

- Improved task management
- Better scalability
- Experience with real-time operating systems

---

# Testing Improvements

Future validation may include:

- Unit testing
- Integration testing
- Hardware-in-the-loop (HIL) testing
- Static code analysis
- MISRA-C compliance review
- Code coverage analysis
- Execution time profiling
- Memory usage analysis

---

# Power Optimization

Potential power-saving features include:

- Sleep mode
- Stop mode
- Low-power timer operation
- Wake-up interrupt support
- Dynamic peripheral management

These improvements would make the firmware more suitable for battery-powered embedded systems.

---

# Multi-Battery Support

Future versions may support monitoring multiple battery channels.

Possible applications include:

- Battery packs
- Energy storage systems
- Electric vehicles
- Industrial backup power systems

---

# Portability

The modular architecture enables migration to other STM32 microcontrollers with minimal software changes.

Potential targets include:

- STM32F4 Series
- STM32G4 Series
- STM32L4 Series
- STM32H7 Series

Only the hardware abstraction layer and project configuration would require modification.

---

# Summary

The current firmware provides a stable and modular foundation for embedded battery monitoring.

Its layered architecture, hardware abstraction, and configuration-driven design allow future features to be integrated without major architectural changes.

These enhancements demonstrate the project's scalability and its potential to evolve into a more feature-rich embedded battery management platform while preserving the clean software architecture established in Version 1.0.