# STM32F407 Peripheral Drivers

## Overview

This project demonstrates **modular peripheral driver development** on the **STM32F407** microcontroller.

The implementation is primarily based on **bare-metal programming (direct register access)** to understand the internal working of peripherals without relying on high-level abstractions.

---

## Features

* UART driver (**bare-metal**)
* Timer (TIM) configuration (**bare-metal**)
* System clock configuration (**bare-metal**)
* 16x2 LCD driver (8-bit mode)
* 16x2 LCD driver (4-bit mode)
* 16x2 LCD over I2C (`lcd_i2c`) driver

---

## Design Approach

* Peripheral drivers (UART, TIM, System Clock) are implemented using **register-level programming**.
* No dependency on HAL driver logic for core functionality.
* Each module was developed and tested independently to ensure correct behavior.
* LCD drivers were implemented in multiple modes (8-bit, 4-bit, and I2C) to understand different interfacing techniques.
* Focus was on **understanding hardware behavior** rather than using pre-built libraries.

---

## Project Structure

```
.
├── App/
│   ├── Inc/        # Header files for custom drivers
│   └── Src/        # Source files (UART, TIM, Clock, LCD, lcd_i2c, etc.)
├── Core/           # STM32 core files (startup, main, interrupt handlers)
├── Drivers/        # HAL/CMSIS support files
├── *.ioc           # STM32CubeMX configuration file
├── *.ld            # Linker scripts
├── startup_*.s     # Startup assembly file
├── Makefile
└── README.md
```

---

## Technologies Used

* Embedded C
* STM32F407 Microcontroller
* STM32CubeIDE
* Bare-metal programming (register-level)
* HAL / CMSIS (used only where required)

---

## Key Learning Outcomes

* Writing peripheral drivers using direct register access
* Understanding STM32 system clock configuration in depth
* Implementing UART communication from scratch
* Configuring and using timers at low level
* Interfacing LCD using different modes (8-bit, 4-bit, I2C)
* Developing modular and reusable embedded code

---

## Future Improvements

* Add SPI and I2C driver
* Add ADC and PWM modules
* Add RTC support
* Improve driver abstraction and portability
* Add detailed documentation for each driver

---

## Author

Developed by Dev-EFW
