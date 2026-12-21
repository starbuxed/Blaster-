# Custom Proffie Blaster

Custom blaster-prop development for Proffieboard V2.2, using the upstream ProffieOS blaster-prop API as the implementation target.

## Included prop drafts

- `props/blaster_custom_common.h` — shared logic and SD-card config loader.
- `props/blaster_custom_2button.h` — Fire + Mode buttons; hold Mode to reload; clash clears jams.
- `props/blaster_custom_3button.h` — Fire + Mode + dedicated Reload; clash clears jams.
- `blaster.ini` — settings file intended for the SD-card root.

## Planned firing modes

1. Single shot
2. Full auto
3. Charge shot
4. Recharge shot
5. Burst fire
6. Overload

Shared systems include ammo tracking, reload, clip-in/clip-out effects, and optional random jams.

## Integration

Copy the three headers into the ProffieOS `props/` directory. In the ProffieOS config, include exactly one layout:

```cpp
// Two-button
#include "props/blaster_custom_2button.h"

// OR three-button
#include "props/blaster_custom_3button.h"
```

Do not include both variants in the same config.

Place `blaster.ini` in the SD-card root. The custom prop reads it with ProffieOS's `ReadINIFromRootDir("blaster")` API. The file uses flat key/value entries, not INI section headers.

## Hardware and safety notes

- Primary target: Proffieboard V2.2.
- Charge and overload change fictional sound/visual effects only; they do not increase electrical output.
- Overload uses the stock `range.wav` effect slot when fired and the `full.wav` effect slot for its fully-charged ready cue.
- Clip detection requires a correctly wired clip-detect input.
- Two-button layout: hold Mode to reload; clash clears a jam.
- Three-button layout: dedicated Reload button; clash clears a jam.

## Validation status

A GitHub Actions check validates the SD-card configuration schema and numeric ranges. **The firmware itself is not compile-verified.** They have been committed to the repository but have not been compiled against your exact ProffieOS installation or tested on a Proffieboard. Compile and bench-test both variants before flashing. See [implementation status](docs/implementation-status.md).