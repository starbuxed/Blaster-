# Implementation status

## Current state

This repository currently contains design/specification and configuration starter files only.

Not implemented yet:
- ProffieOS prop header(s)
- Shared firing/mode logic
- SD-card INI parser/loader
- Two-button and three-button event handlers
- Build configuration and compile validation
- Hardware testing on Proffieboard V2.2

## Compatibility assumptions
- Primary target: Proffieboard V2.2
- Firmware target: ProffieOS 8.10
- These assumptions must be checked against the exact ProffieOS checkout before implementation.

## Before firmware can be considered ready
1. Implement the configuration parser using ProffieOS-supported SD-card APIs.
2. Validate config values and supply defaults for missing/invalid values.
3. Implement state transitions for all six firing modes.
4. Reconcile clash-as-reload in the two-button layout with clash and jam recovery.
5. Confirm the physical clip-detect wiring.
6. Compile both variants against the target ProffieOS source.
7. Test on the board before relying on it.

Do not treat this repository's initial files as flash-ready firmware.