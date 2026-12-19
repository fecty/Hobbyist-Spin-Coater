# Hobbyist Spin Coater

Arduino firmware for a DIY spin coater that deposits thin liquid films on substrates. The controller uses a rotary encoder and push button for navigation, a 16x2 I2C LCD for status, and PWM to drive a brushless-motor ESC.

The project is managed with PlatformIO and targets an Arduino Nano using the ATmega328P.

## Features

- LCD and rotary-encoder menu
- ESC calibration for 1000-2000 us PWM
- Manual motor speed control
- Configurable spreading and coating profiles
- Adjustable ramp rate and coating duration
- 115200 baud serial status output
- Timed, multi-stage coating process

## Menu Modes

Rotate the encoder to select a mode in the main menu, then press the encoder button.

### Start

Runs the configured spin profile in stages:

1. Wait for the spreading stage to begin
2. Ramp up to the spreading PWM
3. Wait for confirmation before ramping to the coating PWM
4. Hold the coating PWM for the configured time
5. Ramp down to the minimum PWM

Press the encoder button during spreading or coating to advance or stop the stage.

### Profile

Configure the spin profile using the rotary encoder:

| Setting | Range | Default |
| --- | --- | --- |
| Ramp rate | 2-50 PWM us per update | 5 |
| Spreading signal | 1050-1500 us | 1050 us |
| Coating signal | 1100-2000 us | 1200 us |
| Coating time | 5-50 seconds | 5 seconds |

Press the encoder button after each value to save it. The profile is held in RAM and resets to the defaults after power is removed.

### Calibrate

Calibrates the connected ESC with the standard 2000 us maximum / 1000 us minimum sequence. The controller holds maximum PWM for 3 seconds, then minimum PWM for 3 seconds. Connect the motor and ESC safely before starting calibration.

### Manual

Provides direct PWM control. Rotating the encoder changes the PWM in 10 us steps between 1000 and 2000 us. Press the encoder button to stop the motor and return to the main menu.

## Hardware

### Required components

- Arduino Nano ATmega328P
- Rotary encoder with push-button switch
- 16x2 LCD using an I2C backpack
- Brushless DC motor
- Suitable brushless motor ESC
- Appropriate ESC power supply
- Wiring and connectors rated for the motor current

### Pin assignments

| Component | Arduino pin |
| --- | --- |
| Rotary encoder CLK | D3 |
| Rotary encoder DT | D4 |
| Rotary encoder switch | D10 |
| ESC PWM output | D9 |
| IR sensor input | D2 |
| Buzzer output | D5 |
| Emergency switch input | D6 |
| I2C LCD SDA | A4 |
| I2C LCD SCL | A5 |

The IR sensor, buzzer, and emergency switch pins are assigned and initialized, but they are not yet used by the control logic.

The ESC PWM signals use 1000 us as minimum and 2000 us as maximum. The LCD uses I2C address `0x27`, 16 columns, and 2 rows.

## Wiring notes

- Connect the rotary encoder switch between D10 and ground. It is configured with the internal pull-up resistor.
- Use a logic-level-compatible I2C LCD module at address `0x27`.
- On the Nano, the standard I2C pins are A4 (SDA) and A5 (SCL).
- If your I2C LCD uses a different address, change `DISPLAY_ADDR` in `include/globals.h`.
- Do not power a motor or ESC directly from the Arduino.
- Configure and protect the ESC according to its manufacturer documentation.
- Keep motor power wiring physically separate from the controller inputs where practical.
- Follow local electrical and laboratory safety requirements.

## Building and uploading

### Prerequisites

- [Visual Studio Code](https://code.visualstudio.com/)
- [PlatformIO IDE](https://platformio.org/install/ide?install=vscode)
- A USB cable and driver compatible with the Arduino Nano

Open this repository in VS Code, then PlatformIO will install the board platform and dependencies declared in `platformio.ini`.

Build the firmware:

```sh
pio run
```

Upload to the Nano:

```sh
pio run --target upload
```

Open the serial monitor:

```sh
pio device monitor
```

The configured serial baud rate is `115200`.

## Configuration

Board and library configuration is in `platformio.ini`. Common firmware constants are in `include/globals.h`, including:

- Encoder, PWM, switch, LCD, and auxiliary pin numbers
- LCD dimensions and I2C address
- Minimum and maximum ESC signals
- Serial baud rate
- Manual-control step size

The following PlatformIO libraries are resolved automatically:

- `Encoder`
- `LiquidCrystal_I2C`
- `Servo`

## Project structure

```text
include/    Header files and shared declarations
src/        Firmware implementation
  main.cpp  Setup, state dispatch, and shared state
  tasks.cpp Rotary encoder and button handling
  mainmenu.cpp Main menu behavior
  profile.cpp Profile configuration
  start.cpp Spin-process state machine
  manual.cpp Direct speed control
  calibrate.cpp ESC calibration
  utility.cpp Display and pin helpers
platformio.ini PlatformIO environment and dependencies
test/       Reserved for firmware tests
```

## Safety

Motorized spinning equipment can eject liquids or substrates if operated incorrectly. Secure the substrate, use a suitable enclosure, and keep hands and loose objects away from the rotating assembly.

The declared emergency switch is not currently part of the firmware control loop. It must not be relied on until an emergency-stop implementation is added and verified. Always use a physically separate, appropriate emergency-stop device for hazardous operation.

This firmware is experimental and is provided without a guarantee of process repeatability or operational safety.

## License

This project is licensed under the [MIT License](LICENSE).
