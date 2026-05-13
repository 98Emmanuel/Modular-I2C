# STM32 Modular Temperature Monitoring System

A modular embedded systems project built using the **STM32L476RG** and the **STTS22H digital temperature sensor** over **I2C communication**.

The project demonstrates:

* modular firmware architecture
* sensor abstraction
* reusable drivers
* UART debugging
* clean layered embedded design

---

# Features

* I2C communication with STTS22H temperature sensor
* Modular sensor driver architecture
* UART serial debugging
* Temperature acquisition in free-running mode
* Layered firmware structure
* Reusable I2C utility functions
* Encapsulation using private helper functions
* Clean application-layer design

---

# Project Architecture

```text
Core/
│
├── main.c
│
├── Drivers/
│   ├── i2c_tools.c
│   ├── i2c_tools.h
│   ├── uart_debug.c
│   └── uart_debug.h
│
├── Sensors/
│   ├── stts22h.c
│   └── stts22h.h
│
└── STM32Cube Generated Files
```

---

# Layered Design

## Application Layer

Responsible for:

* system behavior
* high-level control logic

Example:

```c
temp = STTS22H_ReadTemperature();

UART_Debug_PrintFloat("Temperature", temp);
```

---

## Sensor Layer

Responsible for:

* sensor-specific logic
* register configuration
* sensor abstraction

Example:

```c
STTS22H_Init();
STTS22H_ReadTemperature();
```

---

## Driver Layer

Responsible for:

* low-level hardware communication
* reusable peripheral interfaces

Example:

```c
I2C_ReadRegister();
I2C_WriteRegister();
UART_Debug_Print();
```

---

# Hardware Used

## Microcontroller

* STM32L476RG

## Sensor

* STTS22H Digital Temperature Sensor

## Communication Interfaces

* I2C
* UART

---

# Key Embedded Systems Concepts Demonstrated

* Modularity
* Encapsulation
* Layered Architecture
* Sensor Abstraction
* Peripheral Drivers
* Interface Design
* Register-Level Sensor Configuration
* Floating-Point Sensor Scaling
* Reusable Firmware Design

---

# Temperature Conversion

The STTS22H sensor outputs temperature data in:

```text
LSB = 0.01 °C
```

Temperature conversion:

```c
temperature = raw / 100.0f;
```

---

# Important STM32 Configuration

To enable floating-point printing with `printf`/`snprintf`:

## STM32CubeIDE

Navigate to:

```text
Project Properties
→ C/C++ Build
→ Settings
→ MCU GCC Linker
→ Miscellaneous
```

Add:

```text
-u _printf_float
```

Without this flag:

* `%f` formatting may not work correctly over UART.

---

# Example UART Output

```text
Temperature : 29.91 C
Temperature : 29.92 C
Temperature : 29.90 C
```

---

# Example Main Loop

```c
while(1)
{
    float temp;

    temp = STTS22H_ReadTemperature();

    UART_Debug_PrintFloat(
            "Temperature",
            temp);

    HAL_Delay(500);
}
```

---

# Modularity Improvements Achieved

## Before Refactoring

* all logic inside `main.c`
* hardware details scattered everywhere
* difficult to scale
* difficult to debug

---

## After Refactoring

* separated responsibilities
* reusable modules
* cleaner interfaces
* scalable architecture
* improved readability
* professional firmware structure

---

# Learning Outcomes

This project helped reinforce:

* practical modularity in embedded systems
* separating interfaces from implementation
* designing reusable firmware components
* creating clean application layers
* abstracting low-level HAL operations
* organizing scalable embedded projects

---

# Future Improvements

* Interrupt-driven temperature acquisition
* RTOS integration
* DMA-based UART transmission
* Event-driven architecture
* Sensor fault handling
* Power optimization
* Logging system
* Multiple sensor support

---

# Author

Emmanuel Odongo

Embedded Systems | STM32 | Modular Firmware Design | Sensor Interfacing
