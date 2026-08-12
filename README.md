# ESP32 MIDI Keyboard

Convert a toy piano / keypad into a MIDI device using an ESP32.

## Overview

This project uses an ESP32 to scan keyboard inputs and send MIDI messages over USB or serial. It's built for turning a simple button matrix into a musical MIDI controller.

## Files

- `Main.ino` — Main sketch: setup, loop, MIDI output logic
- `Key_Scan.ino` — Key scanning and debouncing
- `Pin_Mapping.ino` — GPIO pin assignments for the keyboard matrix

## Requirements

- ESP32 development board (ESP32-S3 or similar)
- Arduino IDE or PlatformIO
- USB-MIDI library or serial MIDI output

## Setup

1. Install the ESP32 board package in Arduino IDE
2. Open `Main.ino` (includes the other two files)
3. Configure pin mappings in `Pin_Mapping.ino`
4. Upload to your ESP32

## License

MIT License — see [LICENSE](LICENSE)
