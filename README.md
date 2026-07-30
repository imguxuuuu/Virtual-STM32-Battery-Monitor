# 🔋 Virtual STM32 Battery Monitor

> A production-style embedded firmware project for the STM32F103C8T6 microcontroller demonstrating modular architecture, interrupt-driven scheduling, ADC-based battery monitoring, finite state machine design, and UART diagnostics.

![License](https://img.shields.io/badge/License-MIT-green.svg)
![Platform](https://img.shields.io/badge/Platform-STM32F103C8T6-blue)
![Language](https://img.shields.io/badge/Language-Embedded%20C-orange)
![Framework](https://img.shields.io/badge/Framework-STM32%20HAL-success)
![IDE](https://img.shields.io/badge/IDE-STM32CubeIDE-blueviolet)

---

## Overview

The **Virtual STM32 Battery Monitor** is a modular bare-metal embedded firmware project developed using **Embedded C** and **STM32CubeIDE** for the **STM32F103C8T6 (ARM Cortex-M3)**.

The firmware periodically measures battery voltage using the ADC peripheral, classifies the battery condition through a configurable finite state machine, provides visual feedback via GPIO-controlled LEDs, and outputs runtime diagnostics over UART.

The project emphasizes **clean firmware architecture**, **hardware abstraction**, and **professional embedded software design**, making it representative of development practices used in automotive, industrial automation, and IoT systems.

---

# ✨ Features

- Modular embedded firmware architecture
- Bare-metal Embedded C implementation
- STM32 HAL driver integration
- ADC-based battery voltage measurement
- Configurable battery profile
- Finite State Machine (FSM) for battery state evaluation
- Interrupt-driven scheduler using TIM2
- UART runtime diagnostics
- GPIO-based LED status indication
- Layered software architecture
- Hardware abstraction through dedicated driver modules
- Configuration-driven design
- Reusable and maintainable firmware modules
- Professional engineering documentation
- GitHub-ready project structure

---

# 🛠️ Technologies Used

| Category | Technology |
|----------|------------|
| Microcontroller | STM32F103C8T6 |
| Core | ARM Cortex-M3 |
| Language | Embedded C (C99) |
| IDE | STM32CubeIDE |
| Framework | STM32 HAL |
| Scheduler | TIM2 Interrupt |
| Communication | UART |
| Analog Interface | ADC |
| Version Control | Git |
| Repository | GitHub |

---

# 📚 Embedded Concepts Demonstrated

- Embedded C Programming
- Bare-Metal Firmware Development
- Layered Software Architecture
- Hardware Abstraction Layer (HAL)
- Finite State Machine (FSM)
- Interrupt-Driven Scheduling
- ADC Signal Acquisition
- UART Communication
- GPIO Control
- Configuration-Driven Design
- Modular Software Engineering
- Separation of Concerns
- Single Responsibility Principle (SRP)

---

# 🏗️ System Architecture

The firmware follows a **layered architecture** to separate application logic from hardware-specific implementation.

This approach improves modularity, maintainability, scalability, and code readability while reducing coupling between software components.

The architecture is divided into four logical layers:

- **Application Layer** – Implements the battery monitoring logic and system coordination.
- **Service Layer** – Provides reusable services such as monitoring and logging.
- **Driver Layer** – Encapsulates STM32 peripheral interactions.
- **Hardware Layer** – Represents the STM32 microcontroller and onboard peripherals.

![Software Architecture](diagrams/01_Software_Architecture.svg)

---

# 🔄 Firmware Execution Flow

The firmware executes periodically using a **TIM2 hardware timer interrupt**.

Each execution cycle follows the sequence below:

```
TIM2 Interrupt
      │
      ▼
Scheduler
      │
      ▼
State Machine
      │
 ┌────┴─────────────┐
 ▼                  ▼
ADC Reader    Battery Algorithm
      │                  │
      └────────┬─────────┘
               ▼
        Battery State
               │
      ┌────────┴─────────┐
      ▼                  ▼
 LED Manager         Monitor
                           │
                           ▼
                        Logger
                           │
                           ▼
                     UART Terminal
```

The modular execution model ensures that each component performs a single responsibility while maintaining a clean separation between hardware access and application logic.

---

# 📂 Repository Structure

```text
Virtual-STM32-Battery-Monitor/
│
├── firmware/      # STM32CubeIDE project
├── docs/          # Engineering documentation
├── diagrams/      # Architecture diagrams
├── images/        # Screenshots and project assets
│
├── README.md
├── LICENSE
├── CHANGELOG.md
├── CONTRIBUTING.md
└── PROJECT_STATUS.md
```

---

# 📸 Project Demonstration

The following screenshots demonstrate the development environment, successful firmware build, and runtime diagnostics.

## STM32CubeIDE Project

The firmware was developed using **STM32CubeIDE** with a modular project structure separating application logic, drivers, and STM32 HAL components.

> Replace with your screenshot.

![STM32CubeIDE Project](images/firmware/stm32cubeide_project.png)

---

## Successful Build

The project compiles successfully without build errors and is configured for the **STM32F103C8T6** microcontroller.

> Replace with your build output screenshot.

![Build Output](images/build/build_success.png)

---

## UART Runtime Output

The firmware includes a modular UART logging subsystem that outputs startup information, ADC measurements, battery voltage, and battery state transitions.

Runtime validation on physical STM32 hardware is planned for a future hardware validation phase.

> **Note:** Version 1.0 focuses on firmware architecture, modular design, and successful compilation in STM32CubeIDE.

---

## Software Architecture Diagram

The firmware follows a layered architecture separating application logic from hardware drivers.

![Architecture](diagrams/01_Software_Architecture.svg)

---

## State Machine

Battery voltage is evaluated using a configurable finite state machine.

![State Machine](diagrams/04_State_Machine.svg)

---

# 📦 Firmware Modules

The firmware is organized into small, reusable modules following the **Single Responsibility Principle (SRP)**. Each module performs one well-defined task, improving readability, maintainability, and scalability.

| Module | Responsibility |
|---------|----------------|
| **Battery Manager** | Initializes the firmware and manages system startup. |
| **Scheduler** | Executes periodic tasks using the TIM2 hardware timer interrupt. |
| **State Machine** | Coordinates firmware execution and battery state transitions. |
| **Battery Algorithm** | Determines the battery state from measured voltage using configurable thresholds. |
| **ADC Reader** | Reads ADC values and converts them into battery voltage measurements. |
| **LED Manager** | Updates GPIO-controlled LEDs to indicate the current battery state. |
| **Monitor** | Formats runtime diagnostic information for display. |
| **Logger** | Provides a centralized UART logging interface for debugging and diagnostics. |

---

# 🔄 Module Interaction

The modules communicate through clearly defined interfaces.

```text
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
ADC   Battery      LED Manager
Reader Algorithm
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
 UART Terminal
```

This architecture minimizes coupling between modules and allows each component to evolve independently.

---

# ⚙️ Execution Sequence

During each scheduler cycle, the firmware performs the following operations:

1. TIM2 generates a periodic interrupt.
2. The Scheduler triggers the application cycle.
3. The State Machine requests a battery measurement.
4. The ADC Reader acquires and converts the ADC value.
5. The Battery Algorithm evaluates the battery condition.
6. The LED Manager updates the status indicators.
7. The Monitor formats diagnostic information.
8. The Logger transmits runtime data over UART.

---

# 🎯 Skills Demonstrated

This project demonstrates practical experience in embedded firmware development and software engineering, including:

## Embedded Systems

- Embedded C Programming
- Bare-Metal Firmware Development
- STM32 Microcontroller Programming
- STM32 HAL Driver Framework
- ARM Cortex-M3 Architecture
- Peripheral Configuration
- GPIO Programming
- ADC Integration
- UART Communication
- Timer Interrupt Configuration

---

## Firmware Architecture

- Layered Software Architecture
- Hardware Abstraction
- Modular Software Design
- Driver Development
- Finite State Machine (FSM)
- Interrupt-Driven Scheduling
- Configuration-Driven Design
- Separation of Concerns
- Single Responsibility Principle (SRP)

---

## Software Engineering

- Embedded Debugging
- UART-Based Diagnostics
- Git Version Control
- GitHub Repository Management
- Technical Documentation
- Engineering Design Documentation
- Maintainable Code Organization

---

# 💡 Key Engineering Decisions

Several architectural decisions were intentionally made during development to improve software quality and scalability.

| Decision | Reason |
|----------|--------|
| Layered Architecture | Separates application logic from hardware implementation |
| Modular Design | Improves maintainability and code reuse |
| Hardware Abstraction | Keeps application logic independent of STM32 peripherals |
| Finite State Machine | Simplifies battery state evaluation and future expansion |
| Configurable Battery Profile | Allows support for different battery chemistries without modifying the algorithm |
| Interrupt-Driven Scheduler | Provides deterministic periodic execution without blocking delays |
| Dedicated Logger Module | Centralizes UART communication and debugging |
| ADC Reader Abstraction | Encapsulates voltage acquisition and conversion |

---

# 🚀 Applications

The architecture demonstrated in this project can be adapted for a variety of embedded applications, including:

- Battery Management Systems (BMS)
- Portable Electronic Devices
- Automotive Electronic Control Units (ECUs)
- Industrial Monitoring Systems
- Energy Storage Systems
- IoT Sensor Nodes
- Embedded Diagnostic Devices
- Smart Power Management Systems

---

# 🚀 Getting Started

## Prerequisites

Before building the project, ensure you have:

- STM32CubeIDE (v1.18 or later recommended)
- STM32 HAL Drivers (included in the project)
- ST-Link V2 (or compatible debugger/programmer)
- STM32F103C8T6 development board ("Blue Pill")
- USB-to-UART adapter (optional, for runtime diagnostics)

---

## Build Instructions

1. Clone the repository.

```bash
git clone https://github.com/<your-username>/Virtual-STM32-Battery-Monitor.git
```

2. Open **STM32CubeIDE**.

3. Import the project:

```
File → Open Projects from File System
```

4. Select the `firmware/` directory.

5. Build the project (`Ctrl + B`).

6. Flash the firmware using **ST-Link**.

7. Open a serial terminal at:

```
Baud Rate : 115200
Data Bits : 8
Parity    : None
Stop Bits : 1
```

8. Observe the UART diagnostics and LED status indicators.

---

# 📈 Project Roadmap

### Version 1.0

- ✅ Modular firmware architecture
- ✅ ADC-based battery monitoring
- ✅ Battery state machine
- ✅ UART diagnostics
- ✅ LED status indication
- ✅ Interrupt-driven scheduler
- ✅ Comprehensive engineering documentation

### Future Versions

- Battery percentage estimation
- Charging state detection
- CAN Bus communication
- Bluetooth Low Energy (BLE)
- OLED/LCD display support
- Data logging
- EEPROM configuration storage
- FreeRTOS migration
- Hardware-in-the-loop (HIL) testing

---

# 📚 Documentation

Detailed documentation is available in the `docs/` directory.

| Document | Description |
|----------|-------------|
| Project Overview | High-level project introduction |
| System Architecture | Layered firmware architecture |
| Firmware Design | Module-by-module design |
| State Machine | Battery state evaluation |
| Testing & Validation | Verification approach and results |
| Build Guide | Build and execution instructions |
| Design Decisions | Engineering rationale |
| Future Improvements | Planned enhancements |
| References | Technical resources |

---

# 🤝 Contributing

Contributions, suggestions, and constructive feedback are welcome.

If you identify a bug or have an idea for an improvement, feel free to open an issue or submit a pull request.

Please read the `CONTRIBUTING.md` file before contributing.

---

# 📄 License

This project is licensed under the **MIT License**.

See the `LICENSE` file for details.

---

# 👨‍💻 Author

**Gururaghuraman Sethuraman**

Electrical & Electronics Engineer

Embedded Systems • Firmware Development • Automotive Electronics • IoT

GitHub: https://github.com/imguxuuuu

LinkedIn: https://www.linkedin.com/in/gururaghuraman/

---

# ⭐ Support

If you found this project helpful or interesting, consider giving it a ⭐ on GitHub.

Feedback and suggestions are always appreciated.