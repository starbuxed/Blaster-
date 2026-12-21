# Firing mode specification

## 1. Single Shot
One shot for each trigger press.

## 2. Full Auto
Fires repeatedly while the trigger is held. Stops on trigger release, empty magazine, jam, or other lockout.

## 3. Charge Shot
Holding the trigger builds a charge. Releasing fires at the attained charge level. Short holds produce a normal effect; longer holds produce stronger sound/visual effects up to the configured maximum.

## 4. Recharge Shot
Fires once, then blocks another shot until its cooldown expires.

## 5. Burst Fire
One trigger press starts a burst of the configured number of shots. Default: 3. Stops early if ammunition runs out or the blaster jams.

## 6. Overload
Holding the trigger charges a special overload shot. At full charge, provide a ready indication. Releasing fires the overload effect and starts the overload cooldown. Unlike Charge Shot, Overload requires reaching its full-charge threshold. When the threshold is reached and cooldown is clear, it plays the `full.wav` ready cue; release then fires the overload effect.

## Shared systems
- Magazine ammunition counter.
- Empty-magazine lockout.
- Reload amount and magazine capacity settings.
- Optional clip-out / clip-in detection and effects.
- Optional random jam chance.
- Jam lockout and a separate unjam action.
- Enable/disable each mode from the SD-card configuration.

## Power note
Charge and overload represent stronger fictional blaster effects through sound and LEDs. They do not change physical electrical output.