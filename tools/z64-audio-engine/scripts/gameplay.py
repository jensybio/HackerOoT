"""Reviewed timing profiles, separate from the SFX catalog and engine defaults."""
from elf_reader import require

# (native rhythm profile, label, nominal held duration, supported IDs)
FOOTSTEPS = frozenset(range(0x0800, 0x080A)) | {0x080F}
PRESETS = {
    "child-walk": (1, "Child Link · Walk (speed 2)", None, FOOTSTEPS),
    "child-run": (2, "Child Link · Run (speed 5.5)", None, FOOTSTEPS),
    "adult-walk": (3, "Adult Link · Walk (speed 2)", None, FOOTSTEPS),
    "adult-run": (4, "Adult Link · Run (speed 6)", None, FOOTSTEPS),
    "horse-walk": (5, "Mounted horse · Walk", None, {0x2803}),
    "horse-trot": (6, "Mounted horse · Trot", None, {0x2804}),
    "horse-gallop": (7, "Mounted horse · Gallop", None, {0x2804}),
    "foal-walk": (8, "Young Epona · Walk", None, {0x2842}),
    "foal-trot": (9, "Young Epona · Trot", None, {0x2843}),
    "foal-gallop": (10, "Young Epona · Gallop", None, {0x2843}),
    "dodongo-walk": (11, "Dodongo · Walk", None, {0x3800}),
    "dodongo-breath": (0, "Dodongo · Breath", .95, {0x3858}),
    "dodongo-fire": (0, "Dodongo · Fire", .75, {0x3802}),
    "grotto-exit": (0, "Grotto exit · Approximate", 1.0, {0x5805}),
    "hob-link-warp": (0, "HoB Link Warp", 1.0, {0x5805}),
}


def resolve(ident, preset):
    if preset is None:
        return 0, None
    require(isinstance(preset, str) and preset in PRESETS, "Unknown gameplay preset")
    profile, _, duration, ids = PRESETS[preset]
    require(ident in ids, "Gameplay preset does not match SFX ID")
    return profile, duration


def task_stop(stop, duration, rate, frames):
    # Held gameplay durations begin at the original request task (4).
    return (round(stop * rate / frames) if stop is not None else
            4 + round(duration * rate / frames) if duration is not None else 0)


def options(ident):
    return [{"key": key, "label": label, "duration": duration}
            for key, (_, label, duration, ids) in PRESETS.items() if ident in ids]
