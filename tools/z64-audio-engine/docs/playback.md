# Playback foundation (0.8.4)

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

## Worker and asset lifetime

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

The 60-second timeout applies per worker, including consumer backpressure.
This is a finite preview interface. Live parameter changes and persistent
native mixer state remain future work.

## Measurement

test-playback compares each cold run and three repeats with the original
offline path, converting only byte order. Warm times are medians. First
signal measures receipt of a nonzero block after opening a request with
an initialized Engine. It excludes building, browser scheduling and
device latency. The worker produces samples faster than playback, so
first signal does not include real-time playback of leading zero blocks.
