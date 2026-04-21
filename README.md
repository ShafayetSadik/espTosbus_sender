# espTosbus_sender

`espTosbus_sender` is a small PlatformIO project for an ESP32 that transmits SBUS frames using the Arduino framework and the [Bolder Flight Systems SBUS library](https://github.com/bolderflight/SBUS).

In its current form, the firmware initializes `Serial2` on the ESP32 and continuously sends fixed values on the first four SBUS channels.

## Features

- Built for `esp32dev` with PlatformIO
- Uses the Arduino framework
- Sends SBUS output over `Serial2`
- Uses inverted serial mode required by SBUS
- Demonstrates basic manual channel assignment

## Current Behavior

The main loop sends these channel values repeatedly:

- `ch[0] = 1000`
- `ch[1] = 1500`
- `ch[2] = 2000`
- `ch[3] = 1500`

The remaining channels are left at their default values from the `bfs::SbusData` structure.

## Hardware Setup

The project configures SBUS on ESP32 `Serial2` with:

- RX: GPIO `16`
- TX: GPIO `17`
- Inverted serial: `true`

Current code:

```cpp
bfs::SbusRx sbus_rx(&Serial2, 16, 17, true);
bfs::SbusTx sbus_tx(&Serial2, 16, 17, true);
```

SBUS typically requires an inverted UART signal. Depending on your receiver, flight controller, or downstream device, you may still need suitable level shifting or a proper inverter stage in hardware.

## Project Structure

```text
.
|- platformio.ini
|- src/
|  `- main.cpp
|- include/
|- lib/
`- test/
```

## Requirements

- [PlatformIO](https://platformio.org/)
- An ESP32 development board compatible with `esp32dev`
- USB connection for flashing

## Build And Upload

1. Install PlatformIO.
2. Open this project folder.
3. Build the firmware:

```bash
pio run
```

4. Upload to the board:

```bash
pio run --target upload
```

5. Open the serial monitor if needed:

```bash
pio device monitor
```

## PlatformIO Configuration

The project currently uses this environment:

```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
lib_deps = https://github.com/bolderflight/SBUS.git
```

## How To Customize

You will most likely want to replace the fixed channel values in [`src/main.cpp`](src/main.cpp) with values from:

- joystick or RC input
- Wi-Fi or BLE commands
- sensor data
- another serial or network protocol

You may also want to:

- update more than four channels
- set digital channels and failsafe flags
- add timing control instead of writing as fast as possible
- remove `SbusRx` if the project only needs transmission

## Notes

- `Serial.begin(115200)` is enabled for debugging output.
- `sbus_rx.Begin()` is called, but the received data is not currently used.
- The loop writes SBUS frames continuously without any delay.

## License

No license file is currently included in this repository. If you plan to publish this project on GitHub, add a license so others know how they can use the code.
