# Simon Says

Developed by Isha Jain, Noah Carver, and Sophie Fong.

A motion-tracking version of the classic Simon Says game, developed for CE 346. Using wearable wrist sensors, the game tracks player movements and tests whether they follow commands correctly.

Players must only perform an action when instructed with "Simon Says." Performing the wrong action or moving when they shouldn't results in more points being deducted for the player

## Usage

Clone the repository and initialize the required submodule:

```bash
git submodule add https://github.com/lab11/nrf52x-base
git submodule update --init --recursive
```

### Build & Flash

```bash
make flash
```
Builds the code and flashes it onto the board over JTAG.

### Serial Monitor

```bash
pyserial-miniterm /dev/ttyACM0 38400
```

To listen to serial output.

- **macOS:** Use `/dev/tty.usbmodem<SOMETHING>` instead. Press `Tab` to autocomplete the device name, keeping `38400` at the end.
- Older versions may use `miniterm` instead of `pyserial-miniterm`.
- Other serial console applications work as well.

## Demo

![Project Demo](images/project-demo.jpg)

## Features

- Two wrist-mounted motion sensors for tracking left- and right-hand movements.
- Central microcontroller for generating commands and managing game logic between two players.
- Speaker for audio instructions.
- LED indicators for game feedback.
- Start/stop controls.
- Score tracking and TFT display.

## Hardware

- 3x Microcontrollers
- 3x MPU-6050 Accelerometer/Gyroscope Sensors
- MAX4466 Microphone Amplifier
- Illuminated Pushbuttons
- Color TFT Display + MicroSD Card
- LEDs, wiring, batteries, and other prototyping materials

## System Overview

The system uses three microcontrollers: one for each wrist-mounted sensor and one central controller. The wrist sensors track player movements, while the central controller generates commands, evaluates player responses, and manages audio and visual feedback.
