# Implementation status

## Added first prop implementation draft

- `props/blaster_custom_common.h`: shared firing-mode, ammunition, reload, jam, and SD-card configuration logic.
- `props/blaster_custom_2button.h`: two-button variant; hold Mode to reload; clash clears a jam.
- `props/blaster_custom_3button.h`: three-button variant; click Reload to reload, hold Reload to clear a jam, and clash also clears a jam.
- `blaster.ini`: flat key/value settings file intended for the SD-card root.

## Target and validation

- Intended hardware: Proffieboard V2.2.
- Intended firmware API: upstream ProffieOS blaster prop API.
- Added a GitHub Actions configuration-schema validator for `blaster.ini`; its first run passed.
- Corrected the bullet-count override to match the upstream `Blaster` method signature and added the medium-hold reload/unjam events.
- Overload plays the `full.wav` effect slot once when full charge is reached and the cooldown is clear.
- **Firmware is not yet compile-verified or hardware-tested.** Do not treat it as a flash-ready release.
- Charge mode selects a blast sound variation when available.
- Overload uses the stock `range.wav` effect slot.
- Charge and overload affect fictional sound/effects only, not electrical output.

## Integration notes

Copy the three headers into the ProffieOS `props/` directory. Select exactly one layout header in the ProffieOS config:

- Two buttons: `#include "props/blaster_custom_2button.h"`
- Three buttons: `#include "props/blaster_custom_3button.h"`

Place `blaster.ini` in the SD-card root. The custom prop loads it using ProffieOS's `ReadINIFromRootDir("blaster")` support. The file uses flat key/value entries because the ProffieOS ConfigFile parser does not use INI section headers.

## Required validation before flashing

1. Compile both prop variants against the exact ProffieOS version installed by the user.
2. Confirm the exact button event mapping and physical clip-detect wiring.
3. Test SD-card loading, missing files, and invalid settings.
4. Verify ammo-counter display integration.
5. Verify burst timing, full-auto timing, and jam behavior on hardware.
6. Run the repository's GitHub Actions configuration validator.

Do not treat this first draft as compile-verified firmware.