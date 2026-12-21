#!/usr/bin/env python3
"""Validate the flat blaster.ini schema against the custom Proffie prop."""
from pathlib import Path
import re

root = Path(__file__).resolve().parents[1]
ini_path = root / "blaster.ini"
header_path = root / "props" / "blaster_custom_common.h"

def parse_ini(path):
    values = {}
    for number, raw in enumerate(path.read_text().splitlines(), 1):
        line = raw.split("#", 1)[0].strip()
        if not line:
            continue
        if "=" not in line:
            raise ValueError(f"{path.name}:{number}: expected key = value")
        key, value = (part.strip() for part in line.split("=", 1))
        if key in values:
            raise ValueError(f"{path.name}:{number}: duplicate key {key}")
        values[key] = float(value)
    return values

values = parse_ini(ini_path)
source = header_path.read_text()
registered = set(re.findall(r"CONFIG_VARIABLE2\((\w+),", source))
missing = registered - values.keys()
unknown = values.keys() - registered
if missing or unknown:
    raise SystemExit(f"Config schema mismatch; missing={sorted(missing)}, unknown={sorted(unknown)}")

boolean_keys = [
    "ammo_enabled", "start_full", "mode_single", "mode_full_auto",
    "mode_charge", "mode_recharge", "mode_burst", "mode_overload",
    "jam_enabled", "clip_detection_enabled",
]
for key in boolean_keys:
    if values[key] not in (0, 1):
        raise SystemExit(f"{key} must be 0 or 1")

if not any(values[k] == 1 for k in (
    "mode_single", "mode_full_auto", "mode_charge",
    "mode_recharge", "mode_burst", "mode_overload"
)):
    raise SystemExit("At least one firing mode must be enabled")

ranges = {
    "magazine_capacity": (1, 999),
    "reload_amount": (1, 999),
    "full_auto_rate": (1, 20),
    "charge_min_ms": (0, 600000),
    "charge_max_ms": (1, 600000),
    "charge_levels": (1, 10),
    "recharge_cooldown_ms": (0, 3600000),
    "burst_count": (1, 20),
    "burst_interval_ms": (20, 60000),
    "overload_charge_ms": (1, 600000),
    "overload_cooldown_ms": (0, 3600000),
    "jam_chance_percent": (0, 100),
}
for key, (low, high) in ranges.items():
    if not low <= values[key] <= high:
        raise SystemExit(f"{key} must be between {low} and {high}")

if values["reload_amount"] > values["magazine_capacity"]:
    raise SystemExit("reload_amount cannot exceed magazine_capacity")
if values["charge_max_ms"] < values["charge_min_ms"]:
    raise SystemExit("charge_max_ms must be >= charge_min_ms")

print(f"Validated {len(values)} blaster.ini settings against the prop schema.")
