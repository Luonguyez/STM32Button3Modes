# STM32 Button - 3 Modes (Single / Double / Long Press)

A simple STM32F411E Discovery project to detect **single press**, **double press**, and **long press** using the on-board button (PA0).

## Features
- **Software debounce** using `HAL_GetTick()`
- **Non-blocking state machine** (no long blocking delays inside the loop)
- **Three press modes**:
  - Single press → Toggle LED1 (PD12)
  - Double press → Toggle LED2 (PD13)
  - Long press  → Toggle LED3 (PD14)

## Hardware
- **Board:** STM32F411E Discovery
- **Button:** On-board User Button (PA0)
- **LEDs:** On-board LEDs (PD12, PD13, PD14)

## Tools
- **IDE:** STM32CubeIDE (used for debugging and flashing)  
- **Editor:** Visual Studio Code (used for coding)  
- **Library:** STM32 HAL

## What I Learned
- Configuring **GPIO input/output** using HAL and registers (`GPIOx_MODER`, `GPIOx_IDR`, `GPIOx_ODR`)
- Using **SysTick timer** via `HAL_GetTick()` for timing without blocking delays
- Implementing a **debounce algorithm** to handle mechanical switch bounce
- Designing a **state machine** to detect multiple button press patterns
- Organizing code into small functions for better readability and maintainability
