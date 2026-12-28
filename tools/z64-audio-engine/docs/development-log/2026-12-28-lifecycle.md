# 0.7.6 – SFX playback lifecycle

## Playback policy

Catalog playback starts one centered, flagged request with the game manager.
The runner waits for the bank entry to appear and disappear, all three
synthesis slices to have no active voices, and one complete silent PCM task.
This retains rests inside a sequence and release audio after the manager
has removed its entry. It also keeps the initial delay of Cow Cry.

The default first pass runs for at most 705 tasks (11.985 s). If still
unfinished, a second pass starts from the same seed and requests a stop
near four seconds. The renderer compares all complete PCM tasks before
the stop task. The manager sends the original Audio_StopSfxById command
while the request is live. A release must finish within the same overall
budget. A timeout or divergent replay is an error.

STOP selects a single pass with an explicit stop between 0.1 and 9 s from
the beginning of the file. The nearest task boundary determines which
17 ms task receives the command in its final slice. The end of playback
depends on the original release. A sound that finishes first stays natural.
Stopping before a delayed first note can yield no audible preview.

Fixed-length regression fixtures still control their own playback.
The historical Wind Trap stop now belongs to the layered fixture alone.

## Reports

- natural means the isolated request completed without intervention.
- stopped means a preview stop was sent. This does not prove an infinite loop.
- empty and blocked retain the previous classifications.
- last_audio_s marks the end of the last nonzero stereo frame in the preview.
- stop_s records the scheduled stop slice when a stop was issued.
- preview_s includes release and final silence.
- sources includes active sources from both passes. A late note beyond
  the default preview may therefore appear in shared-with.csv. Individual
  preview traces describe only the saved take.

The game can also refresh unflagged requests or control channels through
gameplay events. These timings apply to the pinned, dry, centered test path.

## Listening guide

Listen through the pauses in Link Sweat Kid, Ship Bell and Cow Cry.
Compare the normal and short versions of Sword Charge, Wind Trap, Rain
and Magma Level. The two versions should begin identically. Magma Level
has a particularly long release. No reverb or artificial fade is added.

## Linux x86-64 verification

All 1,153 catalog entries were checked. There were 944 natural endings,
201 controlled stops, five empty routes and three guarded Cutbody selectors.
The reverse index retained all 1,701 previous links and gained 17, covering
317 samples. The single-ID Wind Trap preview at STOP=1.5 matched the short
listening fixture byte for byte.
