# Soccerbot Firmware

Bluetooth serial control for the robot's left and right motor channels. The main sketch uses a configuration header and a separate command-processing tab.

## Build

Open `soccerbot/soccerbot.ino` in Arduino IDE, keeping `Control.ino` and `SoccerbotConfig.h` alongside it. Select **Arduino Uno** and choose **Verify**. No external library is used.

From the Soccerbot project folder:

```sh
arduino-cli compile --fqbn arduino:avr:uno --warnings all firmware/soccerbot
```

The sketch compiles for Arduino Uno with an uninitialized `power` warning. The exact installed controller model needs confirmation. See [VALIDATION.md](../docs/VALIDATION.md) for the build results.

## File layout

- [SoccerbotConfig.h](soccerbot/SoccerbotConfig.h): pin globals and `bt` state.
- [soccerbot.ino](soccerbot/soccerbot.ino): `setup()` and `loop()`.
- [Control.ino](soccerbot/Control.ino): `control()` function.

## Serial commands

The app sends one character at a time over hardware serial at **9600 baud**. There is no diagnostic/status output from the sketch.

| Byte | Behavior |
| --- | --- |
| `F` | Forward pattern |
| `B` | Reverse pattern |
| `R` | Right turn: right side zero, left A active |
| `L` | Left turn: right A active, left side zero |
| `I` | Labeled forward-right; right A and left B active |
| `G` | Labeled forward-left; right B and left A active |
| `S` | Request all four outputs zero |
| `0`–`9` | Assign local `power` 0–9; no movement writes in those branches |
| `q` | Assign local `power` 10; lowercase only |

Movement characters are uppercase. The code does not implement `H`, `J`, lowercase movement letters, an autonomous mode, or a kicking mechanism. Unknown bytes have no motor-write branch; no available byte also leaves outputs unchanged. It has no link-loss stop timeout.

## Speed-selection intent and source bug

Both speed variables use `map(power, 0, 10, 0, 255)`. For valid assigned inputs, the intended integer mapping is:

| Byte | Power | Intended PWM |
| --- | ---: | ---: |
| `0` | 0 | 0 |
| `1` | 1 | 25 |
| `2` | 2 | 51 |
| `3` | 3 | 76 |
| `4` | 4 | 102 |
| `5` | 5 | 127 |
| `6` | 6 | 153 |
| `7` | 7 | 178 |
| `8` | 8 | 204 |
| `9` | 9 | 229 |
| `q` | 10 | 255 |

This is the mapping's intent, not a table of verified movement outputs. `power` is an uninitialized automatic local variable declared each time `control()` is entered. A speed byte initializes it temporarily, but no movement branch runs for that byte. A subsequent `F/B/L/R/I/G` call never assigns it before mapping. Selecting `5` and then sending `F` therefore does not establish a retained half-speed setting in this implementation.

The uninitialized calculation is also reached before the `S` and unknown-byte branches. The stop branch requests zero output, but compile success does not make undefined-variable reads valid. A future fix should use initialized persistent speed state and define how speed updates affect an ongoing movement.

## Hardware interpretation

D3/D5 are named right A/B; D6/D9 are named left A/B. The robot uses two BTS driver modules; terminal names, enables, and current-sense wiring still need confirmation. `I/G` use opposing side-direction inputs and should not be documented as proven diagonal motion. Review the [hardware table](../docs/HARDWARE.md#output-patterns) before mapping these patterns to real wheels.

Configure the Bluetooth app to send the command bytes listed above. The specific app and pairing settings still need documentation.
