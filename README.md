# Custom Proffie Blaster

Standalone custom blaster-prop development for Proffieboard V2.2, targeting ProffieOS 8.10.

## Planned features

- Single shot (semi-auto)
- Full auto
- Charge shot
- Recharge shot
- Burst fire
- Overload mode
- Ammunition tracking, magazine reload, clip-in/clip-out effects
- Optional random jam system
- SD-card configuration via `blaster.ini`
- Two-button and three-button control layouts

## Repository status

**Starter/specification files only. This is not yet a flash-ready ProffieOS prop.**

The configuration file is a proposed schema. A matching parser and prop implementation still need to be written and tested against the exact ProffieOS 8.10 source. Do not flash this starter as firmware.

## Hardware target

- Primary board: Proffieboard V2.2
- Firmware target: ProffieOS 8.10
- Both two-button and three-button layouts are planned.
- Shared firing logic is preferred, with separate button-layout prop files.

## SD card

The intended configuration location is the SD card root:

```
SD CARD/
├── blaster.ini
├── font1/
├── font2/
└── ...
```

The custom prop must explicitly load this file. ProffieOS does not automatically interpret these custom settings.

## Important behavior notes

- Charge shot changes fictional sound/visual intensity, not physical electrical output.
- Overload requires reaching a full-charge threshold before firing, then applies a cooldown.
- Two-button layout uses clash as reload. This may require suppressing or reassigning ordinary clash behavior.
- Magazine detection requires a clip-detect input and appropriate wiring.
- Invalid or missing config values must fall back to safe defaults.

See the files in this repository for detailed mode and button specifications.