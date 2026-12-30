# Measuring authenticity

The reference is the centered dialogue request in a specified HoB NTSC 1.0
build. Record the commit, asset revision, emulator and audio backend versions,
output rate, stereo mode, room reverb, initial sequence state and random inputs.
Silence unrelated audio. Keep captures local.

| Level | Evidence |
| --- | --- |
| Functional | Correct ID, sample selection, start, stop and retrigger |
| Musical | Note onset, duration, pitch trajectory, envelope and layer timing |
| Acoustic | Matched timbre, channel balance, dynamics, loop joins and decay |
| Digital | Equal PCM with identical input, state and capture point |

Aim for acoustic agreement first. For digital checks capture before host
resampling, volume adjustment or device processing. Compare frame counts,
first differing sample and peak absolute error per channel. Preserve the
original gain. Report any alignment offset separately.

In thread.c the random update uses the OS counter and audio buffer contents.
A waveform pointer can reference program memory. Record these dependencies
before treating two runs as comparable. In 0.8.8, the native SFX path
advances a seeded 32-bit mixer once per completed synthesis task and
feeds that entropy into the original random-call recurrence. This
restores original script branches that depended on audioRandom, but is
not an emulation of the console clock or preceding AI PCM. Test controlled
repeatability and natural variation separately. A fixed seed and identical
stop boundary are necessary for byte comparisons between host runners.
A full dry scan with one seed is not proof of all random branches.

Also render the same event with different host block sizes and compare the
concatenated output. This catches accidental dependence on browser buffering.
No acoustic or digital comparison has been run in 0.0.


## 1.0 evidence

The [release record](release-1.0.md) documents the representative in-game
listening approval and host-side digital regression tests. Host-to-host
PCM equality does not imply PCM equality with the N64 or every gameplay
context. Use the [HoB SFX Viewer](../../../docs/hob/audio-debug.md) for
further controlled comparisons.
