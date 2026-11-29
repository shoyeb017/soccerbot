# Source Notes

## Original inputs

| Original file | Preserved copy |
| --- | --- |
| `soccerbot_finally_speed_controll.ino` | [original_soccerbot.ino](../firmware/original_soccerbot/original_soccerbot.ino) |
| `IMG20230314230313.jpg` | [prototype-front-detail.jpg](../assets/images/prototype-front-detail.jpg) |
| `IMG20230314230407.jpg` | [prototype-overall-view.jpg](../assets/images/prototype-overall-view.jpg) |

All three files are copied byte-for-byte. [source-manifest.json](source-manifest.json) records original names, locations, dimensions and SHA-256 hashes. No original PDF/report, app source, circuit, CAD or PCB files were supplied.

## Owner-provided construction details

The owner specifies four 300 RPM motors, two BTS driver modules, one 12 V LiPo battery, one Bluetooth connection module recalled as HC-06-type, mobile-app control, a customized wooden lower base, PCB upper deck and U-shaped front horn. These facts are explicitly attributed to the owner rather than inferred from code alone.

The exact driver/Bluetooth model, battery capacity/cell count, dimensions, material thicknesses and app name remain unspecified. HC-06 is treated as a tentative communication-module identity, not evidence of a separate environmental sensor. The project name is kept simply **Soccerbot** as requested.

## Code findings

| Area | Finding |
| --- | --- |
| Speed state | `power` is local, assigned only for speed bytes, and read uninitialized for movement bytes. The compiler flags this in both editions. |
| Speed retention | No global/static speed setting survives from a numeric byte to a later movement call. Numeric speed commands themselves make no motor writes. |
| Setup | Right-B `pinMode()` repeats; explicit left-A setup is missing. The verified AVR `analogWrite()` implementation sets a used pin to output, so the omission alone does not prove a dead output. |
| Motion labels | `I/G` comments say forward-right/forward-left, while output patterns drive opposite direction inputs on opposite sides. Physical motion is unverified. |
| Stop/link behavior | `S` requests zero outputs. No communications-loss timeout is implemented, and the uninitialized speed calculation precedes stop/unknown dispatch too. |
| PWM versus speed | The intended 0–255 mapping is a command value, not a measured motor RPM or linear travel speed. |
| Feedback/features | No sensors, encoders, status telemetry, autonomous routines or separate kicker control are supplied. |

Both firmware editions preserve these findings. The organization is not a bug-fix release, and no reliable speed-controlled operation is claimed merely because the sketch compiles.

## Organization and diagrams

The organized edition moves the original globals to `SoccerbotConfig.h`, retains `setup()`/`loop()` in the main tab, and places `control()` in `Control.ino`. Its three function bodies, strings/comments and global declarations are compared against the source during validation. Added scaffolding is limited to the header/include, provenance comments and formatting.

The Markdown report, SVG architecture and Mermaid flow/mechanical diagrams are new reconstructions. The SVG's motor pairing is inferred from four motors, two drivers, left/right code and the photos; it is not a verified terminal wiring diagram. The original photographs are unedited.

No project completion date, author/team metadata, competition result, cost or performance measurement is inferred from filenames or the other repository projects. No original license is supplied and none is assigned during conversion.

[Report](REPORT.md) · [Validation](VALIDATION.md) · [Overview](../README.md)
