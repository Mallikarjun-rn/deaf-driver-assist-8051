# Proximity Alert System for Deaf Drivers (8051)

## Problem
An embedded system that warns a deaf driver, using visual and haptic
alerts, when a car, object or animal comes too close to the vehicle.

## Design
- Microcontroller: AT89C51 (8051), 11.0592 MHz
- Sensors: 3 x HC-SR04 ultrasonic (Left, Right, Rear)
- Outputs: 3 directional LEDs, vibration motor, buzzer, 16x2 LCD

| Distance | Level | Response |
|---|---|---|
| > 100 cm | Safe | All off |
| 30-100 cm | Warning | Side LED blinks, pulsing vibration |
| < 30 cm | Danger | Side LED solid, continuous vibration, buzzer |

## Pin connections
| 8051 pin | Connected to |
|---|---|
| P1.0 / P1.1 | Left sensor TRIG / ECHO |
| P1.2 / P1.3 | Right sensor TRIG / ECHO |
| P1.4 / P1.5 | Rear sensor TRIG / ECHO |
| P1.6 / P1.7 | LCD RS / EN |
| P2.0-P2.7 | LCD D0-D7 |
| P3.0 / P3.1 / P3.2 | LED Left / Right / Rear |
| P3.3 | Vibration motor (via BC547) |
| P3.4 | Buzzer |

## Block diagram
![Block diagram](images/schematic.png)

## Simulation (Keil uVision)
Proteus was unavailable, so the control logic was verified in Keil by
changing the variables dl, dr, db to simulate sensor distances (cm).

| Case | Port 3 |
|---|---|
| Safe | 0x00 |
| Warning | 0x09 |
| Danger | 0x1C |

![Safe](images/safe.jpg)
![Warning](images/warning.jpg)
![Danger](images/danger.jpg)

## Possible loophole
Ultrasonic sensors have a narrow beam and limited range, so soft or
angled objects (a person in thick clothes, an animal) may reflect too
little sound and go undetected. There is no front sensor, blind zones
exist between sensors, only distance is measured (not approach speed),
and rain, noise or a dirty sensor can cause false readings. Fixes: add a
front sensor, fuse radar or camera data, calculate approach speed, and
add a sensor self-test.

## How embedded systems help people with disabilities
- Hearing: hearing aids, cochlear implants, vibrating alert wearables,
  flashing-light alarms, speech-to-text
- Vision: smart canes, screen readers, talking GPS, braille displays
- Mobility: powered wheelchairs, smart prosthetics, exoskeletons
- Health and daily life: insulin pumps, pacemakers, voice-controlled
  home automation, eye-tracking communication devices