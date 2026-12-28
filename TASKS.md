# Implementation queue

## Edition history

- [x] Preserve all recorded editions through 0.5.0 with their source tags, change notes, private draft builds and file checks. Verify downloads from the private archive.
- [ ] Repeat the [archive and restore checks](docs/ARCHIVE.md) for each new edition after updating its source and release notes.

## Vortex 0.5.0

- [x] Open and save protected copies of 0.4 songs. Merge adjacent project listings, registrations and performance presets.
- [x] Integrate Singularity with track choice, live audition, embedded snapshots, macros, role metadata, undo and rendering.
- [x] Add held-set Arp, two Legato modes, VORTEX EQ and VORTEX Dynamics. Retain the old detector on saved 0.4 routes.
- [x] Exercise generated fixtures and compare the released 0.4 demo with a 0.5 upgrade and bounce.
- [ ] Listen under normal live recording and mixing loads with physical audio and MIDI devices. Quantify input-to-output latency and spectral behavior in the low bass. Track remaining flagship acceptance separately.

## Singularity listening study

- [x] Create a separate build with playable keyboard, eight source families, role-aware takes, editable MIDI, WAV/MIDI output, local sessions and reproducible comparison files.
- [x] Add original sound studies and [a scoped evidence register](docs/SingularityStudy.md).
- [ ] Compare on speakers, headphones and MIDI hardware. Record human feedback against the ten briefs and replace synthetic stand-ins where a specific recording is required.
- [ ] Complete the missing host checks through D7. The owner authorized native 0.5 integration ahead of formal acceptance. Continue with sample-accurate host controllers, reference spectra, automation and the full sound-design tool contract.

The current preview is Vortex 0.5.0. See [verification](docs/Verification.md) for measured results and [open limits](KNOWN_ISSUES.md) for remaining decisions.

## 0.4 implementation

- [x] Isolate written and sounding pitch, preserve retriggers, capture generated attacks, group record quantization and pedal release.
- [x] Add the new song format, global and project preset storage, independent Times, timeline cycling, rate bars and advanced editors.
- [x] Add the sampler grid, waveform editing and curves, pad audio transfer, group drops, insert moves, automation clipboard and the two rulers.
- [x] Exercise current-format save, restart, identical export and post-reopen editing. Check Vital in separate processes. Stage independent Windows output.
- [ ] Complete the wall-clock stress run. Compare late blocks and memory over time. Investigate repeatable deadline misses before claiming reliable heavy sessions.
- [ ] Run a musician session including a real MIDI pedal and keys, a microphone, an actual trackpad and listening with a native editor open. Measure physical latency separately.

The earlier queue below records the broader workstation plan. Supersede older release numbers and keyboard behavior with the [0.4 guide](START-HERE.md).

## D1 through D4

- [x] Isolate the code and application identity, test a plan checkpoint restore, remove dedicated FL support and pass both build configurations.
- [x] Validate the song model, tempo and meter changes, undo/redo transactions, project save, version checks, SHA-256 media integrity, backups and a separate safe working copy.
- [x] Integrate the clock, native synthesis, step kits and sampled pads, editable piano roll, chords, arpeggiator, arrangement, mixer, sends, recording, sidechain, limiter and stereo, stem and MIDI exports.
- [x] Exercise a real VST3 instrument and effect together, plus all 100 Airwindows effects independently.
- [x] Add the Master row, track automation menus, instrument and insert targets, parameter search, master tempo, precision gain controls and independent grids.
- [x] Implement live note dragging, nondestructive overhangs, cursor feedback, multi-track ranges, marquee, note quantization, octave, zoom, transpose, expanded voicing and transport-synced arp.
- [x] Keep the native window on the live instance. Test keyboard, MIDI, transport, state recall and browser focus changes offscreen.
- [x] Preview region moves and both trims, reorder rows at either edge, separate Select and Edit, extend zoom, and share the nonlinear dB taper in both views.
- [x] Follow the chord dot and sliders with click or drag, adjust velocity and transpose live MIDI. Isolate the selected channel for experimental monitoring with device-dependent buffer sizes.
- [x] Defer stopped timeline preparation, exchange live note and audio schedules, reuse compatible processors and persist manual VST3 panel values.
- [x] Time stopped editing and undo capture in generated projects through 65,536 notes. Check limits on dense and sparse IDs.
- [x] Anchor the playhead, keep pad gestures silent without a played key and offer cumulative voicings through all twelve rows.
- [x] Restore held score notes after a seek or monitor change. Check audio with Vital before and after a process restart.
- [x] Preserve working processors when one fails, protect the original song, rescan trusted registrations and reconnect a uniquely matching class.
- [ ] Recheck intermittent channel loss in an affected session with the owner's exact route, selected track, patch and driver. Exercise several listening sessions with hardware and log any unexplained silence.
- [ ] Measure large sessions with the actual audio interface. Exercise 32-sample device buffers on supporting hardware and compare Direct, Track FX and normal monitoring.
- [ ] Test a full song with a musician, a physical microphone and MIDI keyboard. Record the input/output device, buffer, exact latency, peak and any lost notes. Rehearse interruption, reconnect and cancellation without using important recordings.
- [ ] Move media save, decoding and graph preparation off the owner thread. Add a durable transaction journal and streaming capture with crash recovery. Exercise full disk, truncated journal, unplugged storage and failed save. Validate dirty flags and recovery after abnormal exit.
- [ ] Test device changes and multiple rates throughout playback and recording, including loop wraps, pedal held during a device change, punch and restart. Add sample-offset MIDI input timing and multi-channel controls.
- [ ] Finish group latency compensation, per-insert taps, more buses, isolation during solo, reliable live parameter audition, smoother transitions and persistent mixer/workspace layout.
- [ ] Extend the multitrack clipboard and selection preservation, add live automation writing, take lanes and remaining editing acceptance cases. Keep the unsupported opaque clipboard payload outside the trusted state path.

## D5 through D7

- [x] Load two SF2 banks and two SFZ collections. Register 198 LSP classes, Surge XT and Surge XT Effects. Record the additional catalog sources separately.
- [x] Open Files on Sounds with search, folder navigation, pins, and a preview that stays out of the recorded mix. Keep AI at Coming soon.
- [x] Embed WebView2 with independent storage, bookmarks, navigation, expansion and an external browser option. Load Splice's public page while transport advances.
- [ ] Extend sampler mapping, library indexing, metadata, asset relinking and licensed content. Check the remaining articulations and CLAP support.
- [ ] Expand safe VST3 scanning, legacy class recovery after relocation, crash isolation, native editor interactions, auxiliary buses and parameter automation. Test other installed processors individually.
- [ ] Share validated reversible operations with a local MCP adapter. Add consent, review, authorization boundaries and the two provider sessions. Run real account checks only when appropriate.
- [ ] Test hands-on browser focus and media, download cancellation, profile clearing and runtime recovery. Add opt-in generation with provenance. Complete long-session and clean-machine testing. Check every applicable W, F and U requirement before workstation acceptance.

## Later work

Keep Singularity separate until workstation review. Follow [the synth and production sequence](docs/SequenceLater.md) for S1 through S5 and X1 through X4. Preserve [the complete requirements register](docs/Coverage.md).
