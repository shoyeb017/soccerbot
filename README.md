# Soccerbot

A Bluetooth-controlled, four-wheel soccer robot with a custom chassis and a U-shaped front horn for guiding and pushing the ball.

![Soccerbot with four wheels, motor drivers, and its U-shaped horn](assets/images/prototype-overall-view.jpg)

## Overview

Soccerbot is driven from a mobile app that sends movement commands over Bluetooth. Four 300 RPM motors provide the drive, two BTS motor-driver modules control the motor sides, and a 12 V LiPo battery powers the platform.

The chassis combines a strong wooden lower base with a PCB upper deck for the electronics. A custom U-shaped horn engages the ball at the front, using the robot's movement to guide and push it.

## Features

- Wireless steering through a Bluetooth mobile app.
- Four-wheel drive with four 300 RPM motors.
- Two BTS motor-driver modules.
- Custom layered wooden and PCB chassis.
- Passive U-shaped front ball guide.
- Compact configuration and control files.

## Hardware

| Component | Configuration |
| --- | --- |
| Drive motors | Four 300 RPM motors |
| Motor drivers | Two BTS modules; exact model unconfirmed |
| Battery | One 12 V LiPo battery |
| Bluetooth | Serial module, believed to be HC-06-type |
| Controller | Arduino-compatible; Uno compilation target |
| Lower base | Custom wooden structure |
| Upper deck | PCB material |
| Ball guide | Custom U-shaped front horn |
| Operator interface | Bluetooth mobile control app |

## Control architecture

![Bluetooth app, controller, drivers, and four-motor platform](assets/diagrams/system-architecture.svg)

The controller reads single-character commands at **9600 baud**. Pins **D3/D5** control the right-side channel and **D6/D9** control the left-side channel.

| Command | Action |
| --- | --- |
| `F` | Forward |
| `B` | Reverse |
| `L` | Left motor pattern |
| `R` | Right motor pattern |
| `S` | Stop |
| `I`, `G` | Additional turning patterns |
| `0`–`9`, `q` | Intended speed selection; see limitation below |

Physical turning direction depends on motor polarity and driver wiring. The [firmware guide](firmware/README.md) provides the complete command and output details.

## Getting started

1. Open [soccerbot.ino](firmware/soccerbot/soccerbot.ino) in Arduino IDE.
2. Keep `Control.ino` and `SoccerbotConfig.h` in the same folder.
3. Select **Arduino Uno** and verify. No external Arduino library is required.
4. Review the [hardware connections](docs/HARDWARE.md) before uploading.

```sh
arduino-cli compile --fqbn arduino:avr:uno firmware/soccerbot
```

## Current limitations

The speed-selection routine uses a local `power` variable that is uninitialized when movement commands are processed. Selected speed is not retained between commands, so adjustable-speed operation is unreliable. The sketch compiles with this warning; the defect remains present in the current firmware.

The robot is manually controlled, with no ball sensing, autonomous navigation, active kicker, or communication-loss stop timeout. Exact driver and Bluetooth models, battery capacity, and app configuration still need documentation.

## Documentation

| Guide | Contents |
| --- | --- |
| [Project details](docs/REPORT.md) | Construction, photographs, operating sequence, and limitations |
| [Diagrams](docs/DIAGRAMS.md) | System architecture and command flow |
| [Hardware](docs/HARDWARE.md) | Pin map, motor patterns, and power connections |
| [Firmware](firmware/README.md) | Commands, speed behavior, and build instructions |
| [Validation](docs/VALIDATION.md) | Compilation results and verification scope |

## Repository structure

```text
assets/images/          Prototype photographs
assets/diagrams/        Control architecture
docs/                   Design, diagrams, and hardware documentation
firmware/soccerbot/     Main sketch, configuration, and control tab
firmware/README.md      Firmware setup and command guide
```
