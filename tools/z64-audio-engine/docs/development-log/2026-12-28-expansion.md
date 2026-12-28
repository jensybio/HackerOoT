# 0.7.5 – Expanded SFX and oscillator demos

## What the tests exercise

The RSP receives eight distinct wave tables with four harmonics each.
Source IDs 128–135 encode the oscillator index plus 128. The ninth entry
in the game pointer table aliases the last waveform. Synthetic sources are
excluded from the sample reverse index. The engine now recognizes separate
identity filter buffers used by concurrent channels. Other filter settings
remain unsupported.

Font 0 drum slots are read through the relocated drum pointer list. The
private packet uses source IDs 192–195 and carries drum pan in the unused
low range byte. The original note interpreter selects pan, tuning and ADSR.
Twelve preload slots share the existing 8 MiB address space with eight live
voices. Each compressed sample now has 640 KiB minus 64 bytes of capacity.
Bound Magma requests ten zones across seven instruments.

## Listening guide

The standalone demo reads the first 64 values of each oscillator from
native data.c. It linearly interpolates at two frames per value, a 250 Hz
cycle rate at 32 kHz. Each example uses the same gain and short fades.
The noise tables repeat too, so the demo illustrates their periodic texture.
These are raw oscillator auditions. The separate SFX suite uses Sequence 0
and the recompiled RSP for the full dry mix.

Rain uses drum 3, Metronome uses drum 1, Sword Charge combines sample 62
with an eighth pulse, and Frog Grow Up uses D_8012EA90. The two message
beeps demonstrate the triangle and sawtooth. Cow Cry first produces PCM
at about 2.77 s. The initial silent window is replayed from the same seed
for 705 tasks so the delayed entry retains its original timing.

## Classified exceptions

- 0x38FE and 0x6840–0x6842 immediately end their channel scripts.
- 0x687C requests empty effect slot 133 in font 0.
- 0x3914, 0x3919 and 0x393B share CHAN_4826. The channel continues into
  layer bytes and reads 126 as a font selector. Both generated native font
  lookup paths check bounds before indexing. These IDs remain blocked.

The empty classification only covers the pinned direct Sequence 0 routes.
Playback in other game contexts and parity with game recordings remain open.

## Linux x86-64 results

The complete scan returned 821 previews ending in silence, 324 with tails,
five empty routes and three blocked selectors. All 1,100 previous previews
retained their status and source sets after relabeling square as wave-3.
The reverse index contained 1,701 unique pairs across 307 samples, of which
156 were shared. Two builds produced identical WAV files for the ten SFX
and nine oscillator auditions.
