# From first boot to connected systems: XIAO ESP32S3

This is a practical course for the **Seeed Studio XIAO ESP32S3** using
PlatformIO and the Arduino framework. It begins with bare-board experiments,
then moves through wired buses, radio, real-time software, storage, low power,
USB, security, and the optional Sense camera/audio hardware.

The examples target the toolchain installed for this project:

- PlatformIO Core 6.2.0
- Espressif32 platform 8.0.0
- Arduino-ESP32 3.3.12
- XIAO ESP32S3 board definition with 8 MB flash and 8 MB PSRAM
- Native USB CDC serial on `/dev/ttyACM0`

The course console and all labs have been written so they can be compiled
independently. Work in order for a structured course, or jump to the capability
you need.

## Outcomes

By the end, you will be able to:

1. Build, flash, monitor, recover, and debug the board.
2. Use digital I/O, interrupts, PWM, ADC, and capacitive touch safely.
3. connect sensors and controllers over I2C, SPI, and UART.
4. Build Wi-Fi access-point, station, web, BLE, and ESP-NOW systems.
5. Structure concurrent software with FreeRTOS tasks and queues.
6. Persist configuration and design power-aware, wake-driven firmware.
7. Understand native USB, JTAG, OTA, security, camera, audio, and embedded ML.
8. Choose the correct ESP32-S3 peripheral for a real project.

## 0. What this tiny board can do

The XIAO exposes only a subset of the ESP32-S3's pins, but the chip behind them
is a full connected system-on-chip:

| Area | Available capability | Typical use |
|---|---|---|
| Compute | Dual-core 32-bit Xtensa LX7, up to 240 MHz; FreeRTOS | Control loops, filtering, protocol stacks |
| Memory | 8 MB flash, 8 MB PSRAM on the XIAO S3R8 | Firmware, files, frame/audio buffers, ML tensors |
| Radio | 2.4 GHz Wi-Fi 4 and Bluetooth Low Energy 5 | Web/API devices, provisioning, phone control |
| General I/O | 11 header GPIO, interrupts, internal pulls, GPIO matrix | Buttons, LEDs, enables, chip selects |
| Analog/touch | Nine exposed ADC/touch-capable pins | Potentiometers, analog sensors, touch UI |
| Timing/output | LEDC PWM, MCPWM, timers, RMT | Dimming, servos, motors, addressable LEDs, IR |
| Counting | PCNT pulse-count peripheral | Encoders, flow meters, tachometers |
| Buses | I2C, SPI, UART, I2S; TWAI/CAN at chip level | Sensors, displays, GNSS, radios, audio, CAN transceiver |
| USB | Native USB 2.0 full-speed device/OTG plus USB Serial/JTAG | Serial, HID, MIDI, mass storage, debugging |
| Low power | Modem/light/deep sleep, RTC memory, ULP coprocessor | Battery sensors and wake-on-event products |
| Security | Hardware RNG, AES, SHA, RSA, HMAC, secure boot, flash encryption | Authenticated devices and protected firmware |
| Media | Parallel camera/LCD peripheral; optional Sense camera, PDM mic, microSD | Image/audio capture and edge AI |

Important boundaries:

- Wi-Fi is **2.4 GHz only**, not 5 GHz.
- The S3 supports **Bluetooth Low Energy**, not Bluetooth Classic audio/SPP.
- The base XIAO ESP32S3 has no camera, microphone, SD socket, IMU, display, or
  motor driver. Those need the Sense expansion or external hardware.
- USB full-speed is 12 Mbit/s signalling, not USB high-speed.
- Eleven exposed pins means resource conflicts matter. One pin can have many
  possible functions, but generally only one active assignment at a time.

## 1. Electrical rules before code

These rules prevent most damaged boards:

1. GPIO is **3.3 V logic and is not 5 V tolerant**. Level-shift a 5 V signal.
2. Never power a motor, servo, heater, or long LED strip from a GPIO. Use a
   driver/transistor, a suitable external supply, flyback protection for
   inductive loads, and a shared ground.
3. Avoid shorting `3V3`, `5V`, or a driven GPIO to ground.
4. Power off before rewiring. Confirm polarity twice for a LiPo battery.
5. The battery pads are for a qualified single-cell 3.7 V rechargeable LiPo.
   They are not a generic DC input.
6. Attach the supplied external antenna before sustained Wi-Fi/BLE work if your
   board version uses the U.FL antenna connector.
7. Keep leads short for fast SPI, I2S, PWM, and camera signals.
8. On the Sense expansion, GPIO21 is the microSD chip-select and therefore
   conflicts with the base board's user-LED role.

### Pin map used by this repository

| XIAO label | ESP32-S3 GPIO | Common aliases/functions |
|---|---:|---|
| `D0` / `A0` | 1 | ADC, touch |
| `D1` / `A1` | 2 | ADC, touch |
| `D2` / `A2` | 3 | ADC, touch, boot strapping consideration |
| `D3` / `A3` | 4 | ADC, touch |
| `D4` / `A4` | 5 | I2C SDA, ADC, touch |
| `D5` / `A5` | 6 | I2C SCL, ADC, touch |
| `D6` | 43 | UART TX |
| `D7` | 44 | UART RX; default `SS` alias in this board variant |
| `D8` / `A8` | 7 | SPI SCK, ADC, touch |
| `D9` / `A9` | 8 | SPI MISO, ADC, touch |
| `D10` / `A10` | 9 | SPI MOSI, ADC, touch |
| user LED | 21 | active-low: `LOW` is on |
| BOOT button | 0 | download-mode strapping pin |

Prefer Arduino names such as `D4`, `SDA`, `SCL`, `TX`, and `LED_BUILTIN` in
portable application code. Use raw GPIO numbers when a board-specific
peripheral such as the Sense camera requires them.

## 2. Toolchain and daily workflow

The project is already configured in `platformio.ini`. On this machine, use:

```bash
PIO=/home/stef/.platformio/penv/bin/pio
```

The assignment above is optional convenience for your interactive shell. The
following commands show the full executable path so they work as copied.

### Build

```bash
/home/stef/.platformio/penv/bin/pio run
```

### Upload

Close other serial monitors first, then run:

```bash
/home/stef/.platformio/penv/bin/pio run --target upload --upload-port /dev/ttyACM0
```

### Monitor

```bash
/home/stef/.platformio/penv/bin/pio device monitor --port /dev/ttyACM0 --baud 115200
```

Exit the monitor with `Ctrl+C`. After a reset, native USB can disconnect and
reappear; retry the monitor if it exits during a deep-sleep or USB experiment.

### Select a lab

Each example is a named PlatformIO environment. Build, upload, and monitor the
GPIO lab like this:

```bash
/home/stef/.platformio/penv/bin/pio run -e course_gpio
/home/stef/.platformio/penv/bin/pio run -e course_gpio --target upload --upload-port /dev/ttyACM0
/home/stef/.platformio/penv/bin/pio device monitor --port /dev/ttyACM0 --baud 115200
```

The source is in `src/examples/01_gpio_interrupt.cpp`. Change one thing, predict
the effect, build, flash, and measure. That short loop is the heart of embedded
development.

### Recover from a bad program

If a program breaks USB, sleeps immediately, or prevents automatic upload:

1. Hold **BOOT**.
2. Press and release **RESET**.
3. Release **BOOT**.
4. Check `pio device list` because the port may change.
5. Upload the default environment again.

The ROM downloader cannot be erased by a normal sketch.

## 3. Lab: the interactive course console

Source: `src/main.cpp`  
Environment: `seeed_xiao_esp32s3`  
Hardware: board and USB cable only

Flash the default environment, open the monitor, and use:

| Command | Experiment |
|---|---|
| `help` | List commands |
| `info` | Inspect cores, flash, PSRAM, heap, MAC, reset cause, uptime |
| `pins` | Print the board pin map |
| `led on`, `led off`, `heartbeat` | Control the active-low user LED |
| `inputs` | Read D0 ADC and D1 capacitive touch |
| `i2c` | Scan D4/D5 for I2C addresses |
| `wifi` | Scan nearby 2.4 GHz networks without joining |
| `reboot` | Trigger a software reset and inspect its reset cause |

Experiments:

1. Run `info` immediately after power-on and again after `reboot`.
2. Run `inputs` with D0 floating, grounded, and connected to 3V3. A floating
   analog pin is intentionally unstable; never apply more than 3.3 V.
3. Compare D1 touch readings untouched and touched. A reliable threshold lies
   between the two distributions, not at a universal magic value.
4. Run `wifi` with and without the antenna and compare RSSI. RSSI is logarithmic;
   a less-negative number is stronger.

## 4. Lab: digital I/O, interrupts, and debouncing

Source: `src/examples/01_gpio_interrupt.cpp`  
Environment: `course_gpio`

Wire a momentary button:

```text
D1 ---- button ---- GND
```

The firmware enables `INPUT_PULLUP`, so the idle state is HIGH and a press is
LOW. The falling edge invokes a tiny interrupt service routine (ISR). The ISR
only records an event; serial printing and debounce logic run in `loop()`.

Why this pattern matters:

- Mechanical contacts bounce, causing several transitions per press.
- An ISR must be short, deterministic, and non-blocking.
- Variables shared with an ISR are `volatile` and multi-step access is protected
  with a short critical section.
- Interrupts are useful for sparse events. High-rate signals often belong in
  the PCNT, RMT, capture timer, UART, or DMA peripheral instead.

Exercises:

1. Change `kDebounceMs` from 40 to 0 and observe bounce.
2. Change `FALLING` to `CHANGE` and report press/release separately.
3. Replace polling with a FreeRTOS task notification from the ISR.

## 5. Lab: ADC, PWM, and capacitive touch

Source: `src/examples/02_analog_pwm_touch.cpp`  
Environment: `course_analog`

Optional potentiometer wiring:

```text
3V3 ---- outer terminal
D0  ---- wiper
GND ---- other outer terminal
```

The lab reads a 12-bit ADC sample, requests an approximate calibrated millivolt
value, reads touch on D1, and fades the LED with the LEDC PWM peripheral.

Know the limitations:

- ADC readings have chip-to-chip variation, noise, and nonlinearity. Average or
  filter samples, calibrate against known voltages, and do not expect bench-DMM
  accuracy without external hardware.
- The attenuation setting changes measurable range and accuracy.
- PWM is a fast digital waveform, not a true analog voltage. An RC filter can
  turn it into a slow approximate voltage; an external DAC is better when
  precision matters.
- Touch baselines change with enclosure, grounding, humidity, and pad geometry.
  Calibrate at boot and use hysteresis.

Exercises:

1. Map the D0 ADC reading directly to LED brightness.
2. Add an exponential moving average: `filtered += alpha * (raw-filtered)`.
3. Create touch thresholds from a 2-second untouched calibration window.

## 6. Lab: I2C sensors

Source: `src/examples/03_i2c_scanner.cpp`  
Environment: `course_i2c`

Standard wiring:

```text
XIAO D4/SDA ---- sensor SDA
XIAO D5/SCL ---- sensor SCL
XIAO 3V3    ---- sensor VCC (only when the module supports 3.3 V)
XIAO GND    ---- sensor GND
```

The scanner probes addresses `0x01` through `0x7E`. A found address proves that
something acknowledged; it does not identify the exact model.

I2C design rules:

- SDA and SCL are open-drain and require pull-ups, commonly already present on
  breakout boards. Too many modules can make the combined pull-up too strong.
- Every device needs a unique address unless you use an address pin, mux, or a
  separately switched bus.
- Start at 100 kHz. Try 400 kHz only after the bus is reliable.
- A stuck-low line usually means wrong wiring, wrong voltage, a held-reset
  device, or a transaction interrupted mid-byte.

Next step: install the library for your actual sensor, initialize it at the
detected address, check all return codes, and separate sampling rate from print
rate.

## 7. Lab: UART and SPI

### UART bridge

Source: `src/examples/04_uart_bridge.cpp`  
Environment: `course_uart`

```text
XIAO D6/TX ---- external RX
XIAO D7/RX ---- external TX
XIAO GND   ---- external GND
```

The external device must use 3.3 V logic. Cross TX to RX, share ground, and
match baud rate, data bits, parity, and stop bits. This lab turns the XIAO into
a USB-to-UART bridge and is useful for GNSS receivers, telemetry radios, and
other microcontrollers.

For robust protocols, frame messages rather than relying on timing. A practical
frame has a sync marker, length, type, sequence number, payload, and CRC.

### SPI

The standard pins are D8/SCK, D9/MISO, and D10/MOSI. Give each peripheral its
own chip-select GPIO. SPI is faster than I2C and full-duplex, but it has no
standard addressing or discovery. Mode (`CPOL`/`CPHA`), maximum clock, and byte
order come from each peripheral's datasheet.

Minimal transaction pattern:

```cpp
#include <SPI.h>

SPISettings settings(1000000, MSBFIRST, SPI_MODE0);

SPI.begin(SCK, MISO, MOSI);
pinMode(D3, OUTPUT);
digitalWrite(D3, HIGH);

SPI.beginTransaction(settings);
digitalWrite(D3, LOW);
uint8_t answer = SPI.transfer(0x9F);
digitalWrite(D3, HIGH);
SPI.endTransaction();
```

Do not use the snippet alone as firmware; put initialization in `setup()` and
transactions in a function or `loop()`.

## 8. Lab: Wi-Fi discovery and a local web device

### Passive discovery

Source: `src/examples/05_wifi_scanner.cpp`  
Environment: `course_wifi_scan`

This lab needs no credentials. It shows SSID, channel, RSSI, and authentication
mode. Scans temporarily occupy the radio and can disrupt time-critical network
traffic, so schedule them deliberately in a real product.

### Self-contained access point

Source: `src/examples/06_wifi_ap_web_server.cpp`  
Environment: `course_web`

After flashing:

1. Join Wi-Fi `XIAO-Course` with password `learn-esp32`.
2. Open `http://192.168.4.1/`.
3. Toggle the user LED from the page.

This pattern works without a router or internet access. It is excellent for
provisioning, local configuration, field service, and a first control panel.

To convert it into a station device, keep credentials outside version control:

```cpp
#include <WiFi.h>
#include "secrets.h"

WiFi.mode(WIFI_STA);
WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
while (WiFi.status() != WL_CONNECTED) delay(250);
Serial.println(WiFi.localIP());
```

Production network rules:

- Add connection timeouts and a recovery state; never wait forever.
- Use TLS and validate the server certificate for internet APIs.
- Authenticate state-changing endpoints. A device being on a LAN is not
  authentication.
- Rate-limit requests, bound input sizes, and avoid building large `String`
  responses repeatedly.
- Prefer MQTT for brokered telemetry, HTTP/REST for simple request/response,
  WebSocket for a live browser UI, and UDP only when loss is acceptable.
- Wi-Fi and BLE share the same 2.4 GHz radio; coexistence has throughput and
  latency costs.

## 9. Lab: Bluetooth Low Energy

Source: `src/examples/07_ble_uart.cpp`  
Environment: `course_ble`

The firmware advertises `XIAO-BLE-UART` and implements the widely used Nordic
UART Service UUID layout:

- Service: `6E400001-B5A3-F393-E0A9-E50E24DCCA9E`
- RX/write: `6E400002-B5A3-F393-E0A9-E50E24DCCA9E`
- TX/notify: `6E400003-B5A3-F393-E0A9-E50E24DCCA9E`

Use a BLE explorer/UART app on a phone or computer. Subscribe to TX, write to
RX, and send a line through the USB monitor to generate a notification.

BLE mental model:

- Advertising announces a device and a small amount of data.
- A central (usually phone/PC) connects to a peripheral (the XIAO).
- GATT services contain characteristics with read, write, notify, or indicate
  properties.
- Notifications are efficient but unacknowledged at the GATT level; indications
  are acknowledged and slower.
- Pairing/bonding and encrypted characteristics are separate design choices.

For a product, define application-specific binary messages, version them, bound
their size, and add authentication/authorization where actions matter.

## 10. Beyond routers: ESP-NOW

ESP-NOW sends short peer-to-peer frames between ESP devices without an access
point. It is useful for controllers, sensor clusters, and low-latency local
telemetry.

A proper ESP-NOW design needs at least two boards, so it is not one of the
single-board flash labs. Build it in stages:

1. Put both devices in Wi-Fi station mode and print their MAC addresses.
2. Fix both peers to the same Wi-Fi channel.
3. Start with a broadcast discovery packet.
4. Add peers and sequence-numbered unicast data.
5. Track delivery callbacks, loss, duplicates, and stale data.
6. Add encryption and replay protection before sending commands.

ESP-NOW delivery success does not mean an actuator safely completed a command.
Use an application acknowledgement and a timeout/failsafe state.

## 11. Lab: real-time structure with FreeRTOS

Source: `src/examples/08_freertos_queue.cpp`  
Environment: `course_freertos`

One task samples D0 on core 0; another receives `Sample` structs through a queue
and logs them on core 1. The queue provides bounded buffering and ownership
transfer.

Use concurrency when it clarifies independent timing responsibilities, not to
make every function a task.

| Mechanism | Use it for |
|---|---|
| Queue | Copy structured events/data between tasks |
| Task notification | Very lightweight one-to-one signal/counter |
| Event group | Wait for combinations of state flags |
| Mutex | Protect a shared non-ISR resource |
| Semaphore | Count resources or signal ISR-to-task work |
| Software timer | Lightweight deferred periodic callback |

Real-time rules:

- Do not block a high-priority task on logging or network I/O.
- Measure worst-case execution time and stack high-water marks.
- Assign priorities by deadline, not importance in prose.
- Use a queue of immutable messages instead of broad shared mutable state.
- Feed the watchdog by yielding or blocking; a busy infinite loop is a bug.
- Motor control and flight stabilization need bounded timing and independent
  hardware failsafes. Wi-Fi is not a deterministic control link.

Exercise: add a third task that consumes the latest sample and computes a
moving average without printing.

## 12. Lab: persistent storage and filesystems

Source: `src/examples/09_preferences.cpp`  
Environment: `course_storage`

The example increments a boot counter in NVS using the `Preferences` API. Send
`clear` to erase only the `course` namespace.

Choose storage by data shape:

| Storage | Best for | Caution |
|---|---|---|
| RTC memory | Tiny state retained through deep sleep | Lost on power removal |
| Preferences/NVS | Small key/value configuration and counters | Flash wear; schema/version migrations |
| LittleFS | Web assets, logs, certificates, larger files | Partition space and power-loss behavior |
| microSD | Large/removable media and long logs | Sense/external hardware; FAT corruption on bad removal |

Flash has finite program/erase endurance. Do not write a counter on every loop
iteration. Buffer, batch, rotate logs, and save only when state changes or at a
safe interval. For critical configuration, store a version, length, and CRC and
keep a known-good fallback.

## 13. Lab: deep sleep and power architecture

Source: `src/examples/10_deep_sleep.cpp`  
Environment: `course_sleep`

The board prints its RTC-retained wake counter, configures a ten-second timer,
and enters deep sleep. USB disappears while the main CPU is asleep and returns
after wake.

Battery life is a system property:

```text
average current = sum(state current * time in state) / total time
battery hours (idealized) = capacity mAh / average current mA
```

Include regulator quiescent current, sensor current, radio peaks, battery
derating, and self-discharge. A low MCU deep-sleep figure does not help if a
sensor or power LED continuously draws milliamps.

Possible wake sources include RTC timer, selected GPIO, capacitive touch, and
the ULP coprocessor. The ESP32-S3 ULP can sample simple conditions while the
main cores sleep, then wake them only for meaningful events. ULP development is
best done with ESP-IDF when Arduino abstractions are insufficient.

Exercise: add a wake button, print the wake cause, and return to sleep after a
30-second awake timeout.

## 14. Native USB and debugging

The current board definition uses the ESP32-S3's fixed USB Serial/JTAG block for
CDC serial and JTAG. The chip also has a USB OTG peripheral capable of custom
device classes and host mode.

Possible device roles include:

- HID keyboard, mouse, gamepad, and consumer controls
- MIDI
- CDC serial
- Mass storage
- Vendor-specific interfaces and composite devices

USB role changes require different build flags from this project's default
CDC-on-boot setup. Treat HID carefully: a buggy keyboard sketch can type into
the host immediately after connection. Gate output behind a physical button,
delay, or explicit host command and keep the BOOT recovery procedure handy.

For source-level debugging, use the built-in USB JTAG path or an external probe
with OpenOCD/GDB. Breakpoints, backtraces, watchpoints, and task inspection are
more effective than adding print statements to a timing-sensitive loop.

## 15. Optional Sense labs: microphone, camera, and microSD

These examples compile for the base XIAO but need the **Sense expansion board**
to work. Secure the board-to-board connector before powering up.

### PDM microphone

Source: `src/examples/11_sense_microphone.cpp`  
Environment: `course_sense_mic`

The PDM microphone uses GPIO42 for clock and GPIO41 for data. The lab captures
16 kHz, 16-bit mono blocks and prints minimum, maximum, peak-to-peak, and RMS.
From here you can add a DC-blocking filter, windowing, FFT, voice activity
detection, or WAV recording.

### Camera

Source: `src/examples/12_sense_camera.cpp`  
Environment: `course_sense_camera`

The lab initializes the Sense camera pin map and captures one VGA JPEG per
second into PSRAM. Current Sense boards may carry different supported camera
sensors, so use the sensor PID reported at boot and do not assume a single
module revision.

PSRAM makes frame buffers and ML tensors practical, but it is slower than
internal SRAM. Keep time-critical stacks, DMA requirements, and hot data in
internal memory when required by the peripheral/API.

### microSD

Source: `src/examples/13_sense_sd_card.cpp`  
Environment: `course_sense_sd`

Insert a FAT32 microSD card. The example mounts SPI SD with CS on GPIO21,
appends a boot line to `/course.txt`, then reads it back. Close/flush files at
well-defined points; sudden power loss can damage the last update or filesystem.

### Media project progression

1. Record an audio block and calculate its RMS.
2. Write a valid WAV file to microSD.
3. Capture a JPEG and save it with a monotonically increasing filename.
4. Serve a low-rate snapshot over the local web server.
5. Run a small quantized classifier on a resized image or audio feature window.

## 16. Advanced peripherals: when Arduino's common APIs are not enough

The ESP32-S3 GPIO matrix can route many internal peripheral signals to available
pins, subject to electrical and peripheral-specific restrictions.

| Peripheral | Choose it when |
|---|---|
| LEDC | You need general PWM for LEDs, simple servos, tones |
| MCPWM | You need complementary motor PWM, dead time, fault/brake inputs |
| RMT | You need precisely timed pulse trains such as WS2812, IR, DShot-like signalling |
| PCNT | You need hardware pulse/edge counting for encoders or tachometers |
| General timer | You need periodic callbacks or capture scheduling |
| I2S | You need streamed digital audio with DMA |
| LCD/camera | You need parallel pixel input/output |
| TWAI | You need classical CAN with an external 3.3 V CAN transceiver |
| SD/MMC | You need a wider/faster SD interface and have the required pins |
| ULP FSM/RISC-V | You need monitoring while the main CPU sleeps |

For hard real-time motor control, advanced DMA, ULP, secure boot, custom
partitions, or detailed radio tuning, move the project to **ESP-IDF** or call
specific ESP-IDF drivers from Arduino. Arduino is a framework choice, not a
limit on the silicon.

## 17. OTA, security, and product readiness

An over-the-air update system needs more than an upload page:

1. Use an OTA partition table with two application slots and OTA metadata.
2. Authenticate and encrypt the transport.
3. Verify a signed image before booting it.
4. Mark a new image valid only after health checks.
5. Roll back after repeated boot failures.
6. Preserve or migrate configuration schemas deliberately.

Security checklist:

- Never commit Wi-Fi passwords, API keys, or private signing keys.
- Give every device a unique identity/credential where possible.
- Validate certificates and time; do not ship `setInsecure()`.
- Authenticate commands, not just telemetry connections.
- Bound all untrusted lengths and parse formats defensively.
- Disable unused services and development backdoors in production.
- Use secure boot and flash encryption only after studying irreversible eFuse
  effects and proving the complete manufacturing/update/recovery process on
  sacrificial hardware.
- Keep physical actuator failsafes independent of the application/radio path.

Secure boot and release flash encryption can permanently restrict debug and
download paths. They are a product provisioning step, not a casual lab.

## 18. Embedded ML scope

The ESP32-S3 adds vector instructions intended to accelerate signal-processing
and neural-network workloads. With 8 MB PSRAM, the XIAO is well suited to small
quantized models, not desktop-scale generative AI.

A sound pipeline is:

```text
sensor -> fixed-rate capture -> preprocessing -> quantized model
       -> confidence/temporal filtering -> action + telemetry
```

Practical workloads include wake-word/command detection, anomaly detection,
gesture classification, person/object presence, and small image classifiers.

Measure:

- model flash size and tensor-arena memory
- inference time distribution, not only the average
- capture/preprocessing cost
- false-positive/false-negative behavior on real field data
- power and thermal impact

Do not place model inference in a safety-critical control loop unless deadlines
and failure modes are independently bounded.

## 19. Capstones

### A. Battery environmental node

I2C sensor -> filtered samples -> NVS configuration -> Wi-Fi/MQTT publish ->
timer deep sleep. Add a captive setup AP, delivery queue, retry budget, and
battery/current measurements.

### B. Local control panel

Wi-Fi AP + responsive web UI + authenticated commands + Preferences. Add live
WebSocket telemetry and a long-press physical factory-reset gesture.

### C. BLE sensor puck

Calibrated sensor sampling + BLE GATT notifications + connection-state power
management. Add a configuration characteristic and versioned binary messages.

### D. Drone telemetry companion

UART receives a framed flight-controller stream; one task validates and queues
messages; another logs to SD or publishes telemetry. Keep stabilization, motor
arming, and failsafes on the flight controller. The companion must fail silent,
never block the flight bus, and tolerate radio/storage loss.

### E. Sense event camera

ULP/GPIO wake -> camera capture -> local classification -> save interesting
frames -> upload opportunistically -> sleep. Add file rotation, brownout-safe
metadata, and privacy/security controls.

## 20. Debugging ladder

When something fails, climb this ladder rather than changing everything:

1. **Power:** measure 3V3, inspect brownout/reset reason, disconnect heavy loads.
2. **Physical:** inspect orientation, continuity, shared ground, pin labels, and
   voltage levels.
3. **Enumeration:** run `pio device list`; use BOOT/RESET recovery if needed.
4. **Minimal firmware:** flash the default course console and run `info`.
5. **One peripheral:** run the isolated I2C/UART/ADC lab before the full app.
6. **Return codes:** print the exact error code and state transition.
7. **Timing:** reduce bus clock/data rate, add timestamps, look for blocking.
8. **Memory:** inspect free heap/PSRAM, task stacks, fragmentation, and buffer
   ownership.
9. **Concurrency:** reproduce with one task/core, then restore components.
10. **Instrumentation:** use a multimeter, logic analyzer, oscilloscope, and GDB
    as appropriate.

Common symptoms:

| Symptom | Likely checks |
|---|---|
| No `/dev/ttyACM0` | Data cable, USB permissions, BOOT/RESET, `pio device list` |
| Upload timeout | Close monitor, enter ROM bootloader, re-check port |
| Endless resets | Reset reason, supply droop, watchdog, crash backtrace |
| I2C finds nothing | SDA/SCL swap, ground, voltage, pull-ups, address |
| Garbled UART | Baud/format mismatch, TX/RX not crossed, 5 V signalling |
| Weak/unstable radio | Antenna, enclosure, supply peaks, channel congestion |
| ADC jumps | Floating input, source impedance, noise, insufficient averaging |
| Camera init fails | Sense connector, pin map, camera seating, PSRAM/build config |
| SD mount fails | FAT32, card seating, GPIO21 CS conflict, SPI wiring/speed |
| USB disappears | Deep sleep/custom USB firmware; use BOOT recovery |

## 21. Build-all verification

Compile every lab after changing toolchain versions or shared configuration:

```bash
/home/stef/.platformio/penv/bin/pio run \
  -e seeed_xiao_esp32s3 \
  -e course_gpio \
  -e course_analog \
  -e course_i2c \
  -e course_uart \
  -e course_wifi_scan \
  -e course_web \
  -e course_ble \
  -e course_freertos \
  -e course_storage \
  -e course_sleep \
  -e course_sense_mic \
  -e course_sense_camera \
  -e course_sense_sd
```

Compilation proves API compatibility and resource fit. It does not prove wiring,
signal integrity, radio behavior, power stability, or hardware-specific function.

## 22. Official references

- [Seeed Studio XIAO ESP32S3 getting started, specifications, pinout, power, and recovery](https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/)
- [Seeed XIAO ESP32S3 Sense microphone guide](https://wiki.seeedstudio.com/xiao_esp32s3_sense_mic/)
- [Seeed XIAO ESP32S3 Sense camera guide](https://wiki.seeedstudio.com/xiao_esp32s3_camera_usage/)
- [PlatformIO XIAO ESP32S3 board documentation](https://docs.platformio.org/en/latest/boards/espressif32/seeed_xiao_esp32s3.html)
- [Espressif ESP32-S3 datasheet](https://documentation.espressif.com/esp32-s3_datasheet_en.pdf)
- [Arduino-ESP32 API documentation](https://docs.espressif.com/projects/arduino-esp32/en/latest/)
- [ESP-IDF ESP32-S3 programming guide](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/)
- [ESP-NOW Arduino API](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/espnow.html)
- [ESP32-S3 ULP coprocessor guide](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/api-reference/system/ulp.html)
- [ESP32-S3 secure boot v2](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/security/secure-boot-v2.html)
- [ESP32-S3 flash encryption](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/security/flash-encryption.html)

When a blog post conflicts with the board schematic, current framework API, or
official chip documentation, prefer the schematic and version-matched official
documentation.
