# Playback (0.8.8)

## Local tool API

Build the game audio assets and the playback target first. Put the engine's
scripts directory on the Python import path and reuse one Engine per local
tool process. Run the iterator off the audio callback thread.

```python
from playback import Engine

engine = Engine()
with engine.stream(0x6880, spec=4, echo=96, mix="full") as stream:
    configure_output(stream.rate, channels=2, format="s16le")
    for block in stream:
        enqueue(block)
```

The consumer supplies configure_output and enqueue. The iterator yields
interleaved stereo signed little-endian 16-bit samples. Each task has
544 frames at 32000 Hz or 368 at 22050 Hz. Preserve leading silence for
authentic timing. The consumer controls pacing and queue length.

Use stream.cancel() from the transport to interrupt the worker. Clear
the consumer queue separately. Always leave the context on the consuming
thread. A scheduled stop (stop=1.5 in seconds) lets the release play out.
After successful exhaustion, stream.sources names observed samples and
synthetic waveforms, and stream.scheduled_stop reports the actual stop time
(or None). Since 0.8.6, stream.silent distinguishes the five verified
source-less routes from a normal sound whose wet output happens to be silent.
Handle ValueError or OS errors even after delivery starts. Reject stale
blocks in the UI when selecting another sound.

## Sustained playback (0.8.7)

Pass live=True to Engine.stream to use the demand-driven native worker.
Without a scheduled stop, this preserves sequence lifetime until completion
or stream.release() from a transport thread. The latter issues the original
manager stop on the next available task (at least task five); the release
and room return continue to completion. A timed live stop accepts 0.1–60
seconds. cancel() remains an immediate interruption for navigation or a
second Stop. An early manual stop may precede the first sample; that is not
a catalog Silent route.

The worker receives one task request on stdin after the initial asset
packet and replies with a completion byte plus a PCM task. The isolated
RSP and CPU state remain alive between tasks. There is no session-duration
timeout; I/O has a per-operation 30-second timeout. The old finite API
remains the default for existing callers and automated scans.

The live path retains only a prefix digest, task counter and a bounded
source/asset plan. On a late asset request the already-delivered prefix is
replayed and hash-checked before any further PCM is emitted. This can
cause a gap on a cold late asset, especially after long playback. Full
per-tick trace is disabled in this mode; unique source and terminal events
remain available. Native trace and sample bounds remain guarded.
The local HTTP service paces output and the browser limits lookahead.
PCM capture for WAV is capped at 120 seconds in SFX Lab only; audio
continues beyond the cap. No live parameter modulation yet.

## Finite worker and asset lifetime

The dedicated rsp_stream build optimizes the C++ runner and recompiled RSP
with -O2 and retains the reference RAM checks. Each request gets isolated
native state. Anonymous temporary files carry input assets and diagnostics.
PCM flows directly through a pipe. Neither a PCM file nor WAV is required.

A cold asset miss triggers a deterministic replay with the additional
sample. Already delivered blocks must match exactly and are skipped.
For unknown durations the first pass holds blocks from just before the
four-second fallback stop until the natural ending is known. A cold
stream can pause while discovering samples or checking duration.
The last 64 successful parameter combinations retain asset references
and stop decisions. Repeats synthesize fresh PCM. After rebuilding assets
or the engine restart the tool process to clear all Python lookup caches.

In finite mode the 60-second timeout applies per worker, including consumer backpressure.
This is a finite preview interface. Live parameter changes and persistent
native mixer state remain future work.

## Measurement

test-playback compares each cold run and three repeats with the original
offline path, converting only byte order. Warm times are medians. First
signal measures receipt of a nonzero block after opening a request with
an initialized Engine. It excludes building, browser scheduling and
device latency. The worker produces samples faster than playback, so
first signal does not include real-time playback of leading zero blocks.

## Seeded playback (0.8.8)

Pass `seed` (0 through 0xffffffff, inclusive) to the stream API or
`--seed` to the CLI. The default remains 0x12345678. The same seed,
settings and task-aligned stop reproduce PCM across demand-driven and
finite runners. SFX Lab supplies its own random seed per take. Asset
discovery replays with the same seed; the bounded plan cache is keyed
by seed. After source completion only, full-rate crossfeed specs 3–6
can also finish after 60 consecutive tasks at or below five signed
16-bit PCM counts; the original short quiet-floor criterion is retained.
This bounds near-silent preview tails without modifying the reverb DSP.
