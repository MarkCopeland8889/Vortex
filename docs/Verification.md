# Evidence matrix

Local Windows x64 build 0.3.1, December 17, 2026, application source 3038a2b. The device and external plug-in rows retain dated evidence from 0.3.0. See [Progress](../PROGRESS.md) for measured results and direct evidence. Read [target workflows](../TESTING.md) separately from the short tests below.

| Capability | Verified in this build | Still to verify or implement |
| --- | --- | --- |
| Files and AI | [31 Library checks](../build/portable031/library.txt) across sound selection, search, folder history, pins, preview replacement, cancellation, monitor isolation, AI placeholder, bookmarks and re-opening | Human listening, unavailable network shares, varied file encodings and large folders |
| Browser | [13 local checks](../build/portable031/browser.txt) with the actual controller hosted in a hidden Library panel. [7 live checks](../build/portable031/splice.txt) including the public Splice homepage while simulated transport advanced. | Actual pointer and focus behavior, sign-in, subscriptions, downloads, permissions and missing runtime |
| Native UI | 81 simulated input and layout checks. Dashboard and panels rendered offscreen. | Human interaction, focus, high-DPI displays, touch and window shutdown during operations |
| Engine | 94 assertions including timing, file rejection, audio capture, routing, media integrity, pre-master stems and output decoding | Long arrangements, graph rebuild stress, crash recovery, multi-device operation |
| Piano roll | While the mouse is held, timing and rendering change at the same grid boundary. Esc cancels the gesture. Both edges, scroll, offset clips, meter changes, group offsets, save and MIDI export are covered. | Physical pinch, high-DPI drag feedback and large arrangements |
| Live editor | 17 offscreen checks with Surge XT and LSP Compressor Stereo, typing key events, MIDI callback, simulated modal focus, recording, fader edit, bypass, live gain and saved state | Native preset search fields, keyboard focus on real hardware and concurrent third-party dialogs |
| Stock | 198 LSP classes re-scanned. All 200 VST3 classes loaded and processed short buffers. Two stock editors created. Compressor automation values 0.4 and 0.8 read back. | Per-effect correctness, CPU and long playback |
| Plug-in bank | 100 distinct hashes and probes. Every exposed parameter compared after restore in independent song sessions. | Listening, complex chains, prolonged runtime and latency sweeps |
| VST3 (0.3.0) | Installed Vital and ValhallaFreqEcho together. Child scan, editor creation, parameter state, song recall and bounce. Missing-class recovery tested separately. | Human interaction with native editors, relocated files, aux buses, CLAP and runtime isolation |
| Granite | External key isolation and recovery, latency alignment, bypass, overloaded sample peak | Independent true-peak meter, extreme modulation, dense sessions |
| Recording | Five count-in meters, rolling punch, generated notes, synthetic mono input, channel tap, sample reuse, simulated CC64 sustain | Physical keyboard and microphone recording, long takes, loop modes, interruption recovery |
| Device (0.3.0) | Silent Realtek output run, 48 kHz and 480 frames per callback | Human listening, other devices and buffer settings |
| Library | 24 original patches, both GM banks, all 462 SFZ mappings parsed, representative violin, brass and drums rendered, live voice retention, separate offline voice | All velocity layers and articulations, streaming load, third-party content review and extended preview sessions |
| Providers and generation | Pending | Codex, Antigravity, MCP and generation tests with authorized inputs |
| Singularity and X1-X4 | Planned | Separate workstation acceptance, DSP, musical review and production use |

## Manual test orders for current and later milestones

- Create a project from blank and from each template. Save while playing. Force a test failure, resume from journal in a copy, and fully close without a worker left behind.
- Resize the left and right panels, grab track boundaries, collapse nested folders and move a folder. Try dropping on Master. Compare numbers, IDs, meters and clip bounds. Draw a marquee, duplicate across two compatible tracks, reject an incompatible target and recover the original selection.
- While typing in a text or web field use S and Delete. In keyboard focus, hold a note, shift octave, change focus and release. In arrangement focus split, undo, copy between projects and reject unknown FX state.
- Exercise 3/4, 4/4, 5/4, 6/8 and 7/8, loop wraps, count cancellation, punching, generated chords and arps. Compare event start and end frame logs with playback. Check audio capture on a real device.
- Insert a permitted real VST3, open and close its native editor repeatedly, instantiate the same effect twice, alter one, confirm independent state, automate, save and restore. Repeat tests with a failed scan and a missing plug-in. Validate a true sidechain against explicit acceptance cases.
- Open browser, switch projects, cancel a sample preview, save MIDI and audio, quit during a test download and reopen. Test approved tools in a disposable project. Verify that aborted AI changes do not partially edit a song.

## Test records

Store commit, OS and device identity, rate, block size, channel layout, loaded versions, source fixture hash, random seed, command, outcome, timing, peak, dropout count, artifact path and unresolved exceptions. Record user-approved hardware checks separately. Never claim a previous project's Debug, CDB, Catch2, GUI or live results.
