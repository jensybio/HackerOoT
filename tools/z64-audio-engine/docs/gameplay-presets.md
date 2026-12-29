# Gameplay presets (0.8.9)

The SFX engine normally receives a centered request for one canonical SFX
ID. Gameplay mode adds an optional, small caller-side model: it submits
new requests at source-derived times or issues the normal stop command.
It is not a recording or a repetition of an already-rendered PCM buffer.

## Representative locomotion

One nominal NTSC gameplay update represents 1/20 second. Native scheduler
time advances from the first request (task 4) using the sample clock, so
the cadence works at 32 kHz and 22.05 kHz without accumulating rounding
error. All sources use the original SFX manager, sequence and RSP.

| Preset | Source model | Representative speed |
|---|---|---:|
| Child Link walk / run | player gait phase (29, contacts at 10 and 24) | 2 / 5.5 |
| Adult Link walk / run | same phase, adult rate and SFX offset | 2 / 6 |
| Mounted horse walk | 35-frame animation, two contacts, 17 updates per cycle | 3 |
| Mounted horse trot | 29-frame animation, 18 updates per cycle | 4.5 |
| Mounted horse gallop | 24-frame animation, 11 updates per cycle | 8 |
| Young Epona walk | 35-frame animation, two contacts, 24 updates per cycle | 2 |
| Young Epona trot | 29-frame animation, 15 updates per cycle | 4 |
| Young Epona gallop | 24-frame animation, 14 updates per cycle | 6 |
| Dodongo walk | 40-frame animation at 1.125 frames/update, contacts at 21 and wrap | 1.5 |

Link profiles apply to the eleven ordinary footstep surface IDs 0x0800–0x0809
and 0x080F. Adult profiles request ID + 0x80 internally, even though the
adult counterparts are not separately named canonical catalog entries.
The source is `z_player.c` (gait and contacts) and `general.c`
(`func_800F4010`): for speed s up to 6, pitch = 0.9 + 0.2 * s/6,
volume = 0.775 + 0.225 * s/6. The original metal gear layer is eligible
above speed 1.1 on odd audioRandom, with IDs 0x0866/0x0867 and volume
0.3 + 0.7 * s/6. The original sequence may further alter the sound.
The audio entropy itself remains the repeatable 0.8.8 model.

Horse presets use the mounted and young horse animation callers and
locally extracted animation frame counts; trot and gallop share the run
ID. The listed speeds are representative, not a reconstruction of moving
actors, acceleration, changing surfaces, slopes, boots or camera
positions. Contacts are normalized to the first audible request rather
than playing a locomotion startup animation. Dodongo is a representative
constant-speed walk, not a simulation of its AI.

## Held events

| Preset | ID | Request duration |
|---|---|---:|
| Dodongo Breath | 0x3858 | 19 gameplay ticks (0.95 s) |
| Dodongo Fire | 0x3802 | 15 gameplay ticks (0.75 s) |
| Grotto exit | 0x5805 | approximately 1 s |
| HoB Link Warp | 0x5805 | 20 gameplay ticks (1 s) |

Dodongo's animation ranges are 2–20 and 29–43 inclusive. HoB Link Warp
has a 20-tick timer. Grotto exit normally ends with a scene transition,
which can cut all sound; its one-second preview is explicitly approximate.
The distinct boss portal ID (0x2825) is not a grotto exit preset.

Native stop is scheduled relative to request task 4; audible duration
includes sequence latency and the original release/reverb tail. Stop
during rhythmic playback prevents new requests while existing one-shots
and room returns finish; a second Stop cuts the stream. Vanilla and Timed
remain unchanged. No gameplay preset is applied implicitly.

## API and verification

`Engine.stream(id, preset="adult-run", live=True)` is demand-driven.
Finite streams and the diagnostic runner accept the same preset; without
an explicit stop a finite rhythm receives the existing four-second
preview cap. The native packet uses a reserved room-word bit and a
profile word only for rhythmic playback; ordinary packets are unchanged.
Held presets simply supply a native stop task. Preset/ID combinations are
validated before spawning a worker. Source discovery and fixed-seed
asset replay use the original mechanism; the live cache keys include
the rhythm profile.

```sh
make -C tools/z64-audio-engine test-gameplay
python3 tools/sfx-lab/test_lab.py
```

The tests check event ticks, primary and gear IDs, pitch/volume,
both stream implementations against diagnostic PCM, all 44 footstep
combinations, dynamic release at 22050 Hz, long playback and invalid
presets. Listening against gameplay remains the human validation step.
