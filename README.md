# MLIoT Engineering Program (2026) — Unified Embedded C Firmware & Numerical Machine Learning Archive

[![Institution](https://img.shields.io/badge/HCMUT_(VNU--HCM)-Machine_Learning_%26_IoT_Lab-0284C7?style=flat-square)](https://github.com/mliotlab)
[![Track 1](https://img.shields.io/badge/Track_1-Embedded_C_%7C_STM32F103_%7C_CMake_%26_Ninja-03234B?style=flat-square&logo=stmicroelectronics&logoColor=white)](./embedded-c)
[![Track 2](https://img.shields.io/badge/Track_2-Numerical_Optimization_%26_Python_ML-3776AB?style=flat-square&logo=python&logoColor=white)](./python-ml)

## Overview

This consolidated repository unifies my engineering implementations across both technical tracks of the **2026 Intensive Summer Engineering Program** at the **Machine Learning & IoT Lab (MLIoT Lab — Ho Chi Minh City University of Technology, VNU-HCM)**:

1. **[embedded-c/](./embedded-c) — Deterministic Embedded Firmware & Headless Toolchains:** Low-level C99 memory/register safety, olatile MMIO semantics, 16-bit hardware status register unions, headless CMake + Ninja + arm-none-eabi-gcc + STM32_Programmer_CLI automation, and from-scratch STM32F103 GPIO matrix keypad firmware.
2. **[python-ml/](./python-ml) — First-Principles Optimization & Data Engineering:** Mathematical derivation and pure-NumPy implementation of **Gradient Descent** ($\theta_{t+1} = \theta_t - \eta\nabla_\theta\mathcal{L}(\theta_t)$), multivariate Exploratory Data Analysis (EDA) with Pandas, and supervised classification pipelines.

---

## Track 1: Embedded C & STM32 Firmware (embedded-c/)

| Module | Topic | Technical Scope |
| :---: | :--- | :--- |
| **[embedded-c/week01](./embedded-c/week01)** | **Industrial Furnace Safety FSM & MMIO** | Little-endian packet deserialization, *(volatile int16_t *) register reads, non-destructive bitwise clear-then-set masking, 3-state thermal safety FSM. |
| **[embedded-c/week02](./embedded-c/week02)** | **16-Bit Register Unions & Memory Layout** | Smart E-Bike union + exact bit-field mapping, callback dispatch tables, struct padding & static memory discipline. |
| **[embedded-c/week03](./embedded-c/week03)** | **Headless CLI Build & Flash Pipeline** | Automated CMake + Ninja + rm-none-eabi-gcc + STM32_Programmer_CLI flashing script without GUI IDEs. |
| **[embedded-c/week04](./embedded-c/week04)** | **STM32F103 GPIO & Matrix Keypad** | Bare-from-scratch STM32CubeF1 CMSIS/HAL integration, custom .ld linker script, PMOS/NMOS driver analysis & hardware matrix scanning demos. |

---

## Track 2: Numerical Optimization & Machine Learning (python-ml/)

| Module | Topic | Mathematical & Algorithmic Scope |
| :---: | :--- | :--- |
| **[python-ml/week01](./python-ml/week01)** | **Mathematical Foundations** | Vectorized linear algebra, matrix calculus & scientific Python primitives. |
| **[python-ml/week02](./python-ml/week02)** | **Gradient Descent & Multivariate EDA** | First-principles Gradient Descent convergence dynamics in NumPy + schema cleaning & statistical profiling on the Automobile dataset. |
| **[python-ml/week03](./python-ml/week03)** | **Supervised Classification** | End-to-end preprocessing, feature engineering & classification evaluation on the Titanic survival benchmark. |

---

## Author

- **Phạm Đỗ Hồng Phúc** — Faculty of Computer Science & Engineering, HCMUT (VNU-HCM)
