# Hobbyist Spin Coater

A PlatformIO-based firmware project for a DIY spin coater designed to help deposit thin liquid films on substrates with a simple, menu-driven controller. The system uses an Arduino Nano, an I2C LCD, a rotary encoder, and an ESC-driven BLDC motor to automate a complete coating cycle.

## Overview

This project turns a hobbyist spin coater into a more controllable and repeatable instrument. It provides a compact embedded interface for setting up a coating profile, running the process, calibrating the ESC, and manually controlling the motor.

## Features

- Menu-driven operation on a 16x2 LCD display
- Rotary encoder input for navigation and value selection
- Configurable spin profile with:
  - ramp rate
  - spreading PWM signal
  - coating PWM signal
  - coating duration
- Automated process flow:
  - begin spreading
  - ramp to spread speed
  - spread phase
  - ramp to coating speed
  - coating phase
  - ramp down to idle
- Manual mode for direct throttle control
- ESC calibration workflow for setting minimum and maximum signal values
- Serial debugging output for monitoring state changes and process progress

## Hardware

The firmware is designed for a compact Arduino-based setup with the following components:

- Arduino Nano (ATmega328P)
- BLDC motor controlled through an ESC
- 16x2 I2C LCD display
- Rotary encoder with push-button switch
- IR sensor
- Buzzer
- Emergency stop switch

The pin mapping and defaults are defined in [include/globals.hpp](include/globals.hpp).

## Software Stack

- PlatformIO
- Arduino framework
- Libraries:
  - Encoder
  - LiquidCrystal_I2C
  - Servo

## Project Structure

- [src/main.cpp](src/main.cpp) — main loop, state handling, and setup
- [include/tasks](include/tasks) — task modules for the main menu, start process, profile setup, calibration, and manual control
- [include/globals.hpp](include/globals.hpp) — hardware pins, defaults, and enums
- [include/utility.hpp](include/utility.hpp) — shared display and helper functions

## Build and Upload

1. Install PlatformIO and the PlatformIO extension for VS Code.
2. Open this project folder in VS Code.
3. Build the firmware with:
   ```bash
   pio run
   ```
4. Upload it to the board with:
   ```bash
   pio run -t upload
   ```

## Notes

This project is intended for hobbyist prototyping and educational use. The firmware assumes a standard ESC that accepts servo-style pulse widths in the range of 1000 to 2000 microseconds.
