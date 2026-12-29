# 0.8.7 — Sustained playback / SFX Lab 0.2

The 0.8.6 catalog uses flagged SFX IDs and the isolated manager already
plays each at the original single-trigger lifetime. The previous fallback
stopped anything not completed within a bounded observation. Do not infer
indefinite sample loops from that catalog status; the sequence can have
long delays, silent gaps or a long natural ending.

The new opt-in live API uses a task-pull stdin protocol and framed PCM
stdout. Dynamic Stop uses the existing native ManagerStopAt path, at the
next available task boundary (not a browser fade). Source and room state
remain alive through the release. Immediate cancel kills the worker.
Fixed duration remains supported; the existing finite stream and scan
semantics are unchanged.

Live diagnostics retain each unique source once, omit repeated opcode,
voice, I/O and clamp diagnostics, and preserve guards and error markers.
On late asset discovery, a SHA-256 prefix digest replaces an unbounded
list of PCM blocks. The worker must replay the prefix without divergence.
The browser and server use short lookahead; only takes up to 120 seconds
are retained for WAV. This cap is not an engine duration limit.

## Verification (Linux x86-64)

- Ten live/reference PCM comparisons, including a 10.421-second natural
  ending, delayed cow sound, Wind Trap, Warp Hole with Fever Dream,
  variable sample rate, silent routes and the restored enemy route.
- Fixed timed stop and cached replay are byte-identical.
- Wind Trap sounded continuously beyond 60 seconds of synthesis and
  received a stop after 65 seconds, one worker, 48 diagnostic bytes.
  Its first twelve seconds match the old bounded reference.
- Idle worker cancellation and HTTP live release after five seconds,
  timed/normal/silent completion, old compatibility paths and invalid
  request handling passed. JavaScript syntax verified.

The accelerated long test is synthetic time, not 65 seconds of wall time.
Browser playback/latency and macOS listening remain human-verification
items. Cold asset replay can produce a gap if a new asset is requested
late in a long sequence. No live parameter modulation or ROM changes.
