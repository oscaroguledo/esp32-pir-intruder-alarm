# esp32-pir-intruder-alarm

ESP32 intruder alarm with a PIR motion sensor, arm/disarm switch, status LEDs and a two-tone buzzer. A three-state machine (DISARMED, ARMED, ALARM) runs in a single non-blocking loop. Wokwi simulation.

## Behaviour

| State    | Green LED | Red LED        | Buzzer               |
|----------|-----------|----------------|----------------------|
| DISARMED | on        | off            | off                  |
| ARMED    | off       | on             | off                  |
| ALARM    | off       | blinking (4 Hz)| 900/1300 Hz siren    |

```
            switch ON                motion
 DISARMED ───────────▶ ARMED ───────────────▶ ALARM
     ▲                   │                      │
     └──── switch OFF ───┴──────────────────────┘
```

- The alarm latches: once triggered it keeps sounding until the switch is turned OFF.
- The switch position at power-up decides the starting state.
- Every state change is logged on the serial monitor (115200 baud) with a timestamp.

## Wiring

| Part              | ESP32 pin | Notes                          |
|-------------------|-----------|--------------------------------|
| PIR sensor OUT    | GPIO27    | VCC to 5V, GND to GND          |
| Slide switch      | GPIO26    | `INPUT_PULLUP`, LOW = armed    |
| Buzzer            | GPIO25    | other leg to GND               |
| Red LED           | GPIO14    | via 220 Ω resistor             |
| Green LED         | GPIO13    | via 220 Ω resistor             |

## Running it

1. Open [wokwi.com](https://wokwi.com) and create a new ESP32 (Arduino) project.
2. Replace `sketch.ino` and `diagram.json` with the files in [`wokwi/`](wokwi/).
3. Start the simulation, flip the switch to arm, then click the PIR sensor to simulate motion.

## Report

The Milestone 1 report (requirements, state-machine model and architecture) is in
[`report/milestone-1-report.pdf`](report/milestone-1-report.pdf).
