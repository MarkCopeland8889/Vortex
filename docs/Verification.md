# Evidence matrix

## Vortex 0.3.3, December 21, 2026

Application source f9fb23a. Tests use synthetic songs and generated input events. Neither a listening session nor the user's affected song was used. The executable has SHA-256 `35A4600F77FA1573775EB2DCB4A8D8C2B5CF4B51B653641F1C62E6E9DE143393`.

| Area | Evidence | Limits |
| --- | --- | --- |
| Build and playback | [Debug](../build/Debug-033.log) and [Release](../build/Release-033.log) passed 4/4. Portable runs passed [100 engine assertions](../build/portable033/results.txt), [81 interface checks](../build/portable033/interface.txt) and [100 Airwindows checks](../build/portable033/bank.txt). | Automated checks on this Windows host |
| Anchor and voicing | [68 performance checks](../build/portable033/performance.txt) include the bar-five position across Space presses, the Cycle conflict, silent dot gestures, held key transitions and growth across all 12 Build rows. | Computer-key simulation. Check performance with a musician. |
| Restoring audio | [Before](../build/Release/baseline-033.txt) the same three transitions returned zero in two passes. [Vital](../build/portable033/vital/vital.txt) and [new process](../build/portable033/vital/vital-reopen.txt) produced audio during both passes after changing monitor mode, resuming, seeking, reloading the engine and pressing a live key. | Vital 1.5.5 on a generated note. Other intermittent problems and device transitions remain possible. |
| Plug-in lookup | [Legacy data with empty registry](../build/Release/cold-033.txt) reproduced the unavailable Vital ID. A real child scan reconnected audio at peak 0.358786. The source and patch stayed unchanged. A new loader found the saved registration. | This demonstrates a possible failure path. It cannot identify which launch directory or file state the original session used. |
| Repair | [34 live editor checks](../build/portable033/live-editor.txt) include Surge XT and LSP behind a missing effect, missing instrument, retained state, blocked incomplete audio export, ambiguous and wrong-role refusal, class relocation and undo. | Native crashes require separate isolation. |
| Inventory | [200 VST3 classes](../build/portable033/catalog/stock.txt), [938 sound choices](../build/portable033/catalog/sounds.txt), [31 Library](../build/portable033/library.txt) and [13 local browser checks](../build/portable033/browser.txt). | Selected renders. No online service validation. |
| Device | [Windows Audio](../build/portable033/device.txt) at 48 kHz, device buffer 480, 201 normal and 101 Direct callbacks, zero late. The Direct pass used 32-sample internal blocks. | Short output-only test with silence sent to the device. No hardware round-trip measurement. |
| Portable | [Staging](../build/Release/package-033.log) checked 7,340 files against source inputs. [Archive](../build/Release/archive-033.log) verified 7,341 entries. A clean extraction omitted StudioData and matched the executable, guide, manifest and Edit preview. Both the [performance](../build/Portable%20check%200.3.3/checks/performance.txt) and [native editor](../build/Portable%20check%200.3.3/checks/live-editor.txt) suites passed from that extraction. | Same machine, writable folder. |

## Previous preview


Local Windows x64 build 0.3.2, December 20, 2026, application source 62a4743. The external plug-in row retains dated evidence from 0.3.0. See [Progress](../PROGRESS.md) for measured results and direct evidence. Read [target workflows](../TESTING.md) separately from the short tests below.

| Capability | Verified in this build | Still to verify or implement |
| --- | --- | --- |
| Files and AI | [31 Library checks](../build/portable032-final/library.txt) across sound selection, search, folder history, pins, preview replacement, cancellation, monitor isolation, AI placeholder, bookmarks and re-opening | Human listening, unavailable network shares, varied file encodings and large folders |
| Browser | [13 local checks](../build/portable032-final/browser.txt) with the actual controller hosted in a hidden Library panel. Live Splice navigation was last checked in 0.3.1. | Actual pointer and focus behavior, sign-in, subscriptions, downloads, permissions and missing runtime |
| Performance controls | [51 gesture and signal checks](../build/portable032-final/performance.txt) cover track reordering, clip edge drops, reverse trim limits, live schedule changes, both note tools, fixed velocity, keyboard shift, the chord dot, gain taper, stock parameter changes and selected-channel isolation. | Live performances at high DPI, extreme tempos, long samples, touchpads, dense sessions and device changes |
| Native UI | [81 simulated input and layout checks](../build/portable032-final/interface.txt). Dashboard and panels rendered offscreen. | Human interaction, focus, high-DPI displays, touch and window shutdown during operations |
| Engine | [100 assertions](../build/portable032-final/results.txt) including ID boundaries, timing, file rejection, audio capture, routing, media integrity, pre-master stems and output decoding | Long arrangements, graph rebuild stress, crash recovery, multi-device operation |
| Stopped editing | [Generated sessions](../build/measure032/summary.csv) at 1,024, 16,384 and 65,536 notes with separate times for committing edits, effect updates, redrawing the studio and starting playback. | Physical input-to-screen delay, very large plug-in states and live recording under load |
| Piano roll | While the mouse is held, timing and rendering change at the same grid boundary. Esc cancels the gesture. Both edges, scroll, offset clips, meter changes, group offsets, save and MIDI export are covered. | Physical pinch, high-DPI drag feedback and large arrangements |
| Live editor | [23 offscreen checks](../build/portable032-final/live-editor.txt) with Surge XT and LSP Compressor Stereo, typing key events, MIDI callback, simulated modal focus, recording, fader edit, bypass, live gain, panel recall after immediate save, deferred timing edits and processor retention | Native preset search fields, keyboard focus on real hardware and concurrent third-party dialogs |
| Stock | 198 LSP classes re-scanned. All 200 VST3 classes loaded and processed short buffers. Two stock editors created. Compressor automation values 0.4 and 0.8 read back. | Per-effect correctness, CPU and long playback |
| Plug-in bank | 100 distinct hashes and probes. Every exposed parameter compared after restore in independent song sessions. | Listening, complex chains, prolonged runtime and latency sweeps |
| VST3 (0.3.0) | Installed Vital and ValhallaFreqEcho together. Child scan, editor creation, parameter state, song recall and bounce. Missing-class recovery tested separately. | Human interaction with native editors, relocated files, aux buses, CLAP and runtime isolation |
| Granite | External key isolation and recovery, latency alignment, bypass, overloaded sample peak | Independent true-peak meter, extreme modulation, dense sessions |
| Recording | Five count-in meters, rolling punch, generated notes, synthetic mono input, channel tap, sample reuse, simulated CC64 sustain | Physical keyboard and microphone recording, long takes, loop modes, interruption recovery |
| Device | [Silent Realtek output](../build/portable032-final/device.txt) at 48 kHz with the only offered device size of 480 samples. Normal and 32-sample processing runs used the same device buffer. | Physical round trip, other devices, actual small device buffers, sustained stress and listening |
| Library | 24 original patches, both GM banks, all 462 SFZ mappings parsed, representative violin, brass and drums rendered, live voice retention, separate offline voice | All velocity layers and articulations, streaming load, third-party content review and extended preview sessions |
| Providers and generation | Pending | Codex, Antigravity, MCP and generation tests with authorized inputs |
| Singularity and X1-X4 | Planned | Separate workstation acceptance, DSP, musical review and production use |

## Editing time on this PC

The [local benchmark](../build/Release/bench032.cpp) used the Release settings with generated instrument tracks, 16 notes per region, one short audio asset on an extra track and one PurestGain insert. The program repeated the same workload on the source before validation tuning (e17e467) and after (62a4743). The comparison isolates the validation change within 0.3.2. It does not measure older releases.

| MIDI tracks | Notes | Note edit in ms | Audio move in ms | Insert value in ms |
| ---: | ---: | ---: | ---: | ---: |
| 8 | 1,024 | 0.306 → 0.043 | 0.290 → 0.024 | 0.316 → 0.026 |
| 32 | 16,384 | 5.32 → 0.54 | 5.38 → 0.57 | 5.51 → 0.55 |
| 64 | 65,536 | 24.17 → 2.57 | 23.62 → 2.66 | 23.01 → 2.76 |

Each cell gives the median of three run medians in milliseconds. Run order was before, after, after, before, before, after. Each run timed 20 note commits, 20 audio commits and 16 insert commits while stopped. For an even number of measurements the benchmark uses the upper middle sample. Each commit includes validation and undo capture. Scroll, mouse input, autosave and audio callbacks are outside these figures. Disk activity from preparing the portable copy could affect elapsed time. See [all runs](../build/measure032/all.csv) and [summary](../build/measure032/summary.csv).

The largest final session took 4.47 ms for a full offscreen redraw at 1450 × 900. The Play action took 0.46 ms to prepare the two edited timelines and queue playback. Rendering the first 256 frames took another 1.37 ms. These are separate measurements. They cannot predict physical input-to-speaker latency or guarantee smooth playback with heavier plug-ins.

## Manual test orders for current and later milestones

- Test the free dot with a held chord and observe transitions on either side of a grid boundary. Compare a fixed-velocity MIDI take before and after Key shift. Test releasing a held note after changing transpose. Check click-to-follow and drag-to-set with a physical mouse. Confirm that Esc restores the previous parameter and that the cursor returns.
- Drag a track past both ends of the list. Trim a reversed sample and try both tools in Piano roll. Check that the full mix returns on exiting Low latency. Listen for stale notes or tails. With a supporting interface compare round trip and dropouts at multiple device sizes.
- Create a project from blank and from each template. Save while playing. Force a test failure, resume from journal in a copy, and fully close without a worker left behind.
- Resize the left and right panels, grab track boundaries, collapse nested folders and move a folder. Try dropping on Master. Compare numbers, IDs, meters and clip bounds. Draw a marquee, duplicate across two compatible tracks, reject an incompatible target and recover the original selection.
- While typing in a text or web field use S and Delete. In keyboard focus, hold a note, shift octave, change focus and release. In arrangement focus split, undo, copy between projects and reject unknown FX state.
- Exercise 3/4, 4/4, 5/4, 6/8 and 7/8, loop wraps, count cancellation, punching, generated chords and arps. Compare event start and end frame logs with playback. Check audio capture on a real device.
- Insert a permitted real VST3, open and close its native editor repeatedly, instantiate the same effect twice, alter one, confirm independent state, automate, save and restore. Repeat tests with a failed scan and a missing plug-in. Validate a true sidechain against explicit acceptance cases.
- Open browser, switch projects, cancel a sample preview, save MIDI and audio, quit during a test download and reopen. Test approved tools in a disposable project. Verify that aborted AI changes do not partially edit a song.

## Test records

Store commit, OS and device identity, rate, block size, channel layout, loaded versions, source fixture hash, random seed, command, outcome, timing, peak, dropout count, artifact path and unresolved exceptions. Record user-approved hardware checks separately. Never claim a previous project's Debug, CDB, Catch2, GUI or live results.
