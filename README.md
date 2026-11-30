# ESP32 PIR Intruder Alarm

![C++](https://img.shields.io/badge/C%2B%2B-Arduino-00599C?logo=cplusplus&logoColor=white)
![Arduino](https://img.shields.io/badge/Arduino-ESP32%20core-00878F?logo=arduino&logoColor=white)
![ESP32](https://img.shields.io/badge/ESP32-DevKitC%20V4-E7352C?logo=espressif&logoColor=white)
![Wokwi](https://img.shields.io/badge/Simulated%20in-Wokwi-6C3FC5)
![State machine](https://img.shields.io/badge/Design-3--state%20FSM-445E86)
![Serial](https://img.shields.io/badge/Serial-115200%20baud-555555)

A single-room intruder alarm built on an **ESP32**, with a **PIR motion sensor**, an **arm/disarm switch**, **red and green status LEDs** and a **two-tone buzzer**. The behaviour is modelled as a three-state machine (`DISARMED`, `ARMED`, `ALARM`) running in one non-blocking loop, and the whole system is simulated in Wokwi.

Built for EGEN5201F *Embedded Systems Development* (Carleton University), Milestone 1: requirements, modelling and architecture.

---

## Contents

- [Features](#features)
- [Tech stack](#tech-stack)
- [State machine](#state-machine)
- [Hardware and wiring](#hardware-and-wiring)
- [Requirements](#requirements)
- [Getting started](#getting-started)
- [Project structure](#project-structure)
- [How it works](#how-it-works)
- [Report](#report)

---

## Features

- **Arm / disarm with one switch.** ON arms the system, OFF disarms it from any state.
- **Latching alarm.** Motion while armed sets off the alarm, which keeps sounding until the switch is turned OFF, even after the motion stops.
- **Two-tone siren.** The buzzer alternates between 900 Hz and 1300 Hz every 250 ms.
- **Status at a glance.** Green LED = disarmed, solid red = armed, red blinking at 4 Hz = alarm.
- **Recovers after power loss.** The starting state follows the switch position at power-up, so there is no stored setting to corrupt.
- **Non-blocking.** No `delay()` anywhere: inputs are read on every pass of the loop and all timing comes from `millis()`.
- **Logged transitions.** Every state change is printed to the serial monitor with a millisecond timestamp.

---

## Tech stack

| Area | Technology |
| --- | --- |
| Language | C++ (Arduino) |
| Framework | Arduino core for ESP32 |
| Microcontroller | ESP32 DevKitC V4 |
| Simulator | Wokwi (`diagram.json` circuit + `sketch.ino`) |
| Sensor | PIR motion sensor (digital output) |
| Input | Slide switch on `INPUT_PULLUP` |
| Outputs | Piezo buzzer driven by `tone()` (PWM), red and green LEDs through 220 Ω resistors |
| Timing | Non-blocking `millis()` loop |
| Design | Finite state machine |
| Debugging | Serial monitor at 115200 baud |

---

## State machine

```mermaid
stateDiagram-v2
    [*] --> DISARMED : power-up, switch OFF
    [*] --> ARMED : power-up, switch ON
    DISARMED --> ARMED : switch ON
    ARMED --> ALARM : PIR motion
    ARMED --> DISARMED : switch OFF
    ALARM --> DISARMED : switch OFF
```

| State | Green LED | Red LED | Buzzer | PIR |
| --- | --- | --- | --- | --- |
| `DISARMED` | on | off | off | ignored |
| `ARMED` | off | on | off | watched |
| `ALARM` | off | blinking, 4 Hz | 900 / 1300 Hz siren | ignored (alarm is latched) |

---

## Hardware and wiring

| Part | ESP32 pin | Notes |
| --- | --- | --- |
| PIR sensor `OUT` | GPIO 27 | `VCC` to 5V, `GND` to GND |
| Slide switch | GPIO 26 | `INPUT_PULLUP`, LOW = ON (armed) |
| Buzzer | GPIO 25 | other leg to GND |
| Red LED | GPIO 14 | through a 220 Ω resistor |
| Green LED | GPIO 13 | through a 220 Ω resistor |

```
            ┌──────────────────────┐
  PIR OUT ──┤ GPIO27        GPIO25 ├── Buzzer ── GND
   Switch ──┤ GPIO26        GPIO14 ├── 220Ω ── Red LED ── GND
            │               GPIO13 ├── 220Ω ── Green LED ── GND
            │        ESP32         │
            └──────────────────────┘
```

---

## Requirements

The full requirements are in the [report](#report). The Wokwi prototype implements all of the functional requirements.

**Functional**

| ID | Requirement |
| --- | --- |
| FR-1 | Three states: `DISARMED`, `ARMED` and `ALARM`. |
| FR-2 | Switch ON → `ARMED`; switch OFF → `DISARMED` from any state. |
| FR-3 | While `ARMED`, a PIR motion event moves the system to `ALARM` immediately. |
| FR-4 | In `ALARM`, two-tone siren and fast red blink until the switch is turned OFF, even if motion stops. |
| FR-5 | `DISARMED` shows the green LED only and ignores the PIR; `ARMED` shows solid red. |
| FR-6 | At power-up, start `ARMED` if the switch is ON, otherwise `DISARMED`. |

**Timing**

| ID | Requirement | Bound | Type |
| --- | --- | --- | --- |
| TR-1 | Switch change → state change | ≤ 100 ms | Hard |
| TR-2 | PIR motion (while armed) → buzzer on | ≤ 100 ms | Hard |
| TR-3 | Switch OFF → buzzer silent | ≤ 100 ms | Hard |
| TR-4 | Inputs read on every pass of the main loop | ≤ 1 ms per pass | Firm |
| TR-5 | Alarm LED blink and siren tone change | 4 Hz ± 10 % | Soft |

---

## Getting started

### Run in the browser (no hardware)

1. Create a new **ESP32 (Arduino)** project on [wokwi.com](https://wokwi.com) and paste in [`wokwi/sketch.ino`](wokwi/sketch.ino) and [`wokwi/diagram.json`](wokwi/diagram.json).
2. Start the simulation.
3. Flip the slide switch to arm: the red LED turns on.
4. Click the PIR sensor to simulate motion: the siren starts and the red LED blinks.
5. Flip the switch off to silence it.

### Run on a real ESP32

1. Install the [Arduino IDE](https://www.arduino.cc/en/software) and the **esp32 by Espressif Systems** board package.
2. Wire the parts as in [Hardware and wiring](#hardware-and-wiring).
3. Open `wokwi/sketch.ino`, select your ESP32 board and port, and upload.
4. Open the serial monitor at **115200 baud** to watch the state transitions.

> If your switch is wired the other way round, invert the `switchOn` check in `loop()`.

### Example serial output

```
Ready, starting in DISARMED
[    2310 ms] DISARMED -> ARMED
[    6895 ms] ARMED -> ALARM
[   11402 ms] ALARM -> DISARMED
```

---

## Project structure

```text
esp32-pir-intruder-alarm/
├── wokwi/
│   ├── sketch.ino       Firmware: pins, state machine, LED and siren output
│   └── diagram.json     Wokwi circuit: ESP32, PIR, switch, buzzer, LEDs, resistors
├── report/
│   └── milestone-1-report.pdf   Milestone 1 report
└── README.md
```

---

## How it works

Each pass of `loop()` does three things:

1. **Read inputs:** the switch (`LOW` = ON) and the PIR output (`HIGH` = motion).
2. **Step the state machine:** switch OFF forces `DISARMED`; switch ON moves `DISARMED` to `ARMED`; motion while `ARMED` moves to `ALARM`. `setState()` records the entry time and logs the transition.
3. **Drive outputs from the state:** the time since entering the state (`millis() - enteredAt`) sets the 4 Hz LED blink and picks the siren note. `tone()` / `noTone()` are only called when the note actually changes, so the PWM is not restarted on every pass.

Because nothing blocks, every pass reads both inputs, which is how the design meets the 100 ms reaction limits above.

---

## Report

The Milestone 1 report covers the use case, requirements, state-machine model, hardware selection and architecture:
[`report/milestone-1-report.pdf`](report/milestone-1-report.pdf).

---

**Author:** Oscar Oguledo · [GitHub](https://github.com/oscaroguledo)
