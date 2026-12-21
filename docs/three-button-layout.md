# Three-button control mapping

## Fire button
- Click: fire one shot in Single Shot mode.
- Hold: behavior depends on selected mode:
  - Full Auto: continuous fire while held.
  - Charge Shot: charge while held; release to fire.
  - Recharge Shot: fire once, then wait through cooldown.
  - Burst Fire: one configured burst per press.
  - Overload: charge while held; release to fire when fully charged.

## Mode button
- Click: advance to the next enabled firing mode.
- Hold: change preset (subject to final prop implementation).

## Reload button
- Click: reload magazine (only when not jammed).
- Hold: clear a jam. The short press is ignored while jammed so the hold can be recognized.

## Clash
- Clears a jam.
- It does not reload.

## Magazine detection
- Clip removed: clip-out effect and optional firing lockout.
- Clip inserted: clip-in effect and magazine/reload behavior as configured.
