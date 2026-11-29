# Soccerbot

A Bluetooth app-controlled, four-wheel soccer robot with a customized chassis and a U-shaped front horn for guiding and pushing the ball.

![Soccerbot with four wheels, driver boards, and its U-shaped front horn](assets/images/prototype-overall-view.jpg)

## Build at a glance

| Part | Build details supplied by the project owner |
| --- | --- |
| Drive motors | Four motors rated at 300 RPM |
| Motor drivers | Two BTS driver modules; exact model not specified |
| Battery | One 12 V LiPo battery; capacity and cell count not specified |
| Wireless control | One Bluetooth serial module, recalled as HC-06-type; exact model unconfirmed |
| User interface | Mobile control app; name and app files not supplied |
| Chassis | Customized strong wooden lower base and PCB upper deck |
| Ball guide | U-shaped horn at the front |

The Bluetooth module carries control commands; it is not an obstacle or ball sensor. The supplied program handles manual movement and an intended speed-selection protocol.

## Explore the project

| Resource | Contents |
| --- | --- |
| [Project report](docs/REPORT.md) | Purpose, construction, both original photos, operating sequence, commands, and source findings |
| [Diagrams](docs/DIAGRAMS.md) | Reconstructed system architecture and command-flow diagram |
| [Hardware and connections](docs/HARDWARE.md) | Code-derived pin map, motor patterns, and unresolved driver/power details |
| [Firmware guide](firmware/README.md) | Command table, speed intent, original/organized code, and build instructions |
| [Original sketch](firmware/original_soccerbot/original_soccerbot.ino) | Byte-identical copy of `soccerbot_finally_speed_controll.ino` |
| [Organized sketch](firmware/soccerbot/soccerbot.ino) | Original program grouped into configuration, setup/loop, and control files |
| [Source notes](docs/SOURCE_NOTES.md) | Provenance, known code issues, and evidence limits |
| [Validation](docs/VALIDATION.md) | Compilation, original-file preservation, image, diagram, and link checks |

## Operation

The app sends individual characters over the Bluetooth serial connection. The controller listens at **9600 baud** and writes four motor-control signals: D3/D5 for the right side and D6/D9 for the left side. Commands include `F`, `B`, `L`, `R`, `S`, `I`, and `G`.

The original code attempts speed levels `0`–`9` and `q`, mapped from 0–10 to PWM 0–255. However, `power` is a local variable and is not initialized on movement-command calls. Speed selection therefore has a real source bug. Both supplied and organized versions preserve it; the [firmware guide](firmware/README.md#speed-selection-intent-and-source-bug) explains the behavior without claiming working persistent speed control.

## Open and compile

Open `firmware/soccerbot/soccerbot.ino` in Arduino IDE with `Control.ino` and `SoccerbotConfig.h` alongside it. Select **Arduino Uno** and choose **Verify**. No external Arduino library is required.

Both editions compile for Uno and report the original uninitialized-speed warning. No board was uploaded or physically tested during documentation.

## Repository layout

```text
Soccerbot/
├── README.md
├── assets/
│   ├── images/                    # Both original photos
│   └── diagrams/                  # Reconstructed system SVG
├── docs/
│   ├── REPORT.md
│   ├── DIAGRAMS.md
│   ├── HARDWARE.md
│   ├── SOURCE_NOTES.md
│   ├── VALIDATION.md
│   └── source-manifest.json
└── firmware/
    ├── README.md
    ├── original_soccerbot/original_soccerbot.ino
    └── soccerbot/
        ├── soccerbot.ino
        ├── SoccerbotConfig.h
        └── Control.ino
```

The report and diagrams are reconstructed from the code, photos, and the owner's build description. No original report, confirmed project date, app package, or license was supplied.
