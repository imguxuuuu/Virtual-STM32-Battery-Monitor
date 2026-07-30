# Build Guide

## Overview

This guide explains how to build, flash, and run the Virtual STM32 Battery Monitor project using STM32CubeIDE.

The project was developed using STM32CubeIDE and the STM32 HAL framework for the STM32F103C8T6 microcontroller.

---

# System Requirements

## Software

| Software | Version |
|----------|----------|
| STM32CubeIDE | 1.18 or later |
| STM32CubeMX | Integrated with CubeIDE |
| GNU Arm Embedded Toolchain | Included with CubeIDE |
| STM32 HAL | Included in project |

---

## Hardware

Target Board

- STM32F103C8T6 ("Blue Pill")

Optional Hardware

- ST-Link V2 Programmer
- USB to UART Adapter
- LEDs
- Potentiometer or adjustable voltage source (for ADC testing)

---

# Repository Structure

```
Virtual-STM32-Battery-Monitor/

├── firmware/
├── docs/
├── diagrams/
├── images/
├── README.md
└── LICENSE
```

The STM32CubeIDE project is located inside the `firmware` directory.

---

# Importing the Project

1. Open STM32CubeIDE.

2. Select

```
File → Open Projects from File System
```

3. Browse to the repository.

4. Select the `firmware` folder.

5. Finish the import wizard.

The project should appear in the Project Explorer.

---

# Building the Project

To build the firmware:

```
Project → Build Project
```

or press

```
Ctrl + B
```

A successful build should display output similar to:

```text
Build Finished.

0 Errors

0 Warnings
```

---

# Flashing the Firmware

Connect the STM32 board using an ST-Link programmer.

Select

```
Run → Debug
```

or

```
Run → Run
```

STM32CubeIDE will:

- Compile the project
- Generate the binary
- Flash the microcontroller
- Start program execution

---

# Serial Terminal

The firmware outputs diagnostic information through UART.

Example terminal settings:

| Parameter | Value |
|-----------|-------|
| Baud Rate | 115200 |
| Data Bits | 8 |
| Stop Bits | 1 |
| Parity | None |
| Flow Control | None |

Any serial terminal application may be used.

Examples:

- Tera Term
- PuTTY
- RealTerm
- STM32CubeMonitor

---

# Expected Startup Output

After reset, the UART terminal should display:

```text
====================================
Virtual STM32 Battery Monitor
Firmware Version : 1.0.0
System Boot Successful
====================================
```

---

# Runtime Output

During operation the firmware periodically reports battery information.

Example:

```text
ADC:4095 Voltage:4200 mV State:FULL
ADC:3850 Voltage:3950 mV State:NORMAL
ADC:3405 Voltage:3460 mV State:LOW
ADC:3145 Voltage:3190 mV State:CRITICAL
```

---

# Build Configuration

The project uses the following configuration.

| Item | Value |
|------|-------|
| MCU | STM32F103C8T6 |
| Framework | STM32 HAL |
| Language | Embedded C |
| Scheduler | TIM2 Interrupt |
| Optimization | Default CubeIDE Configuration |

---

# Troubleshooting

## Build Errors

Possible causes:

- Missing STM32CubeIDE installation
- Incomplete project import
- Deleted project files

Recommended action:

- Re-import the project.
- Clean and rebuild the project.

---

## Flashing Errors

Possible causes:

- ST-Link not connected
- Incorrect debug configuration
- Board not powered

Recommended action:

- Verify hardware connections.
- Confirm ST-Link is detected.
- Retry flashing.

---

## No UART Output

Possible causes:

- Incorrect COM port
- Wrong baud rate
- UART not initialized
- TX/RX wiring error

Recommended action:

- Confirm USART1 configuration.
- Verify serial terminal settings.
- Check physical connections.

---

# Cleaning the Project

To rebuild from scratch:

```
Project → Clean
```

Then rebuild using

```
Project → Build Project
```

---

# Notes

The repository excludes generated build artifacts such as the `Debug/` directory using `.gitignore`.

Only source code, project configuration files, documentation, and design assets are version controlled.

This keeps the repository clean, portable, and suitable for collaborative development.

---

# Summary

The Virtual STM32 Battery Monitor can be imported directly into STM32CubeIDE without additional configuration.

The project is organized to allow developers, reviewers, and recruiters to quickly build, inspect, and execute the firmware while demonstrating a clean and reproducible embedded development workflow.