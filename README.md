# ESP32 PIR Intruder Alarm

![C++](https://img.shields.io/badge/C%2B%2B-Arduino-00599C?logo=cplusplus&logoColor=white)
![Arduino](https://img.shields.io/badge/Arduino-ESP32%20core-00878F?logo=arduino&logoColor=white)
![ESP32](https://img.shields.io/badge/ESP32-DevKitC%20V4-E7352C?logo=espressif&logoColor=white)
![Wokwi](https://img.shields.io/badge/Simulated%20in-Wokwi-6C3FC5)

A small intruder alarm for one room. It uses an ESP32, a PIR motion sensor, one ARM/DISARM switch, a red LED, a green LED and a buzzer. Flip the switch ON and the alarm is armed. If the PIR picks up movement, the buzzer starts and keeps going until the switch is flipped OFF.

I built and tested it in Wokwi for the Milestone 1 proof of concept.

## Tech stack

| Area | Technology |
| --- | --- |
| Language | C++ (Arduino) |
| Framework | Arduino core for ESP32 |
| Board | ESP32 DevKitC V4 |
| Simulator | Wokwi |
| Sensor | PIR motion sensor |
| Input | Slide switch (`INPUT_PULLUP`) |
| Outputs | Piezo buzzer (`tone()` / PWM), red and green LEDs with 220 Ω resistors |
| Timing | `millis()`, no `delay()` |
| Design | Finite state machine |
| Debugging | Serial monitor, 115200 baud |

## How it behaves

The alarm has three states: DISARMED, ARMED and ALARM.

```mermaid
stateDiagram-v2
    [*] --> DISARMED : switch OFF at power-up
    [*] --> ARMED : switch ON at power-up
    DISARMED --> ARMED : switch ON
    ARMED --> ALARM : motion
    ARMED --> DISARMED : switch OFF
    ALARM --> DISARMED : switch OFF
```

| State | Green LED | Red LED | Buzzer |
| --- | --- | --- | --- |
| DISARMED | on | off | off |
| ARMED | off | on | off |
| ALARM | off | blinks fast | two-tone siren |

A few things I wanted it to do:

- Once the alarm goes off it stays on, even if the motion stops. Only the switch turns it off.
- The PIR is ignored when disarmed.
- After a reset or power cut it comes back in whatever mode the switch is set to. Nothing is stored, so there is nothing to get corrupted.
- The loop never blocks. The LED blink and the siren (900 Hz and 1300 Hz, swapping every 250 ms) are timed with `millis()`, so the switch and the PIR are read on every pass.
- Every state change is printed to the serial monitor with a timestamp.

The requirements and timing limits (100 ms from motion to buzzer, 100 ms from switch OFF to silence) are in the report.

## Wiring

| Part | ESP32 pin |
| --- | --- |
| PIR OUT (VCC to 5V) | GPIO 27 |
| Slide switch (other side to GND) | GPIO 26 |
| Buzzer (other leg to GND) | GPIO 25 |
| Red LED + 220 Ω | GPIO 14 |
| Green LED + 220 Ω | GPIO 13 |

The switch uses the internal pull-up, so LOW means ON. If yours is wired the other way, flip the `switchOn` check in `loop()`.

## Running it

**In Wokwi:** make a new ESP32 (Arduino) project, paste in `wokwi/sketch.ino` and `wokwi/diagram.json`, and start the simulation. Flip the switch to arm it, then click the PIR sensor to trigger the alarm. Flip the switch back to stop it.

**On a real board:** install the ESP32 board package in the Arduino IDE, wire it up as above, upload `wokwi/sketch.ino`, and open the serial monitor at 115200 baud.

## Files

```text
wokwi/sketch.ino       the firmware
wokwi/diagram.json     the Wokwi circuit
report/                Milestone 1 report
```

## Report

The Milestone 1 report has the use case, requirements, state machine, hardware choices and architecture: [report/milestone-1-report.pdf](report/milestone-1-report.pdf).
