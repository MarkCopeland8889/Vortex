# Implementation queue

The plan review is complete. Development is active. The first local preview is Vortex 0.2.1. Read [the actual results](PROGRESS.md) and [remaining limits](KNOWN_ISSUES.md) before the broader [plan](ROADMAP.md). A checked item covers the stated work only.

## D1 through D4

- [x] Isolate the code and application identity, test a plan checkpoint restore, remove dedicated FL support and pass both build configurations.
- [x] Validate the song model, tempo and meter changes, undo/redo transactions, project save, version checks, SHA-256 media integrity, backups and a separate safe working copy.
- [x] Integrate the clock, native synthesis, step kits and sampled pads, editable piano roll, chords, arpeggiator, arrangement, mixer, sends, recording, sidechain, limiter and stereo, stem and MIDI exports.
- [x] Exercise a real VST3 instrument and effect together, plus all 100 Airwindows effects independently.
- [ ] Test a full song with a musician, a physical microphone and MIDI keyboard. Record the input/output device, buffer, exact latency, peak and any lost notes. Rehearse interruption, reconnect and cancellation without using important recordings.
- [ ] Move media save, decoding and graph preparation off the owner thread. Add a durable transaction journal and streaming capture with crash recovery. Exercise full disk, truncated journal, unplugged storage and failed save. Validate dirty flags and recovery after abnormal exit.
- [ ] Test device changes and multiple rates throughout playback and recording, including loop wraps, pedal held during a device change, punch and restart. Add sample-offset MIDI input timing and multi-channel controls.
- [ ] Finish group latency compensation, per-insert taps, more buses, isolation during solo, reliable live parameter audition, smoother transitions and persistent mixer/workspace layout.
- [ ] Complete multitrack clipboard, selection preservation, intermediate gain and plug-in automation, take lanes and remaining editing acceptance cases. Keep the unsupported opaque clipboard payload outside the trusted state path.

## D5 through D7

- [ ] Extend sampler mapping, library search and preview, metadata, asset relinking and licensed content. Add SF2/SFZ and CLAP support after format-specific tests.
- [ ] Expand safe VST3 scanning, explicit path relinking, crash isolation, native editor interactions, auxiliary buses and parameter automation. Test other installed processors individually.
- [ ] Share validated reversible operations with a local MCP adapter. Add consent, review, authorization boundaries and the two provider sessions. Run real account checks only when appropriate.
- [ ] Add the protected browser and opt-in generation with provenance. Complete long-session and clean-machine testing. Check every applicable W, F and U requirement before workstation acceptance.

## Later work

Keep Singularity separate until workstation review. Follow [the synth and production sequence](docs/SequenceLater.md) for S1 through S5 and X1 through X4. Preserve [the complete requirements register](docs/Coverage.md).
