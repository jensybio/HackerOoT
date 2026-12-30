# HoB Audio Debug 0.1 — SFX Viewer

The SFX Viewer is a listening reference for Z64 Audio Engine and SFX Lab.
It uses the original in-game audio thread, SFX manager and synthesis pipeline,
not the native tool or pre-rendered wave files.

## Start

Build Hero of Blocks for NTSC 1.0 and boot a settled, ordinary gameplay room.
For the Mac pull/build/play command, see the
[Ares playtest workflow](../../tools/z64-audio-engine/docs/ares-playtest.md).
Open the HoB Debug menu with **L + D-Up**, select **SFX Viewer** and press A.
Entry is rejected while a room is loading, in a message, cutscene, transition,
game over, pause menu, or if audio is resetting. Gameplay is frozen while
the viewer is active, including the restoration period.

| Input | Action |
| --- | --- |
| D-Up / D-Down | Select Bank / SFX ID / Audio Spec / Room Echo |
| D-Left / D-Right | Change value within the selected row |
| Z + D-Left / D-Right | Jump 16 named IDs (within bank) or 16 echo units |
| A | Play selected SFX with selected echo |
| B | Stop source; reverb tail may remain |
| R | Cycle representative test SFX |
| C-Up | Reinitialize current spec (clear old reverb tail) |
| Start | Return to HoB Debug menu |
| L + D-Up | Close debug |

Wait for **Ready** after entering, changing a spec or clearing the tail.
All 18 specs are available. The catalog is from the game's seven SFX
tables, excluding DUMMY entries (1,153 named IDs at this revision).
Spec names come from the same include as SFX Lab. Echo applies to the next
playback. Spec 16 displays its nominal 22050 Hz sample rate; others 32000 Hz.

## Reference listening

Run SFX Lab separately, choose the same ID, spec and echo, and use Full mix.
The in-game viewer plays the actual full output, not isolated Dry or Wet.
Leave time for tails to decay or clear the current spec before repeating.
Keep output volume reasonably comparable. R cycles these IDs in order:

| ID | Name | Focus |
| --- | --- | --- |
| 0x6880 | Zoraban Girl Hello | Sample |
| 0x3900 | Dead Hand Bite | Layers |
| 0x4808 | Decide | Sample-based system SFX |
| 0x4809 | Cursor | Synthetic waveform |
| 0x1801 | Sword Swing | Pitch variation |
| 0x2857 | Wind Trap | Sustain and stop |
| 0x087A | Magic Wind Normal | Multiple components |

For sustained Wind Trap, compare Vanilla playback in SFX Lab, and release
both previews after approximately the same interval. Alternatively select a
four-second Timed preview and press B in-game after about four seconds. For room comparisons use Hello
and Full, spec/echo 0/0, 0/96, 4/96, 7/96, 16/96. Random pitch choices
vary in-game with the real audio clock, unlike the preview's fixed seed.
Compare overall sound, not sample-for-sample identity.

## Isolation and restoration

The graph-thread control module uses the game's original asynchronous heap
reset handshake; it waits for Sequence 0 to be enabled with a valid channel
before allowing playback. Other SFX banks are admission-muted, existing
sounds cleared through the reset, non-SFX sequence starts disabled, stereo
selected and gameplay filters removed. Only the single centered debug
request is admitted. No native engine source extraction, microcode or
synthesis algorithm is modified. The normal audio update path is unchanged
when the viewer is inactive.

On exit, restore the original spec/layout, bank mute mask, stereo/mono/etc.
setting, room and code reverb, filter settings and new-sequence policy.
The previous main BGM or scene nature ambience restarts if applicable;
an exact music cursor, transient sub/fanfare sounds and prior reverb tails
cannot survive heap resets. The game save's audio preferences and scene
configuration are not edited. This is a temporary debug audition mode,
not an authoring or permanent room-settings feature.

## Host regression test

From the repository root:

```sh
cc -std=c99 -Wall -Wextra -Werror -Iinclude tools/z64-audio-engine/tests/test_hob_audio_debug.c -o /tmp/hob-audio-test
/tmp/hob-audio-test
```

The test includes the real viewer and control modules and mocks the N64
audio calls. It checks catalog navigation, entry gate, isolation, reset
handshake gating, playback/retrigger/stop, exit while a reset is pending,
and restored settings/main BGM. It does not replace a real ROM build,
emulator listening or transition/room regression testing.
