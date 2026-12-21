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
- Click: reload magazine.

## Magazine detection
- Clip removed: clip-out effect and optional firing lockout.
- Clip inserted: clip-in effect and magazine/reload behavior as configured.

## Jam recovery
Must remain separate from the reload button action; final gesture needs to be selected during implementation.