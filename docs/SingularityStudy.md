# Singularity listening study

The tests below refer to the standalone study and its historical scope. [Vortex 0.5](Release05.md) now hosts its instrument core in the workstation. [Workstation evidence](Verification.md) records the separate native checks. The remaining factory and expression targets are still open.

The question for this private Windows test instrument is whether a keyboard performance can distinguish a fifth from a root on the same key, keep their releases independent, preserve written pitch and reproduce the performance after a restart.

Use the [playing guide](../singularity/README.md). The [flagship design](https://chatgpt.com/space/page_1928a8239b448191b4008a56458ed1a6) and [milestones](https://chatgpt.com/space/page_f2f6bebd2bdc819192caeab170a8151e) remain the target. The workstation review and native S1 through S5 signoff are open. The study has an independent CMake entry and build directory. It has no host slot or distribution package.

## Listening order

Play [Felt and Glass](../build/Singularity/Listening/Felt.wav). Listen to the top note when the second chord joins. Compare the G4 releases in opposite orders. Replay with Roles disabled in the instrument. [The ten original studies](../build/Singularity/Listening/Ten%20sounds.wav) have six seconds each.

| Start in seconds | Sound | Listen for | Human review |
| --- | --- | --- | --- |
| 0 | Felt and Glass | Bright and sustained G4 attacks | Pending |
| 6 | Understory | Sub weight as the upper harmonics open | Pending |
| 12 | Porch Light | Glide, breath and short lead attacks | Pending |
| 18 | Slow Tide | Hold longer in the instrument for the full sweep | Pending |
| 24 | Thumbprint | Repeated attacks and pick tone | Pending |
| 30 | Paper Choir | Vowel motion, awaiting an authorized vocal | Pending |
| 36 | Orchestra in Rain | Bow noise and movement, awaiting strings | Pending |
| 42 | Glass Elevator | Higher answer over successive Times | Pending |
| 48 | Tin Roof | Mallet body against bright metal | Pending |
| 54 | Last Train | Grain movement, awaiting field audio | Pending |

## Scope against the original brief

| Requirements | Implemented in the study | Further work before acceptance |
| --- | --- | --- |
| S01 to S04 | Independent MIDI note identity and four selectable sources | Host slot, project schema, production scheduler, mixer and host automation after workstation review |
| S05 to S07 | Eight 2,048-sample cycles, six harmonic bands, amplitude and phase editing, table WAV import and export, five generators, six analog shapes | Larger and stereo tables, frame construction suite, bounded formulas, hard sync, reference aliasing and seam tests |
| S08 to S10 | Short pitched samples, four key and velocity zones, forward, reverse and ping-pong loops, four overlapping windowed grains | Stereo preservation, independent one-shot tails, stretch, streaming maps, round robin, release zones, articulations, grain editor and SFZ import |
| S11 to S13 | Eight spectral snapshots of 32 partials, additive levels, six operators, feed-forward destinations and delayed feedback, FM and PM | Full spectral editing and reconstruction, extended partial banks, operator envelopes and oversampled reference comparison |
| S14 to S16 | Two mono subs, two noise slots, 128 voice objects, requested unison up to 16 per slot, bend, sustain, sostenuto, channel pressure and slide | Legato priority stack, tuning tables, full MPE, dynamic budget measurement, discontinuity and steal stress acceptance |
| S17 to S23 | Four summed state-variable filters, eight ADSRs, eight LFOs, four step and four interpolated curves, four random holds, 48 modulation links and 16 macros | Full filter families, audio-rate matrix, parameter discovery, named macro ranges and curves, per-note inspection, richer gesture context |
| S24 to S25 | Four filter paths, direct output, three send amounts feeding a shared stereo rack with chorus, delay, room, tone, drive, compression and peak guard | Three independently reorderable stereo chains, path alignment, side inputs, complete effects models and true peak tests |
| S26 to S27 | Chord triggers, four fixed voicings, editable notes and swung pattern printing with 16 passes | Free chord classification, arbitrary trigger mapping, full polyphonic lanes, live order and strum integration, drag into a native arrangement and transport synchronization |
| S28 to S29 | Seven views, keyboard, undo, A/B, morph pad, local sound reuse and embedded session media | Accessibility and keyboard traversal, MIDI learn, tagging, history, backups, project migration and large-library browsing |
| S30 | Ten original studies and an initialization patch | Zero accepted patches. Review original recordings and the first ten, then curate the first 100 and ultimately 1,000 |
| S31 to S36 | Offline vocabulary, parameter validation, measured preview, cancel, commit and undo, selected sample resynthesis | Real authorized model and MCP request through D6, revision validation, comprehensive locked-parameter contract, reference matching, provider failure and privacy tests |
| S37 to S40 | Separate automated checks, historical checkpoints and handoff | Physical device and musician sessions, long runs on external power, budget profiling, host compatibility matrix and private release signoff |

## Reproduction

The Release build at source checkpoint `b87249c` passed all four CTest groups. The final run recorded 55 checks in the listening group and 30 measurements in the reel. It exercised all eight source methods in each of the four slots, switched four active sources while sustaining a note, rejected damaged and truncated session files and compared the left output across 32 and 480 frame render partitions. Matching those samples establishes offline consistency only.

| File | SHA-256 |
| --- | --- |
| [Vortex.exe](../build/Singularity/Vortex.exe) | `149194D89ECD55F741C6058A753139DD400C0FABB7F91254B819ABCE63576298` |
| Felt.wav and Reopen.wav | `CC3F940C45BED59C7BFA794A4C4581D5BF344CBAA29907E19779936DC9AA5DF7` |
| Ten sounds.wav | `C03A5305ED1F937D70BB99B4DC8BD050ABC22A81EEEAC1164220D2BEA90BC0A6` |

Run the build with `pwsh -NoProfile -File singularity/build.ps1 -Test`. The four test groups write disposable evidence under build/Singularity/Listening. They do not acquire recording devices or open a visible window.

- [Listening checks](../build/Singularity/Listening/check.txt) cover role controls, both release orders, sustain, written G4 versus sounding B4, MIDI separation, table interchange, morph locks and printed arpeggio timing.
- [New process](../build/Singularity/Listening/recall.txt) loads Felt.vsg and compares the full 24-bit stereo WAV with Felt.wav. The identical file result applies to this fixture and build.
- [Measurements](../build/Singularity/Listening/Listening.csv) contain 30 rows. Each patch gets a six-second gesture at 48 kHz and a shorter low, middle and high probe at 44.1 and 96 kHz. Render time includes the offline loop and writing for the reel. It cannot predict hardware latency. The pulse correction removed a measured mean of -0.0147008 on Porch Light. The 48 kHz test now requires an absolute stereo mean below 0.001.
- [Editor checks](../build/Singularity/Listening/editor.txt) use offscreen painting, direct calls and a simulated output callback. The same directory contains the screenshots. Physical keyboard, pointer, device and speaker tests remain open.

## Operating limits

The study accepts one MIDI port, a default audio output and block-timed live input. A take stores sample-frame note starts and lengths, velocity, trigger, role, rank, order, pass, channel and gesture. Playback uses separate internal IDs. Control IDs 0 to 15 belong to macros. The next 64 are wheel, pressure, slide and bend per channel. Note durations reflect pedal holds. Playback reads the captured notes directly.

Saved VSG files include recordings. The reader rejects invalid bounds, malformed sizes and incomplete data before replacing the open state. The private format is subject to change. Preserve build/Singularity/Sessions while it contains user files. Offline file operations may occupy the editor. Extreme settings can still alias, click, exhaust voices or miss a hardware buffer deadline. Output protection measures sample peaks only. The budget is a heuristic and leaves the requested unison value intact. Native integration depends on a musician session and uninterrupted powered workstation review.
