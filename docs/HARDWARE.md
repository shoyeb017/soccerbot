# Hardware and Connections

## Code-derived pin map

| Uno compile-target pin | Source identifier | Logical control |
| --- | --- | --- |
| D3 | `motorRightA` | Right side, A direction input |
| D5 | `motorRightB` | Right side, B direction input |
| D6 | `motorLeftA` | Left side, A direction input |
| D9 | `motorLeftB` | Left side, B direction input |
| Hardware serial | `Serial` at 9600 baud | Bluetooth command stream; D0/RX and D1/TX on the Uno target |

The source does not identify these signals as particular BTS `RPWM`/`LPWM` or enable terminals. Confirm the actual module and terminal mapping. It does not configure driver-enable, current-sense, battery-monitor, or sensor inputs.

## Owner-specified hardware

- Four 300 RPM motors and four wheels.
- Two BTS motor-driver modules; exact model not recorded.
- One battery described as a 12 V LiPo; capacity, cell count and protection details not provided.
- One Bluetooth communication module, recalled as HC-06-type; exact board/model unconfirmed.
- Customized wooden lower base, PCB upper deck, and U-shaped front horn.
- Mobile-app control; app package/name not supplied.

Two motors per side and one driver per side are inferred from the build description and the left/right outputs, not confirmed by a complete wiring schematic. Motor polarity, current limits, module enables, supply regulation, and battery connections need checking against the actual build.

The Bluetooth device provides the communication link. No separate obstacle or ball sensor is shown in the software interface. Do not add a sensor to the bill of materials solely because the owner recalled the HC-06 module imprecisely.

## Output patterns

`P1`/`P2` refer to the two calculated speeds. In the supplied program, movement commands use an uninitialized local speed state, so these are intended patterns rather than validated numeric outputs.

| Command | D3 | D5 | D6 | D9 |
| --- | --- | --- | --- | --- |
| `F` | P1 | 0 | P2 | 0 |
| `B` | 0 | P1 | 0 | P2 |
| `R` | 0 | 0 | P1 | 0 |
| `L` | P1 | 0 | 0 | 0 |
| `I` | P1 | 0 | 0 | P2 |
| `G` | 0 | P1 | P2 | 0 |
| `S` | 0 | 0 | 0 | 0 |

`I`/`G` drive opposite direction inputs across the two sides. The source comments call them forward-right/forward-left, but physical trajectories must be checked rather than inferred from those comments.

`setup()` repeats `pinMode(motorRightB, OUTPUT)` and omits an explicit call for `motorLeftA`. The AVR core used for validation configures a pin as output inside `analogWrite()`, so the omission alone does not establish that the left A output is nonfunctional.

## Construction and missing details

The photos show a layered U-shaped front assembly, wheels, mounting bolts, wiring, a controller area, and two heatsink-mounted driver boards. The owner identifies the lower material as wood and the upper deck as PCB. No PCB/Gerber files, CAD dimensions, motor model, load-current measurements, power schematic, or app pairing/configuration record was supplied.

The battery's reported voltage is not a supply specification for the Bluetooth/controller logic. Actual driver and logic rails must follow the installed parts' ratings. The diagrams in this package are logical reconstructions and do not specify a complete battery-to-load harness.

For a future bench check, first confirm supplies, driver enables, motor polarity and pin mapping with wheels lifted. Review the speed-state bug before relying on variable-speed motion, then check every movement/stop command and app-disconnect behavior. No such physical test was performed during documentation.

[Report](REPORT.md) · [Firmware](../firmware/README.md) · [Overview](../README.md)
