# Sequence Inspector (SFX Lab 0.5)

A read-only observation of one run using the local project assets. The
Source Inspector remains the union of indexed candidates; this view is
only the sources actually observed under one seed, acoustic spec, mix,
echo and optional gameplay preset.

## Native hooks and evidence

- Generated host interpreter: log actual bytes read, including the
  direct byte reads in the layer note path and variable-length operands.
  Sequence memory is mutable; decoding static ELF bytes would miss
  self-modification. The recorded PC is relative to Sequence 0.
- Generated host playback: at original note allocation, record channel
  and layer ownership plus a per-physical-slot allocation generation.
  Release tails retain that ownership. Before modulation multiplication,
  observe base pitch, vibrato and portamento scales, velocity, envelope,
  envelope state and pan. Capture current channel pitch and layer bend
  only while held. Release uses the original stored note attributes.
- Join by native audio update and physical slot to actual synthesis
  snapshots, source identity, two-part resample flag, gain, left/right
  targets and reverb send. DSP rate is the packed Q15 value times two
  for two-part resampling. Targets are raw engine values, not dB.
  Parameter ranges are summaries of observed updates, not ADSR knob
  values or decibel measurements. A voice allocation is not necessarily
  a new note command (legato can reuse one).
- Runtime operand reads and parameter logs are opt-in for the offline
  diagnostic runner only. Ordinary streaming uses compact tracing;
  no ROM sources or audio math are changed. No persisted PCM is needed.

## Bounds and interpretation

The local API runs at most one analysis concurrently, separate from the
playback slots. It validates parameters and uses the existing bounded
asset discovery and native subprocess timeout. A run uses the selected
stop/preset duration capped at four seconds, followed by observation
through at most seven seconds total. Results report the applied stop
and whether the tail finished; this is never an exhaustive source scan.
The UI discards stale results on target changes.

Instructions are grouped by scope, address, opcode and actual operand
bytes, ordered by first execution. Counts/first/last time are retained.
At most 240 distinct rows and voice allocations per group are shown.
Known unambiguous operands receive human-readable explanations, while
other operands stay raw. Note key is the encoded key before
transposition; short/large note layouts differ. Global sequence
housekeeping is collapsed separately. Times use the original audio
task/subupdate buffer division, not gameplay frames.

No isolated mixed-layer audition, editable knobs, full envelope plot,
complete chronological trace, or complete gameplay relationship graph
in this version. Individual raw source auditions remain available.
