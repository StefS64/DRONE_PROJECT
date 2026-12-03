# XIAO ESP32S3 hands-on course

This repository is now a complete, executable course for the **Seeed Studio
XIAO ESP32S3**. It uses PlatformIO and Arduino-ESP32, matches the connected
board on `/dev/ttyACM0`, and includes an interactive diagnostic firmware plus
13 isolated labs.

Start with **[COURSE.md](COURSE.md)**. It contains the learning path, pinout,
wiring and power rules, lab instructions, advanced capability map, project
ideas, and troubleshooting guide.

## Quick start

The PlatformIO executable installed on this machine is:

```bash
/home/stef/.platformio/penv/bin/pio
```

Build and upload the interactive course console:

```bash
/home/stef/.platformio/penv/bin/pio run
/home/stef/.platformio/penv/bin/pio run --target upload --upload-port /dev/ttyACM0
/home/stef/.platformio/penv/bin/pio device monitor --port /dev/ttyACM0 --baud 115200
```

At the console, send `help`, `info`, `pins`, `inputs`, `i2c`, or `wifi` followed
by Enter.

Build or upload one course lab by selecting its environment:

```bash
/home/stef/.platformio/penv/bin/pio run -e course_gpio
/home/stef/.platformio/penv/bin/pio run -e course_gpio --target upload --upload-port /dev/ttyACM0
```

Return to the course console at any time:

```bash
/home/stef/.platformio/penv/bin/pio run -e seeed_xiao_esp32s3 --target upload --upload-port /dev/ttyACM0
```

## Included firmware environments

| Environment | Demonstrates | Extra hardware |
|---|---|---|
| `seeed_xiao_esp32s3` | Interactive board diagnostics | None |
| `course_gpio` | Input, output, interrupt, debounce | Button or jumper |
| `course_analog` | ADC, calibrated millivolts, PWM, touch | Optional potentiometer |
| `course_i2c` | I2C bus scanner | Optional I2C device |
| `course_uart` | USB-to-UART bridge | Optional 3.3 V UART device |
| `course_wifi_scan` | 2.4 GHz network scan | Antenna recommended |
| `course_web` | Self-contained access point and web UI | Antenna recommended |
| `course_ble` | BLE UART-style GATT service | Phone/PC with BLE |
| `course_freertos` | Dual-core tasks and a queue | None |
| `course_storage` | Persistent Preferences/NVS | None |
| `course_sleep` | Deep sleep, timer wake, RTC memory | None |
| `course_sense_mic` | PDM audio level sampling | Sense expansion board |
| `course_sense_camera` | JPEG camera capture | Sense expansion board |
| `course_sense_sd` | FAT32 microSD read/write | Sense expansion + card |

All source examples are in [`src/examples`](src/examples).
