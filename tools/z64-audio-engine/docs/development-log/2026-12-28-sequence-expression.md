# 0.6.2 · Sequence expression and timing

The native interpreter executes eight new fixed programs in separate processes.
The existing 0.5.4 timeline controls are bypassed. The same 544-frame clock,
original voice allocation and recompiled RSP continue to render the output.

| Take | Listening cue | Automated check |
| --- | --- | --- |
| 01 | Pitch steps up, down and back to C4 | Q15 rate at each change |
| 02 | Steady onset followed by vibrato | 64 steady steps, then variation above and below center |
| 03 and 04 | Glide to G4 at 80 and 160 BPM | Same endpoint, approximately half the time |
| 05 | Left, softer center, right | Stereo PCM energy in three windows |
| 06 | Lower left voice joined by a higher right voice | Separate channel routes, opposite gain balance and a transposed fifth |
| 07 | Same pitch twice, faster second attack | Font 0 slots 52 and 53 share sample 115 and tuning, with distinct envelope and decay metadata |
| 08 | Three groups of eight pulses at 80, 160 and 120 BPM | All 24 starts against an independent clock carrying the fractional remainder |

The last take spans 640 tasks (10.88 seconds including silence). CSV instruction
rows identify the actual channel and layer via script state. Voice rows include
both target levels. A voice slot can be reused and is distinct from a channel.

Linux x86-64 passed the eight checks. The instrument switch fixture supports
only a shared sample and tuning. Arbitrary programs, Sequence 0 dispatch,
reverb and comparisons to game captures remain separate work.
