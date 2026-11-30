# Soccerbot — Design and Operation

A Bluetooth-controlled soccer robot with four 300 RPM motors, a custom wooden/PCB chassis, and a passive U-shaped front ball guide. This guide covers construction, commands, motor output patterns, and firmware limitations.

## Overview and purpose

Soccerbot is a manually controlled wheeled robot for moving a ball around a playing surface. The operator uses a mobile app to send movement commands through a Bluetooth connection. The controller drives the left and right sides to move or turn the robot, while a U-shaped front horn helps guide and push the ball.

The build combines four 300 RPM motors, two BTS motor drivers, and a 12 V LiPo battery. Its customized lower base is wooden and its upper deck uses PCB material, in the custom build. The horn is a passive part of the chassis; the firmware has no separately actuated kicker.

## Build objectives

The project objectives are:

- Control a four-wheel robot from a mobile app over Bluetooth.
- Provide forward, reverse, turning, and stop commands.
- Use a customized, sturdy base to carry the motors and electronics.
- Guide and push the ball with a U-shaped front horn.
- Explore speed selection through app commands; the current implementation of that feature has a documented bug.

## Components

| Component | Quantity | Configuration |
| --- | ---: | --- |
| Drive motors | 4 | 300 RPM motor rating; vehicle speed unmeasured |
| BTS motor-driver modules | 2 | BTS driver family; exact part number and ratings unconfirmed |
| LiPo battery | 1 | 12 V nominal description; capacity and cell count unconfirmed |
| Bluetooth serial module | 1 | Believed to be HC-06-type; exact model unconfirmed |
| Arduino-compatible controller | 1 logical controller | Source uses Arduino GPIO/PWM and hardware serial; Uno used for compile validation |
| Wheels | 4 | Visible in photographs |
| Lower chassis | 1 custom assembly | Wooden, strong base as described by owner |
| Upper deck | 1 custom assembly | PCB upper deck as described by owner |
| Front horn | 1 | U-shaped passive guide/pusher, visible in photographs |
| Mobile app | 1 control interface described | Bluetooth control app; identity and configuration unconfirmed |

Wiring, fasteners, spacers, and mounting boards complete the assembly. Dimensions, motor current, and battery runtime remain to be measured.

## Mechanical construction

The lower wooden structure supports the four-wheel platform and provides a firm base. The upper PCB deck supports the control electronics and driver installation. Fasteners and stand-offs secure the layers and the front structure.

The front is shaped into a U-shaped horn with an opening for engaging the ball. The robot's drive motion supplies the pushing force; there is no separate kicking-motor, solenoid, or servo command in the sketch. Exact ball clearance, chassis mass, and material thickness are not provided.

### Overall view

![Overall view of Soccerbot, its wheels, electronics, and U-shaped horn](../assets/images/prototype-overall-view.jpg)

The photo shows the customized body, four-wheel layout, front opening, and electronics above the base. It is retained unchanged.

### Front and electronics detail

![Closer view of the front horn, mounting bolts, wiring, and two driver boards](../assets/images/prototype-front-detail.jpg)

The driver boards, heatsinks, controller area, wiring, wheels, and layered front structure are visible. The photo alone does not establish the exact Bluetooth model, driver part number, or complete electrical wiring.

## Control architecture

![Soccerbot control architecture](../assets/diagrams/system-architecture.svg)

The operator's mobile app sends commands over Bluetooth. The receiving module presents serial data to the Arduino-style controller, which reads one character at a time at 9600 baud. Four output pins control two logical motor sides. Pairing two physical motors per side is the natural interpretation of the stated four-motor/two-driver build, but the exact power-terminal wiring needs confirmation.

The battery supplies the robot's electrical system through wiring and any required regulation/driver arrangement. The diagram is logical, not a verified electrical schematic. Driver enables, current-sense pins, regulated rails, and the Bluetooth module's supply/interface details are not defined in the sketch.

The HC-06-type device is the Bluetooth communication module. No obstacle-distance sensor, ball sensor, camera, or autonomous control routine appears in the firmware.

## Working sequence

1. `setup()` configures output pins and starts `Serial` at 9600 baud. Its duplicate right-output setup call and omitted explicit left-A setup call are retained in the archive and organized copy.
2. `loop()` repeatedly calls `control()`.
3. If no serial byte is available, `control()` does not change motor outputs.
4. If a byte is available, the program checks whether it is a speed-selection character, calculates two speed values, and checks its movement-command branches.
5. A supported movement character writes the corresponding four-pin pattern. `S` requests all four outputs at zero.
6. The program waits for later bytes through subsequent loop iterations. It implements no connection-loss timeout or sensor feedback.

The missing explicit left-A `pinMode()` is a setup omission, but the installed AVR core's `analogWrite()` sets its pin to output internally. It should not be interpreted as proof that D6 never operates. The more significant control issue is the local speed variable described below.

## App commands and motor patterns

The following table records the **intended branch patterns**. `P1`/`P2` stand for calculated speed values; they are not reliable defined PWM values on movement-command calls in this source.

| Byte | Original command label | Right A / D3 | Right B / D5 | Left A / D6 | Left B / D9 |
| --- | --- | --- | --- | --- | --- |
| `F` | Forward | P1 | 0 | P2 | 0 |
| `B` | Backward | 0 | P1 | 0 | P2 |
| `R` | Right | 0 | 0 | P1 | 0 |
| `L` | Left | P1 | 0 | 0 | 0 |
| `I` | “Forward right” in source | P1 | 0 | 0 | P2 |
| `G` | “Forward left” in source | 0 | P1 | P2 | 0 |
| `S` | Stop | 0 | 0 | 0 | 0 |

`I` and `G` energize opposite direction inputs on opposite sides. Their comments do not establish curved diagonal movement; actual turning depends on motor polarity and driver wiring. Confirm these patterns against actual wheel motion.

### Speed selection intent

Characters `0` through `9` select temporary `power` values 0–9, and lowercase `q` selects 10. Both speed variables use `map(power, 0, 10, 0, 255)`. This expresses an intended eleven-level control scheme, not measured 0–300 RPM wheel feedback.

However, `power`, `speed1`, and `speed2` are local variables inside `control()`. A speed byte assigns `power` for that invocation but does not execute a movement branch. A later movement byte does not assign `power` before `map()` reads it. The selected speed is therefore not persistent and movement calls read an uninitialized value. Both compiled editions report this warning.

The speed-state defect remains in the current firmware, so adjustable-speed operation is unreliable.

## Firmware and documentation

The [main sketch](../firmware/soccerbot/soccerbot.ino) groups configuration and three functions into:

- `SoccerbotConfig.h`: four pin assignments and the received byte.
- `soccerbot.ino`: `setup()` and `loop()`.
- `Control.ino`: speed parsing and movement branches.

The [flow diagram](DIAGRAMS.md#command-flowchart) shows the actual receive/parse/dispatch structure and identifies the speed-state issue. [HARDWARE.md](HARDWARE.md) records the pin map; the [firmware guide](../firmware/README.md) provides commands and build instructions.

## Evidence and limitations

The assembled robot demonstrates the custom chassis and front ball guide. Driving speed, endurance, battery discharge, and ball-handling performance have not been quantified.

Both source editions compile for Arduino Uno. Compilation confirms toolchain compatibility; it does not validate the uninitialized speed behavior, physical direction, driver wiring, or battery system. Physical drive behavior still requires hardware validation.

Other limits are manual-only operation, no motion feedback, no link-loss stop timeout, no app package or pairing record, and incomplete power/driver wiring details. These are documented without inventing additional sensors or autonomous features.

## Possible improvements

Future firmware work could retain speed in initialized persistent state, initialize all four outputs explicitly, define stop behavior on lost communication, and verify every command against the real motor wiring. Future documentation could add the exact driver/Bluetooth models, power schematic, app configuration, and measured drive/runtime tests.

These improvements remain future work.

## Conclusion

Soccerbot demonstrates app-based steering and passive ball handling on a custom four-wheel platform. Its compact command interface supports manual driving, while persistent speed state, communication-loss behavior, and measured drive performance remain areas for further development.

[Validation](VALIDATION.md) · [Back to overview](../README.md)
