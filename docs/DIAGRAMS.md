# Soccerbot Diagrams

These diagrams were reconstructed from the source, photos, and owner's build description. No original flowchart or electrical schematic was supplied.

## System architecture

![Soccerbot Bluetooth control and two-driver logical architecture](../assets/diagrams/system-architecture.svg)

Four motors and two BTS drivers are owner-confirmed. Grouping two motors per logical side is inferred from the left/right code and chassis layout; exact terminal wiring is not verified. The battery box identifies the reported supply, not a direct wiring connection to every logic component.

## Command flowchart

```mermaid
flowchart TD
    A[Setup pins and Serial at 9600 baud] --> B[Call control]
    B --> C{Serial byte available?}
    C -- No --> B
    C -- Yes --> D[Read one byte into bt]
    D --> E{Byte is 0 through 9 or lowercase q?}
    E -- Yes --> F[Set local power to 0 through 10]
    E -- No --> G[Local power remains uninitialized]
    F --> H[Calculate speed1 and speed2 using map]
    G --> H
    H --> I{Movement byte F B L R I G?}
    I -- Yes --> J[Write selected motor pattern using undefined speed state]
    I -- No --> K{Byte is S?}
    K -- Yes --> L[Request all four motor outputs zero]
    K -- No --> M[No motor output writes]
    J --> B
    L --> B
    M --> B
```

This represents the **supplied code**, including its defect. A speed-selection byte sets a local value but reaches no movement branch. On a later movement call, that value is not retained, so `map()` reads an uninitialized variable. The calculation also occurs before the stop/unknown-byte branches. The chart does not claim reliable runtime behavior from undefined input.

## Mechanical arrangement

```mermaid
flowchart TD
    A[Custom wooden lower base] --> B[Four wheels and four 300 RPM motors]
    A --> C[PCB upper deck]
    C --> D[Controller, Bluetooth interface and two BTS drivers]
    A --> E[U-shaped front horn]
    E --> F[Passive ball guiding and pushing through drive motion]
```

This is a conceptual component relationship, not a dimensioned fabrication drawing. The materials and motor ratings are recorded from the owner's description; the photographs show the constructed assembly.

[Report](REPORT.md) · [Hardware guide](HARDWARE.md) · [Overview](../README.md)
