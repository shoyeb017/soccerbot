# Validation Record

Prepared on **29 November 2026**.

## Arduino compilation

Both editions compile for **Arduino Uno**, `arduino:avr:uno`, using Arduino CLI **1.6.0**, Arduino AVR Boards **1.8.8**, and AVR GCC **7.3.0-atmel3.6.1-arduino7**. No external library is required.

| Edition | Result | Program storage | Global/static RAM |
| --- | --- | ---: | ---: |
| Original supplied sketch | Exit code 0, with warnings | 2,970 / 32,256 bytes | 185 / 2,048 bytes |
| Organized copy | Exit code 0, with warnings | 2,970 / 32,256 bytes | 185 / 2,048 bytes |

With warnings set to `all`, both builds flag **`power` may be used uninitialized**. This is a material application issue, not a clean bill of health for speed control. The board core also reports unused `tag` parameters. The CLI prints a Windows Documents-folder lookup message; compilation still completes successfully.

Build tools and binaries are kept under `.work`, outside `Github Push`. Equal build sizes are not a claim of identical binaries. No further compile is needed merely to inspect the report; commands are provided in the [firmware guide](../firmware/README.md#build).

## Source and documentation checks

The validation script checks:

- All three original files are copied byte-for-byte and match recorded hashes.
- Both photos decode at their original dimensions and are embedded in the report.
- All three original function bodies, comments and global declarations are retained after formatting/scaffolding.
- The SVG system diagram is valid XML, renders, and is visually inspected.
- Local Markdown/image links and heading anchors resolve within `Github Push`.
- Markdown fences/encoding and both main Arduino sketch filenames are valid.

The source speed-state finding is also confirmed by compiler warnings. The installed AVR core's `wiring_analog.c` was inspected to confirm that `analogWrite()` calls `pinMode(pin, OUTPUT)`; the missing explicit D6 setup call is therefore documented accurately for this target.

All source/documentation checks passed. The package contains **15 files**, and **380 local references** resolve across all five prepared projects. The SVG was rendered and visually checked after its layout was finalized.

## Verification limits

No board was connected, no firmware uploaded, and no application simulator, motor, battery, Bluetooth, ball-handling or runtime test was run. Motor rating and chassis construction details come from the owner's description; photos corroborate the assembled layout but do not supply measured performance. The actual app, driver model and Bluetooth-module identity remain unconfirmed.

[Back to overview](../README.md)
