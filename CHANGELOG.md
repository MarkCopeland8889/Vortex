# Vortex edition history

The earliest version in this independent codebase is **0.1.0**, a command-line plug-in host. The first playable workstation is **0.2.0**. Two early builds have the same internal version as later revisions, so the archive marks them as previews. The standalone Singularity study has a separate session format.

Dates mark the original development checkpoints. Each section includes the source, a private build and the individual changes that led to it. The [restore guide](docs/ARCHIVE.md) explains how to recover the shared libraries and verify a complete edition. The [inventory](docs/editions.json) records the exact files, sizes and checksums.

| Edition | Checkpoint | What changed | Package |
| --- | --- | --- | --- |
| [0.5.0](https://github.com/MarkCopeland8889/Vortex/tree/v0.5.0) | Dec 24, 2026 | Singularity, 20-point EQ and spectral sidechaining | [Full](https://github.com/MarkCopeland8889/Vortex/releases/tag/untagged-ff6471eddf9f0a29be7d) |
| [Singularity](https://github.com/MarkCopeland8889/Vortex/tree/singularity-study) | Dec 23, 2026 | Singularity listening study | [Full](https://github.com/MarkCopeland8889/Vortex/releases/tag/untagged-1bc8263e5a08854c4027) |
| [0.4.0](https://github.com/MarkCopeland8889/Vortex/tree/v0.4.0) | Dec 23, 2026 | Chord performances, strumming and Sampler Pad | [Shared library](https://github.com/MarkCopeland8889/Vortex/releases/tag/untagged-50b2d4ee4c4eafca40fc) |
| [0.3.3](https://github.com/MarkCopeland8889/Vortex/tree/v0.3.3) | Dec 21, 2026 | Anchored playback and plug-in recovery | [Shared library](https://github.com/MarkCopeland8889/Vortex/releases/tag/untagged-6c874cfcbf87249ca5f0) |
| [0.3.2](https://github.com/MarkCopeland8889/Vortex/tree/v0.3.2) | Dec 20, 2026 | Live arrangement and monitoring | [Shared library](https://github.com/MarkCopeland8889/Vortex/releases/tag/untagged-dbdb52bbf48ffedd4989) |
| [0.3.2-preview](https://github.com/MarkCopeland8889/Vortex/tree/v0.3.2-preview) | Dec 20, 2026 | Arrangement preview before the timing optimization | [Shared library](https://github.com/MarkCopeland8889/Vortex/releases/tag/untagged-e953ac8abc54ba1d9112) |
| [0.3.1](https://github.com/MarkCopeland8889/Vortex/tree/v0.3.1) | Dec 17, 2026 | Library, file previews and browser | [Shared library](https://github.com/MarkCopeland8889/Vortex/releases/tag/untagged-fc7d714c85c5b4d3558f) |
| [0.3.0](https://github.com/MarkCopeland8889/Vortex/tree/v0.3.0) | Dec 13, 2026 | Sound libraries and live MIDI editing | [Shared library](https://github.com/MarkCopeland8889/Vortex/releases/tag/untagged-82ebefc71b2c9026559a) |
| [0.3.0-preview](https://github.com/MarkCopeland8889/Vortex/tree/v0.3.0-preview) | Dec 13, 2026 | Sound library preview before the voicing change | [Shared library](https://github.com/MarkCopeland8889/Vortex/releases/tag/untagged-347d5b6e5498efc584b5) |
| [0.2.1](https://github.com/MarkCopeland8889/Vortex/tree/v0.2.1) | Dec 12, 2026 | Pedal holds and tied notes | [Full](https://github.com/MarkCopeland8889/Vortex/releases/tag/untagged-f5d85904c8505bd361d9) |
| [0.2.0](https://github.com/MarkCopeland8889/Vortex/tree/v0.2.0) | Dec 12, 2026 | The first playable workstation | [Full](https://github.com/MarkCopeland8889/Vortex/releases/tag/untagged-0dfce78c7c387b0b1639) |
| [0.1.0](https://github.com/MarkCopeland8889/Vortex/tree/v0.1.0) | Dec 12, 2026 | Plug-in host prototype | [Full](https://github.com/MarkCopeland8889/Vortex/releases/tag/untagged-d67e131b6930a1481589) |

## 0.5.0 · Singularity, 20-point EQ and spectral sidechaining

Dec 24, 2026 · [Source at b2d0dbe](https://github.com/MarkCopeland8889/Vortex/tree/v0.5.0) · [Private draft](https://github.com/MarkCopeland8889/Vortex/releases/tag/untagged-ff6471eddf9f0a29be7d) · [Changes from singularity-study](https://github.com/MarkCopeland8889/Vortex/compare/singularity-study...v0.5.0)

**Design a sound in the song, automate it and give it space in the mix.**

Integrated Singularity as a track instrument with 16 automatable macros and embedded patch recall. Added VORTEX EQ, VORTEX Dynamics, independent full-band and spectral sidechaining, up to 16 frequency sections, held-note arpeggiation and two Legato modes. Existing 0.4 projects appear beside new projects and open as protected copies.

The upgraded 0.4 Violet Hours demo matched its earlier WAV sample for sample. EQ and Dynamics each add 2,048 samples of processing delay. Use Direct monitoring when tracking. Hardware round-trip latency and extended sessions require separate testing.

<details>
<summary>Development history (9 changes)</summary>

- [aaf52e3](https://github.com/MarkCopeland8889/Vortex/commit/aaf52e30f1808128dfe9d015745fde68ddd42aba) Start 0.5 with protected 0.4 projects, held-note arp and two legato modes
- [25adeae](https://github.com/MarkCopeland8889/Vortex/commit/25adeae2e42d0cf3e9055c758418c97cc53e5705) Host Singularity in Vortex with project patch recall and per-note roles
- [85091a6](https://github.com/MarkCopeland8889/Vortex/commit/85091a63749a3c2972986bde900119d187ae505a) Add VORTEX EQ and keyed Dynamics inserts with live spectrum editors and aligned routing
- [a5a14bf](https://github.com/MarkCopeland8889/Vortex/commit/a5a14bf245056a3fb00d6248a3b5ab9f46cbb7f3) Keep manual arpeggios in phase across the full MIDI range and guard 0.4 originals
- [ea7fd90](https://github.com/MarkCopeland8889/Vortex/commit/ea7fd90af7f29327e3aeb097f9239756a56b3f12) Exercise 0.4 audio parity, hosted synthesis, legato, Arp and spectral processing in the 0.5 suite
- [624d0c4](https://github.com/MarkCopeland8889/Vortex/commit/624d0c4dc384d04fb05eab61a0a20eac3357b495) Automate Singularity macros, read prior presets and verify keys, sends and groups
- [18c19bc](https://github.com/MarkCopeland8889/Vortex/commit/18c19bce1b0dd93819d46cc0c424899f3dc349bf) Stage the private 0.5 build with its own tests, sound check, guide and editor previews
- [f37995c](https://github.com/MarkCopeland8889/Vortex/commit/f37995c06495d44029b50a0b644dd44f4947425c) Document native 0.5 signal flow, project upgrades and remaining listening checks
- [b2d0dbe](https://github.com/MarkCopeland8889/Vortex/commit/b2d0dbe22bac7cbce04647ed0c51cb11c3a41254) Record 0.5 verification, real 0.4 discovery, restart checks and the portable archive

</details>

## Singularity · Singularity listening study

Dec 23, 2026 · [Source at 268221e](https://github.com/MarkCopeland8889/Vortex/tree/singularity-study) · [Private draft](https://github.com/MarkCopeland8889/Vortex/releases/tag/untagged-1bc8263e5a08854c4027) · [Changes from v0.4.0](https://github.com/MarkCopeland8889/Vortex/compare/v0.4.0...singularity-study)

**Explore how the same note can play different layers in different chords.**

A separate instrument experiment added four source slots, eight synthesis families, role-aware note identity, six-operator FM, wavetable interchange, macro and expression recording, morphing, effects and local sound recipes. It produced ten original listening studies and a role comparison.

The standalone study has its own .vsg format. This package pairs the retained executable with generated listening examples, its guide, tests and notice. It is separate from the numbered DAW editions.

<details>
<summary>Development history (9 changes)</summary>

- [0d6947c](https://github.com/MarkCopeland8889/Vortex/commit/0d6947c54464fe152995ae28b8113c895b57832a) Build isolated Singularity engine and reproducible role listening test
- [05a4a48](https://github.com/MarkCopeland8889/Vortex/commit/05a4a48ecf0757f924662a8d43f3849c18d9dec9) Wire isolated voice engine to seven editors, audio device, MIDI and undoable takes
- [fe9fb40](https://github.com/MarkCopeland8889/Vortex/commit/fe9fb40b318d4987352e5c3f5f194005546e1a71) Record stable macro and expression lanes, export standard MIDI and align note labels
- [364e52c](https://github.com/MarkCopeland8889/Vortex/commit/364e52c093eefd1cb1625a76dff41d8b1f776f24) Add musical listening reel, multi-rate signal checks and six-operator FM
- [90718ed](https://github.com/MarkCopeland8889/Vortex/commit/90718edc4a904e49ac6523895e6f80aa491ebd94) Add harmonic table interchange, deterministic generators and DC rejection
- [5ec51c6](https://github.com/MarkCopeland8889/Vortex/commit/5ec51c63614ddc00519ec72bd7bc290d7a727c72) Blend four locked sound corners and print swung passes as editable notes
- [eb283ad](https://github.com/MarkCopeland8889/Vortex/commit/eb283ad4e4e1d6f4659a89a1c16544af599ebef8) Preview bounded local sound recipes and reuse private sessions with the current take
- [b87249c](https://github.com/MarkCopeland8889/Vortex/commit/b87249c0db42bf2a6570a603cbc12036e73e1d0e) Prevent held-key retrigger after panic and exercise slot switching and damaged files
- [268221e](https://github.com/MarkCopeland8889/Vortex/commit/268221e38c74acd00808f7d332acadb4e9324689) Record Singularity listening evidence, scope boundaries and remaining acceptance work

</details>

## 0.4.0 · Chord performances, strumming and Sampler Pad

Dec 23, 2026 · [Source at 70da4bf](https://github.com/MarkCopeland8889/Vortex/tree/v0.4.0) · [Private draft](https://github.com/MarkCopeland8889/Vortex/releases/tag/untagged-50b2d4ee4c4eafca40fc) · [Changes from v0.3.3](https://github.com/MarkCopeland8889/Vortex/compare/v0.3.3...v0.4.0)

**Turn a live performance into editable notes and sample-based arrangements.**

Added Advanced Chords, per-key Times, Arp timelines, ordered Strum, Shift sustain and first-note recording quantization. Printed notes stay editable while dynamic transpose affects pitched playback and export. The Sampler Pad gained three grid sizes, waveform ranges, envelopes, playback modes and drag-to-track rendering. Group drops, insert copying, automation curves, loop selection and the MIDI ruler improved arranging.

This release introduced song format 3. The later 0.5 editor opens these sessions as protected copies. The 0.4 extended endurance run was interrupted when AC power disconnected.

<details>
<summary>Development history (8 changes)</summary>

- [419391f](https://github.com/MarkCopeland8889/Vortex/commit/419391f49438086851caed0063f6d5590f7d57e1) Add Vortex 0.4 song format, stereo sample voices and shared export pitch rules
- [411dd93](https://github.com/MarkCopeland8889/Vortex/commit/411dd9370d33485e37aff00120bb150b17990426) Separate live gestures, written notes and pitch, edit automation segments and transfer inserts
- [77eac01](https://github.com/MarkCopeland8889/Vortex/commit/77eac0105f70f84e7ac2c465bc87c91d70667ad0) Add independent performance windows, portable presets, sampler editing, group drops and rulers
- [44a1e8e](https://github.com/MarkCopeland8889/Vortex/commit/44a1e8e8a3425a176a593910db6e812d9fa3ffba) Preserve selected loops, chase overlapping MIDI and exercise restart, editing and export boundaries
- [316a822](https://github.com/MarkCopeland8889/Vortex/commit/316a822cbd7816b6f8a53425920420cd130b2d50) Check Arp run and press behavior, manual grouping, reset isolation and release edges in Debug
- [7ffb1e0](https://github.com/MarkCopeland8889/Vortex/commit/7ffb1e080117991efa0cc2aa4d31b4afdb8d141c) Package the performance windows, release checks and guide and add a silent endurance runner
- [b1eba97](https://github.com/MarkCopeland8889/Vortex/commit/b1eba9799545263445943c7055d87ec325a9ab26) Flag interrupted workload timing and stop the test on battery when requested
- [70da4bf](https://github.com/MarkCopeland8889/Vortex/commit/70da4bf7968003d0355bafc14c740fcb5f7a29d4) Record Vortex 0.4 workstation behavior, verified package, playback tests and open timing risks

</details>

## 0.3.3 · Anchored playback and plug-in recovery

Dec 21, 2026 · [Source at d17a1eb](https://github.com/MarkCopeland8889/Vortex/tree/v0.3.3) · [Private draft](https://github.com/MarkCopeland8889/Vortex/releases/tag/untagged-6c874cfcbf87249ca5f0) · [Changes from v0.3.2](https://github.com/MarkCopeland8889/Vortex/compare/v0.3.2...v0.3.3)

**Return to a chosen beat and recover a song when an instrument is missing.**

Added the return anchor for Space, keyboard-driven chord-pad adjustments and cumulative Build voicings. Plug-in failures are isolated per slot. A repair copy keeps healthy tracks playable and retains unavailable settings. The change also addressed sustained notes across seek, resume and monitor switches.

Vital was tested with a generated session and a separate registration. No personal VST3 registrations or commercial plug-ins are in the archive.

<details>
<summary>Development history (4 changes)</summary>

- [3f865aa](https://github.com/MarkCopeland8889/Vortex/commit/3f865aa5fe82513ace04a8c4caab5680db0040d7) Add a return anchor, keyboard-driven chord pad and cumulative voicings
- [f9fb23a](https://github.com/MarkCopeland8889/Vortex/commit/f9fb23a9d0f678e01d317655eed9fa863d44255e) Recover unavailable plug-ins per slot and check sustained Vital playback across restart
- [d12f5cc](https://github.com/MarkCopeland8889/Vortex/commit/d12f5cc7d6bc2b9415d1274d8443f243ecb3f25c) Prepare the separate Vortex 0.3.3 preview and document playback and repair controls
- [d17a1eb](https://github.com/MarkCopeland8889/Vortex/commit/d17a1eb944a3f9ba684d2f34902ee76dcf92f7a4) Record Vortex 0.3.3 Vital regression, audio limits and portable release checks

</details>

## 0.3.2 · Live arrangement and monitoring

Dec 20, 2026 · [Source at ae73662](https://github.com/MarkCopeland8889/Vortex/tree/v0.3.2) · [Private draft](https://github.com/MarkCopeland8889/Vortex/releases/tag/untagged-dbdb52bbf48ffedd4989) · [Changes from v0.3.2-preview](https://github.com/MarkCopeland8889/Vortex/compare/v0.3.2-preview...v0.3.2)

**Move regions, play chords and monitor a selected track with less editing overhead.**

Introduced live arrangement drags, separate Select and Edit tools, a wider piano-roll zoom range, performance velocity, keyboard transposition, narrower mixer strips and nonlinear volume controls with typed dB values. Direct and Track FX monitoring isolate a channel. Timing edits defer work until playback when possible.

The final 0.3.2 build optimized validation on dense MIDI timelines. The earlier same-numbered build is preserved separately. An internal block size does not measure hardware latency.

<details>
<summary>Development history (2 changes)</summary>

- [62a4743](https://github.com/MarkCopeland8889/Vortex/commit/62a4743947823338f263d7f2b56e48b53799c6c6) Keep edit validation fast on dense MIDI timelines
- [ae73662](https://github.com/MarkCopeland8889/Vortex/commit/ae73662bc88a9315a1e5d020a46a6babb53ecc1b) Record Vortex 0.3.2 operating limits, edit timings and portable verification

</details>

## 0.3.2-preview · Arrangement preview before the timing optimization

Dec 20, 2026 · [Source at c88753f](https://github.com/MarkCopeland8889/Vortex/tree/v0.3.2-preview) · [Private draft](https://github.com/MarkCopeland8889/Vortex/releases/tag/untagged-e953ac8abc54ba1d9112) · [Changes from v0.3.1](https://github.com/MarkCopeland8889/Vortex/compare/v0.3.1...v0.3.2-preview)

**Preserve the first 0.3.2 build under a distinct archive label.**

The initial 0.3.2 portable build introduced the revised arrangement, performance tools and selected-channel monitoring. The later build optimized edit validation on dense MIDI projects.

The executable reports 0.3.2. The preview suffix distinguishes the earlier verification build from the final 0.3.2 ZIP. The source checkpoint was matched by the version history and the contemporaneous verification folder.

<details>
<summary>Development history (2 changes)</summary>

- [e17e467](https://github.com/MarkCopeland8889/Vortex/commit/e17e4672788b5f3112fd0e9e34ebf53257955fda) Build Vortex 0.3.2 with live arrangement edits, performance controls and selected-channel monitoring
- [c88753f](https://github.com/MarkCopeland8889/Vortex/commit/c88753f233f43b10ef37937ff89df2207c194f4e) Include the 0.3.2 guide, performance report and editor preview in portable builds

</details>

## 0.3.1 · Library, file previews and browser

Dec 17, 2026 · [Source at 876e85d](https://github.com/MarkCopeland8889/Vortex/tree/v0.3.1) · [Private draft](https://github.com/MarkCopeland8889/Vortex/releases/tag/untagged-fc7d714c85c5b4d3558f) · [Changes from v0.3.0](https://github.com/MarkCopeland8889/Vortex/compare/v0.3.0...v0.3.1)

**Audition files and navigate sound sources without leaving a session.**

Files opens on the sound catalog and supports drives, paths and pinned folders. Clicking a sound auditions it. Clicking empty space stops it. The WebView2 browser added bookmarks, an expandable view and a separate profile. That profile is excluded from this archive.

The AI tab is a coming-soon screen in this version. The browser relies on the installed WebView2 runtime.

<details>
<summary>Development history (3 changes)</summary>

- [3038a2b](https://github.com/MarkCopeland8889/Vortex/commit/3038a2b410d7eb5dd200bba16fa9da945436fa83) Add Vortex 0.3.1 Files, isolated audio previews, and embedded WebView2 browser
- [02e0ecc](https://github.com/MarkCopeland8889/Vortex/commit/02e0eccee42db54df8c044265082e05765db0b7f) Ship the library guide, previews, WebView2 notices and verified release inputs
- [876e85d](https://github.com/MarkCopeland8889/Vortex/commit/876e85d95d6df7f3161a7661d2a42139118a7dd5) Document 0.3.1 controls, verification, browser dependencies and limits

</details>

## 0.3.0 · Sound libraries and live MIDI editing

Dec 13, 2026 · [Source at 0e43bb0](https://github.com/MarkCopeland8889/Vortex/tree/v0.3.0) · [Private draft](https://github.com/MarkCopeland8889/Vortex/releases/tag/untagged-82ebefc71b2c9026559a) · [Changes from v0.3.0-preview](https://github.com/MarkCopeland8889/Vortex/compare/v0.3.0-preview...v0.3.0)

**Arrange instrument parts and edit MIDI while listening.**

Added SF2 and SFZ instruments, 938 sound choices, the portable VST3 collection and parameter automation. The track list gained a master row and per-track controls. The piano roll added independent snapping, adjustable quantization, horizontal zoom, transposition and live note dragging. Chord voicings, tempo-synced Arp and playback through native plug-in editors were expanded.

The final 0.3.0 build starts its voicing list with Triad, 1-3-5-1 and Seventh. The earlier build with the same version number is archived separately.

<details>
<summary>Development history (2 changes)</summary>

- [e961872](https://github.com/MarkCopeland8889/Vortex/commit/e961872f7f3c665fdc79e61395ff51a5404669d1) Start voicings with triad, doubled octave root, then seventh
- [0e43bb0](https://github.com/MarkCopeland8889/Vortex/commit/0e43bb0b3270a14ee00f718fbe4ad220b2cf9125) Update voicing guide and record portable checks

</details>

## 0.3.0-preview · Sound library preview before the voicing change

Dec 13, 2026 · [Source at fa1f9fd](https://github.com/MarkCopeland8889/Vortex/tree/v0.3.0-preview) · [Private draft](https://github.com/MarkCopeland8889/Vortex/releases/tag/untagged-347d5b6e5498efc584b5) · [Changes from v0.2.1](https://github.com/MarkCopeland8889/Vortex/compare/v0.2.1...v0.3.0-preview)

**Preserve the first 0.3.0 build under a distinct archive label.**

The first portable 0.3.0 verification copy includes the new instrument banks, native editor playback and piano-roll changes. This build predates the Triad, 1-3-5-1 and Seventh order adjustment.

The executable reports 0.3.0. The preview suffix distinguishes two surviving builds with that same internal version. The source checkpoint was matched by the version history and the contemporaneous verification folder.

<details>
<summary>Development history (9 changes)</summary>

- [29d3a99](https://github.com/MarkCopeland8889/Vortex/commit/29d3a99ac833d2deea20963ccfe13876a5af2d8d) Load SF2 and SFZ voices, register portable VST3 classes and render per-parameter lanes
- [0b27da8](https://github.com/MarkCopeland8889/Vortex/commit/0b27da8d1f00f8fc48bf126d911fcdd2035300c2) Put master, target pickers and level controls in the track list and extend piano editing
- [6b89cd1](https://github.com/MarkCopeland8889/Vortex/commit/6b89cd1fecb03ccda77134bd5ec600353ccf8ad5) Synchronize arp steps, expand voicings, retain sampled voices and verify workstation edits
- [8ed5c8b](https://github.com/MarkCopeland8889/Vortex/commit/8ed5c8b294c5b4ad4e459925f2214d38f9de2ee5) Pin sample packs and Linux Studio Plugins build, log licenses and verify portable files
- [8988e5c](https://github.com/MarkCopeland8889/Vortex/commit/8988e5c9dcc8ab09a8cfbb47f2801acd5ea11573) Keep instrument and insert editors live during playback and align piano gestures to project time
- [3363b7d](https://github.com/MarkCopeland8889/Vortex/commit/3363b7def23335e5a06c8c4975c5d1d19f647e22) Move notes audibly at the grid while held and preserve muted clip overhangs
- [dd15f8f](https://github.com/MarkCopeland8889/Vortex/commit/dd15f8fb89c011b0bcd82e6121ea0164c81c30a3) Keep MIDI active on browser focus changes and validate VST3 bundle registrations
- [2c08131](https://github.com/MarkCopeland8889/Vortex/commit/2c08131e68e4a7e8127b83ccfa4b4bdab65422d6) Require live editor checks in the portable build and explain piano and native controls
- [fa1f9fd](https://github.com/MarkCopeland8889/Vortex/commit/fa1f9fd840fdcf5dd1fc41bc0c6beaf82be2b281) Record Vortex 0.3 verification, portable extraction, library scope and open work

</details>

## 0.2.1 · Pedal holds and tied notes

Dec 12, 2026 · [Source at cb13afd](https://github.com/MarkCopeland8889/Vortex/tree/v0.2.1) · [Private draft](https://github.com/MarkCopeland8889/Vortex/releases/tag/untagged-f5d85904c8505bd361d9) · [Changes from v0.2.0](https://github.com/MarkCopeland8889/Vortex/compare/v0.2.0...v0.2.1)

**Keep a recorded performance intact across edits and export.**

Fixed how sustain-pedal holds and notes tied across region splits survive MIDI capture and export. Packaged the Windows preview with the demo song, controls, diagnostics and recovery instructions.

The application checkpoint is 490a195. The original portable ZIP is retained. Use this edition for its own older session format.

<details>
<summary>Development history (2 changes)</summary>

- [490a195](https://github.com/MarkCopeland8889/Vortex/commit/490a195e8929de67ca2ce6e5d6a29788deb3da21) Keep pedal holds and tied notes through MIDI capture and export in Vortex 0.2.1
- [cb13afd](https://github.com/MarkCopeland8889/Vortex/commit/cb13afdf0ff29b3facceb06286e25b14da516310) Package the personal Windows preview and document independent test and recovery results

</details>

## 0.2.0 · The first playable workstation

Dec 12, 2026 · [Source at 084f6d2](https://github.com/MarkCopeland8889/Vortex/tree/v0.2.0) · [Private draft](https://github.com/MarkCopeland8889/Vortex/releases/tag/untagged-0dfce78c7c387b0b1639) · [Changes from v0.1.0](https://github.com/MarkCopeland8889/Vortex/compare/v0.1.0...v0.2.0)

**Write, record and mix a song in one Windows application.**

The arranger and piano roll gained editable audio and MIDI regions, a typing keyboard, 24 synth patches and a 16-pad sampler. The mixer added groups, pre- and post-fader sends, external key routing and a Granite master limiter. Tempo and meter changes, VST3 scanning, safe project recovery and WAV, FLAC, MIDI and stem export completed the first workflow.

Repacked from the preserved 0.2.0 preview. Each of its 120 listed files was checked against the original manifest before packaging. The included Violet Hours project is an early seven-track arrangement.

<details>
<summary>Development history (11 changes)</summary>

- [67b4092](https://github.com/MarkCopeland8889/Vortex/commit/67b4092ffd4e01d85ce253e9b77520b07db266e0) Name the Windows app Vortex, remove dedicated FL code and pin the effect catalog
- [dd89b27](https://github.com/MarkCopeland8889/Vortex/commit/dd89b279b3cb9cf989fbd8ecbbd1efec08f3bb5a) Render editable songs, align Granite key inputs and verify sample-timed takes and round trips
- [3de67c7](https://github.com/MarkCopeland8889/Vortex/commit/3de67c727239228aa0b25b5d21db0013e7f64fba) Connect native arranger, piano roll, mixer and sampler with device and input tests
- [350f7c1](https://github.com/MarkCopeland8889/Vortex/commit/350f7c1a2cb17154a684b6549eed9312a99b8b53) Clock generated notes in samples, keep held voices on edits and resolve media for backup restores
- [3a28b26](https://github.com/MarkCopeland8889/Vortex/commit/3a28b26f83928e17bc931b13f9abfd3653ed8484) Add pre and post sends, key taps and routing tests for the complete effect bank
- [f3392b6](https://github.com/MarkCopeland8889/Vortex/commit/f3392b6fd3a65f0644b801490c801dd723604363) Provide a detached console and verify cycle bounces, WAV, FLAC and synchronized stems
- [9970835](https://github.com/MarkCopeland8889/Vortex/commit/9970835806823e94e623a13265beeec709947451) Add 24 playable synth patches, oscillator and filter controls and portable sound presets
- [7a9441d](https://github.com/MarkCopeland8889/Vortex/commit/7a9441d8c6a5cb3449d51276562c163206c69518) Keep audio durations and local count-in exact across tempo and meter changes
- [6d4144c](https://github.com/MarkCopeland8889/Vortex/commit/6d4144c0ad9d9be9a92fe4325a9fe93d167af83a) Poll isolated VST3 scans, handle cancellation and verify a native instrument through a native effect
- [a899eda](https://github.com/MarkCopeland8889/Vortex/commit/a899edade1f27b209446cc3d56cc544e2f3c6957) Sequence sixteen drum pads, persist sampled kits and preserve held notes on split
- [084f6d2](https://github.com/MarkCopeland8889/Vortex/commit/084f6d20ddff3f15bf7ce362773cdedf2ce25ca5) Recover plug-in sessions in a safe copy and verify audio media before save and reopen

</details>

## 0.1.0 · Plug-in host prototype

Dec 12, 2026 · [Source at a5b6c85](https://github.com/MarkCopeland8889/Vortex/tree/v0.1.0) · [Private draft](https://github.com/MarkCopeland8889/Vortex/releases/tag/untagged-d67e131b6930a1481589)

**Establish a Windows audio host before building the workstation.**

The first C++ host processed stereo buffers, loaded a fixed collection of 100 Airwindows effects and supported isolated VST3 probes. The design checkpoint also preserved the original product briefs, implementation plan and verification goals.

This was a command-line experiment. The archived executable retains its original name, VortexAstra.exe. The packaging combines the retained host, its verified effect bank and notices. A new bank test passed all 100 processors.

<details>
<summary>Development history (2 changes)</summary>

- [bc7dbb2](https://github.com/MarkCopeland8889/Vortex/commit/bc7dbb2ec69b0a19f915139cec9de87ce0d306a3) Establish independent Windows host, locked effect bank and native plugin probes
- [a5b6c85](https://github.com/MarkCopeland8889/Vortex/commit/a5b6c8509aaf525e589477f4a08e56b1a465c4d4) Document the Vortex workstation, Singularity and verification plan for owner review

</details>
