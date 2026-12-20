# Embedded C Firmware Architecture & CLI Toolchain Engineering Portfolio

[![Institution](https://img.shields.io/badge/HCMUT_(VNU--HCM)-Machine_Learning_%26_IoT_Lab-0284C7?style=flat-square)](https://github.com/mliotlab)
[![Target](https://img.shields.io/badge/Target_MCU-STM32F103C8T6_(ARM_Cortex--M3)-03234B?style=flat-square&logo=stmicroelectronics&logoColor=white)](./week04)
[![Language](https://img.shields.io/badge/Language-Embedded_C_(C99_%2F_CMSIS_%2F_HAL)-00599C?style=flat-square&logo=c&logoColor=white)](./week01)
[![Build](https://img.shields.io/badge/Build_Pipeline-CMake_%2B_Ninja_%2B_STM32__Programmer__CLI-059669?style=flat-square&logo=cmake&logoColor=white)](./week03)

## Overview

This repository contains my firmware implementations, memory-architecture analyses, headless cross-compilation scripts, and STM32 hardware peripheral exercises completed for the **Embedded C Intensive Engineering Program (2026)** at the **Machine Learning & IoT Lab (MLIoT Lab — Ho Chi Minh City University of Technology, VNU-HCM)**.

Rather than relying on auto-generated IDE wrappers, the modules emphasize **deterministic memory safety**, **register-level bitwise manipulation**, **`volatile` memory-mapped I/O semantics**, **headless CLI build/flash automation**, and **from-scratch STM32F103 HAL/CMSIS project integration**.

---

## Module Architecture & Technical Breakdown

| Module | Engineering Focus | Key Implementation & Architectural Highlights |
| :---: | :--- | :--- |
| **[`week01/`](./week01)** | **Industrial Furnace Safety FSM & MMIO Bitwise Control** | Little-endian configuration packet deserialization via safe pointer dereferencing; `volatile int16_t*` hardware sensor register casting to prevent compiler dead-load optimization; non-destructive clear-then-set 8-bit control register masking (`*reg &= ~0x03`); 3-state thermal safety Finite State Machine (`STATE_SAFE` → `STATE_WARNING` → `STATE_EMERGENCY`). |
| **[`week02/`](./week02)** | **Smart E-Bike 16-Bit Register Unions & Memory Layout** | Hardware status register modeling via `union` + exact bit-field packing (`PWR_ON [0]`, `ASSIST_LEVEL [2:1]`, `LIGHT_BRIGHT [6:3]`, fault flags); function-pointer dispatch tables; stack vs. static memory allocation and struct padding alignment analysis. |
| **[`week03/`](./week03)** | **Headless CLI Cross-Compilation & Flash Automation** | End-to-end automated firmware pipeline (`build_and_flash.bat`) orchestrating **CMake** configuration, **Ninja** incremental parallel builds, **`arm-none-eabi-gcc`** cross-compilation/linking, and **`STM32_Programmer_CLI`** ST-LINK hardware flashing without GUI IDEs. |
| **[`week04/`](./week04)** | **STM32F103 GPIO Internals & Matrix Keypad Scanning** | From-scratch integration of `STM32CubeF1` CMSIS/HAL drivers, custom linker script (`STM32F103XX_FLASH.ld`), and Cortex-M3 startup assembly (`startup_stm32f103xb.s`); PMOS/NMOS push-pull vs. open-drain electrical analysis; non-blocking matrix keypad row/column scanning validated on physical STM32 Blue Pill hardware (`video_demo/`). |

---

## Repository Structure

```text
mliot-embeddedc-2026-hw/
├── week01/                 # Pointers, volatile MMIO, bitwise masking & Furnace Safety FSM
├── week02/                 # 16-bit Union/Bit-fields, struct alignment & Smart E-Bike architecture
├── week03/                 # Headless CMake + Ninja + arm-none-eabi-gcc + STM32_Programmer_CLI pipeline
└── week04/                 # From-scratch STM32F103 GPIO & Matrix Keypad firmware (Tasks 3–5 + Hardware Demos)
```

---

## Building & Running

- **Host-Simulated Modules (`week01`, `week02`):**
  ```bash
  gcc -std=c99 -Wall -Wextra week01/main.c -o furnace_fsm && ./furnace_fsm
  gcc -std=c99 -Wall -Wextra week02/main.c -o smart_bike && ./smart_bike
  ```
- **Target STM32F103 Firmware (`week03`, `week04`):**
  ```bash
  cd week04/task_3
  .\build_and_flash.bat
  ```

---

## Author & Acknowledgments

- **Author:** Phạm Đỗ Hồng Phúc — Faculty of Computer Science & Engineering, HCMUT (VNU-HCM)
- **Upstream Curriculum:** [Machine Learning & IoT Lab (`mliotlab/mliot-embeddedc-2026-hw`)](https://github.com/mliotlab/mliot-embeddedc-2026-hw)
