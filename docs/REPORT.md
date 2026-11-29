# Soccerbot — Project Report

**A simple Bluetooth-controlled soccer robot with a custom chassis and front ball guide**

This report is reconstructed from the supplied Arduino sketch, two project photographs, and the owner's description of the build. The project name is retained as **Soccerbot**. No original PDF/report or app project was supplied.

## Overview and purpose

Soccerbot is a manually controlled wheeled robot for moving a ball around a playing surface. The operator uses a mobile app to send movement commands through a Bluetooth connection. The controller drives the left and right sides to move or turn the robot, while a U-shaped front horn helps guide and push the ball.

The build combines four 300 RPM motors, two BTS motor drivers, and a 12 V LiPo battery. Its customized lower base is wooden and its upper deck uses PCB material, as described by the owner. The horn is a passive part of the chassis; the supplied code has no separately actuated kicker.

## Build objectives

The following objectives describe the project as supplied:

- Control a four-wheel robot from a mobile app over Bluetooth.
- Provide forward, reverse, turning, and stop commands.
- Use a customized, sturdy base to carry the motors and electronics.
- Guide and push the ball with a U-shaped front horn.
- Explore speed selection through app commands; the supplied implementation of that feature has a documented bug.

## Components

| Component | Quantity | Recorded detail / source |
| --- | ---: | --- |
| Drive motors | 4 | 300 RPM rating stated by owner; not a measured robot speed |
| BTS motor-driver modules | 2 | Owner-specified driver family; exact part number/ratings not supplied |
| LiPo battery | 1 | Owner describes it as 12 V; capacity/cell count unspecified |
| Bluetooth serial module | 1 | Owner recalls an HC-06-type module; identity not confirmed |
| Arduino-compatible controller | 1 logical controller | Source uses Arduino GPIO/PWM and hardware serial; Uno used for compile validation |
| Wheels | 4 | Visible in photographs |
| Lower chassis | 1 custom assembly | Wooden, strong base as described by owner |
| Upper deck | 1 custom assembly | PCB upper deck as described by owner |
| Front horn | 1 | U-shaped passive guide/pusher, visible in photographs |
| Mobile app | 1 control interface described | App name, source, screenshots, and configuration not supplied |

Wiring, fasteners, spacers, and mounting boards are visible in the photos. No costed bill of materials, exact dimensions, motor current data, or battery-runtime record was supplied.

## Mechanical construction

The lower wooden structure supports the four-wheel platform and provides a firm base. The upper PCB deck supports the control electronics and driver installation. Fasteners and stand-offs secure the layers and the front structure.

The front is shaped into a U-shaped horn with an opening for engaging the ball. The robot's drive motion supplies the pushing force; there is no separate kicking-motor, solenoid, or servo command in the sketch. Exact ball clearance, chassis mass, and material thickness are not provided.

### Overall view

![Overall view of Soccerbot, its wheels, electronics, and U-shaped horn](../assets/images/prototype-overall-view.jpg)

Original filename: `IMG20230314230407.jpg`. The photo shows the customized body, four-wheel layout, front opening, and electronics above the base. It is retained unchanged.

### Front and electronics detail

![Closer view of the front horn, mounting bolts, wiring, and two driver boards](../assets/images/prototype-front-detail.jpg)

Original filename: `IMG20230314230313.jpg`. The driver boards, heatsinks, controller area, wiring, wheels, and layered front structure are visible. The photo alone does not establish the exact Bluetooth model, driver part number, or complete electrical wiring.

## Control architecture

![Reconstructed Soccerbot control architecture](../assets/diagrams/system-architecture.svg)

The operator's mobile app sends commands over Bluetooth. The receiving module presents serial data to the Arduino-style controller, which reads one character at a time at 9600 baud. Four output pins control two logical motor sides. Pairing two physical motors per side is the natural interpretation of the stated four-motor/two-driver build, but the exact power-terminal wiring was not supplied.

The battery supplies the robot's electrical system through wiring and any required regulation/driver arrangement. The diagram is logical, not a verified electrical schematic. Driver enables, current-sense pins, regulated rails, and the Bluetooth module's supply/interface details are not defined in the sketch.

The HC-06-type device described by the owner is the wireless communication module. No obstacle-distance sensor, ball sensor, camera, or autonomous control routine appears in the supplied code.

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

`I` and `G` energize opposite direction inputs on opposite sides. Their comments do not establish curved diagonal movement; actual turning depends on motor polarity and driver wiring. The source labels are preserved without asserting measured trajectories.

### Speed selection intent

Characters `0` through `9` select temporary `power` values 0–9, and lowercase `q` selects 10. Both speed variables use `map(power, 0, 10, 0, 255)`. This expresses an intended eleven-level control scheme, not measured 0–300 RPM wheel feedback.

However, `power`, `speed1`, and `speed2` are local variables inside `control()`. A speed byte assigns `power` for that invocation but does not execute a movement branch. A later movement byte does not assign `power` before `map()` reads it. The selected speed is therefore not persistent and movement calls read an uninitialized value. Both compiled editions report this warning.

The original and organized programs preserve the bug. No claim is made that the supplied sketch reliably implements the intended adjustable-speed behavior.

## Firmware and documentation

The [original sketch](../firmware/original_soccerbot/original_soccerbot.ino) is a byte-identical copy of `soccerbot_finally_speed_controll.ino`. The organized edition groups the same three functions and global declarations into:

- `SoccerbotConfig.h`: four pin assignments and the received byte.
- `soccerbot.ino`: `setup()` and `loop()`.
- `Control.ino`: original speed parsing and movement branches.

The [flow diagram](DIAGRAMS.md#command-flowchart) shows the actual receive/parse/dispatch structure and identifies the speed-state issue. [HARDWARE.md](HARDWARE.md) records the pin map; the [firmware guide](../firmware/README.md) provides commands and build instructions.

## Evidence and limitations

The photos document a constructed robot and the owner confirms the motor, driver, battery, chassis, horn, and app-control details. No measured driving speed, competition result, endurance test, battery-discharge record, or ball-handling dataset was supplied.

Both source editions compile for Arduino Uno. Compilation confirms toolchain compatibility; it does not validate the uninitialized speed behavior, physical direction, driver wiring, or battery system. No hardware was connected during documentation.

Other limits are manual-only operation, no motion feedback, no link-loss stop timeout, no app package or pairing record, and incomplete power/driver wiring details. These are documented without inventing additional sensors or autonomous features.

## Possible improvements

Future firmware work could retain speed in initialized persistent state, initialize all four outputs explicitly, define stop behavior on lost communication, and verify every command against the real motor wiring. Future documentation could add the exact driver/Bluetooth models, power schematic, app configuration, and measured drive/runtime tests.

These are proposals for later work. The current organized copy preserves the supplied implementation for an accurate project record.

## Conclusion

Soccerbot is a simple app-controlled soccer robot built around a customized wooden/PCB chassis, four 300 RPM motors, two BTS drivers, a 12 V LiPo battery, and a U-shaped front horn. The supplied material records the physical build and a compact Bluetooth-command program. This report preserves those details while making the command behavior and known speed-control defect visible to future readers.

[Source notes](SOURCE_NOTES.md) · [Validation](VALIDATION.md) · [Back to overview](../README.md)
