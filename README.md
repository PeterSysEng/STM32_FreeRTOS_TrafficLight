# STM32 FreeRTOS Traffic Light System

This is an embedded project using FreeRTOS on an STM32F103 Nucleo-64 board.

## Project Description
A modular traffic light controller that simulates a real-world intersection with a pedestrian request button. The project demonstrates the use of:
*   **FreeRTOS Tasks**: Independent control of traffic cycles.
*   **Semaphores**: Synchronizing a hardware interrupt (button press) with a task.
*   **LSP-based development**: Developed entirely in **Neovim** using Clangd.

## Hardware Used
*   **Board**: STM32F103RB (Nucleo-64)
*   **Peripherals**: 3 LEDs for traffic, 2 LEDs for pedestrians, 1 Push Button.

## How to Build
I use a custom CMake-based build system.
1. Generate the build files:
   ```bash
   ./myCmakeGen2.sh
   ```
2. The project will compile and generate a `build/STM32_FreeRTOS_TrafficLight.elf` file.

## Key Features
*   **Modular Code**: Hardware-specific actions are separated into `led_effects.c/h`.
*   **Interrupt Handling**: Using `HAL_GPIO_EXTI_Callback` to trigger a pedestrian crossing.
*   **Safety Delays**: Implemented using `osDelay()` to ensure CPU efficiency.

---
*Created by PeterSysEng.*

[![Watch the video](https://img.youtube.com/vi/AfxQKl1kTak/0.jpg)](https://www.youtube.com/watch?v=AfxQKl1kTak)
