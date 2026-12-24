# Requirement and verification register

## Native 0.5 preview

See [the feature guide](Release05.md) and [the evidence matrix](Verification.md). The workstation now hosts the study instrument, records note roles, exposes macro lanes, recalls patches and renders both spectrum inserts. S01 through S40 still require individual review. The owner requested native integration ahead of full D7 acceptance.

See [the Singularity study ledger](SingularityStudy.md) for partial implementation evidence against S01 through S40. Native acceptance stays open.

135 numbered sections plus the 11 owner decisions. The rows identify where to do the work and evidence to obtain. They are not completed tests. W is the workstation brief, S is Singularity, F is the workflow brief and U is subsequent direction. S codes in the milestone column designate synth phases. A stage can close only after all assigned applicable requirements pass. Requirements include every sub-list and acceptance bullet under the cited heading.

The owner has now approved implementation. [Measured progress](../PROGRESS.md) and [current checks](Verification.md) describe the playable 0.3.0 build. The table retains the complete target even where only part is implemented.

## DAW brief

| Ref | Section | Gate | Decision or acceptance evidence |
| --- | --- | --- | --- |
| W01 | Role and operating instructions | P0 | Keep a professional Windows-first scope and list real evidence for each claim. |
| W02 | Persistent development and long-duration execution | P0 | Maintain the engineering records, commands, results, issues and next task at each checkpoint. |
| W03 | Project initialization | P0 | Work only in the new Vortex-Astra folder. The old path is superseded. |
| W04 | Technology research and architecture | D1 | Prove a bounded callback, native window ownership, a headless render path and worker isolation. |
| W05 | Sound libraries and bundled instruments | D5 | Inventory providers, license and checksum each asset. Audition every GM program and percussion map. |
| W06 | Native VST plugin hosting | D4 D5 | Find and load real instruments and inserts. Reopen editors, automate, recall and compare the bounce. |
| W07 | Application design and visual identity | D2 | Test contrast, DPI, keyboard access, tooltips and independent panel resizing on the same arrangement. |
| W08 | Project dashboard | D1 D5 | Create from a template, search projects, reopen a recent song, recover a bad save and locate media. |
| W09 | Main DAW workspace | D2 | Keep the timeline central while either lower editor or right panel opens, closes and resizes. |
| W10 | Header, menus, and transport controls | D1 D3 | Switch devices, seek, loop, count and record. Compare click accents across tempo and meter changes. |
| W11 | Global musical key and transposition | D2 D5 | Confirm or cancel C to D. Check mode changes, spelling, percussion exceptions, audio pitch and undo. |
| W12 | Track management | D2 D4 | Add, browse, rename, color, arm, duplicate and reorder typed tracks with real meters and stable identity. |
| W13 | Timeline and arrangement editor | D2 D5 | Round-trip mixed clips, expressive MIDI and absolute-time audio through edits and meter changes. |
| W14 | Virtual keyboard | D2 D3 | Play mouse, typing and external input. Change octave, shift focus and release every held note. |
| W15 | Intelligent chord generator | D2 D3 | Audition scale-aware chord families and inversions through the XY control. Replay captured voices. |
| W16 | Arpeggio generator | D2 D3 | Check divisions, custom order, gate, latch, swing and tempo changes with generated chords. |
| W17 | Audio editor | D3 D5 | Import, trim, split, fade, reverse, normalize and stretch while retaining original audio. |
| W18 | Effects panel and plugin interfaces | D4 | Match visible insert order to DSP. Reopen native controls, automate and recall a saved chain. |
| W19 | Automation system | D2 D4 | Draw, record, override and hide automation. Match the hidden and visible renders. |
| W20 | Sampler instrument | D5 | Map a sample to MIDI 60. Check envelopes, loops, root pitch, reverse and time-independent playback. |
| W21 | Drum pad instrument | D5 | Exercise all pad counts, keyboard maps, independent samples, velocity, choke and recorded notes. |
| W22 | Track folders and group processing | D4 | Test nested group audio, mute and solo propagation, child order, effects and folder automation. |
| W23 | Integrated AI music production agent | D6 | Inspect a real arrangement, preview edits, compose multiple parts and undo the accepted batch. |
| W24 | Dedicated Vortex MCP server | D6 | Exercise authenticated schema tools for project, tracks, devices, MIDI, audio, automation and bounce. |
| W25 | Integrated file explorer | D5 | Navigate, filter, favorite, audition and drag library media. Keep audition out of exports. |
| W26 | Mixing, rendering, and project export | D4 D5 | Verify aligned master and stems, tails, dither, rate conversion, WAV, FLAC and Standard MIDI. |
| W27 | Performance and reliability requirements | D1 D7 | Measure peak callback time, deadline misses, stress load, memory, device changes and recovery. |
| W28 | Testing and verification | D4 D7 | Run the real instrument-to-effect song test. Keep separate results for unit, device and UI runs. |
| W29 | Development roadmap | P0 | Schedule the dependencies before release claims. Record pre-existing probes separately. |
| W30 | Definition of completion | D7 | Require persistence, error handling, undo, UI behavior and test evidence for a completed feature. |
| W31 | Final autonomous execution directive | P0 | The owner requested review before further implementation. Autonomy resumes only when directed. |

## Singularity brief

| Ref | Section | Gate | Decision or acceptance evidence |
| --- | --- | --- | --- |
| S01 | Mission | S1 | Create original, editable sounds and DSP. Keep this instrument in a separate later milestone. |
| S02 | Integration with Vortex | S1 | Use the same native engine for note input, automation, effects, renders and recall. Test other formats later. |
| S03 | Overall synthesizer architecture | S1 S4 | Exercise all banks and route types. Publish practical resource ceilings separately from design maxima. |
| S04 | Hybrid oscillator architecture | S1 S3 | Change each of four oscillators independently and verify distinct DSP and contextual parameters. |
| S05 | Wavetable synthesis engine | S1 S3 | Check frame scanning, phase continuity, mip levels, three warps per oscillator and aliasing near Nyquist. |
| S06 | Professional wavetable editor | S3 | Edit frames and partials, import a cycle, use bounded formulas, generate from a seed and reimport WAV. |
| S07 | Virtual analog synthesis | S1 | Measure alias suppression, pulse width, hard sync, controllable drift and oscillator reset. |
| S08 | Sample synthesis engine | S3 | Load, slice, loop, crossfade, pitch and resample oscillator output without altering its source. |
| S09 | Multisample synthesis engine | S3 | Import SFZ and test zones, round robins, release triggers, crossfades, key switches and disk starvation. |
| S10 | Granular synthesis engine | S3 | Freeze a sound, vary window shape and reverse probability, then exhaust the grain pool predictably. |
| S11 | Spectral synthesis engine | S3 | Null-test neutral reconstruction. Measure latency and transient damage before offering spectral edits. |
| S12 | Additive synthesis engine | S3 | Check partial amplitude, phase and pitch. Remove out-of-band partials and benchmark the 256-partial target. |
| S13 | FM and phase modulation synthesis | S3 | Validate independent FM and phase modulation, six-operator graphs, carrier balance and stable feedback. |
| S14 | Sub-oscillators | S1 | Route both subs around stereo processing. Check phase reset and mono bass compatibility. |
| S15 | Noise generators | S1 | Measure noise colors and repeat a seeded burst. Test licensed sample noise separately. |
| S16 | Voice engine and unison | S1 S2 | Stress legato, glide, steals, pedals, MPE, tuning and unison under simultaneous workload limits. |
| S17 | Multimode filter system | S2 | Measure filter responses and stability for all four slots, including nonlinear and parallel configurations. |
| S18 | Envelope generators | S2 | Check all eight envelopes, retrigger continuity, tempo sync, velocity, looping and long releases. |
| S19 | Low-frequency oscillators | S2 | Test eight LFOs, curve editing, retrigger, one-shot, audio-rate restrictions and dependency order. |
| S20 | Multistage envelopes and modulation sequencers | S2 | Exercise four multistage envelopes and four modulation sequencers with up to 64 steps each. |
| S21 | Random modulation generators | S2 | Verify seeded random walks, smoothing, sample and hold, and four independent random sources. |
| S22 | Universal modulation matrix | S2 | Validate the searchable modulation graph, scope, curves, nested depths and cycle rejection. |
| S23 | Macro controls | S2 | Use 16 macros, eight immediately visible. Persist names, assignment curves, locks and MIDI mappings. |
| S24 | Modular audio routing | S2 | Trace serial, split, parallel, direct sub and pre/post routing through three stereo buses and master. |
| S25 | Professional internal effects rack | S4 | Null-test bypass, verify wet blends and compare each claimed effect model against reference signals. |
| S26 | Arpeggiator | S4 | Synchronize the internal arp, send generated notes to the host and prevent unintended double processing. |
| S27 | Polyphonic pattern sequencer | S4 | Chain polyphonic patterns and drag the result into an editable arrangement with matching playback. |
| S28 | User interface architecture | S2 S4 | Test all seven pages, keyboard access, modulation drag, numerical entry, reset and scale changes. |
| S29 | Preset system | S1 S4 | Validate versioned portable patches, migrations, assets, compare, undo and module locks. |
| S30 | Factory preset library | S5 | Approve 100 by ear before 1,000. Check all twelve category counts, previews and distinctness. |
| S31 | AI sound-design engine | S4 | Translate a description into a playable patch and darken it while preserving unrelated settings. |
| S32 | AI preset-generation system prompt | S4 | Ground the sound-design instructions in discovered capabilities. Reject unregistered controls. |
| S33 | AI preset generation pipeline | S4 | Reproduce seeded intent, validation, render, measurement, revision, audition and variation history. |
| S34 | AI integration with the active Vortex project | S4 | Create a complementary patch using permitted song context. Confirm the base patch remains portable. |
| S35 | MCP synthesizer tools | S4 | Exercise discovery, oscillators, routing, modulation, preset, waveform and evaluation tool groups. |
| S36 | AI preset quality evaluation | S4 S5 | Test registers, durations, velocities, expression, macro extremes, mono fold, peaks, DC and release. |
| S37 | Real-time performance requirements | S1 S5 | Profile voice, grain and oversampling budgets with documented hardware, sample rate and block size. |
| S38 | Stability and regression prevention | S5 | Stress patch swaps, repeated editor closure, rapid loading, malformed data and project switching. |
| S39 | Implementation roadmap | S1 S5 | Respect the nine synth phases within S1-S5. Native integration precedes independent formats. |
| S40 | Definition of completion | S5 | Require working sound, editable controls, state, intended automation, MCP coverage and musical review. |

## Workflow brief

| Ref | Section | Gate | Decision or acceptance evidence |
| --- | --- | --- | --- |
| F01 | Mission and development context | P0 | Use v1.1 as workflow requirements. Start fresh and place the flagship synth after the workstation. |
| F02 | Preserve Vortex v1.0.0 | P0 | Preserve only this repository’s checkpoints. Test restoration without accessing the original project. |
| F03 | Preserve the existing architecture and stability improvements | D1 D7 | Recreate lifetime, shutdown and hang scenarios here. Historical tests and counts have no standing. |
| F04 | Resizable individual track heights | D2 | Drag each row boundary during playback, keep lanes aligned, collapse folders and restore heights. |
| F05 | Resizable application panels | D2 | Resize every applicable split, persist layout and recover small screens with Reset Workspace. |
| F06 | Simplified automation toggle | D2 D4 | Automation stays inline. Hide it and verify the same render, selection and lane state. |
| F07 | Unified selection system | D2 D5 | Use stable IDs for single, range, additive, marquee, group drag and focused Select All. |
| F08 | Keyboard shortcuts | D2 | Test typing, playing and editing contexts including S, Space, Delete, Escape, undo and redo. |
| F09 | Universal clipboard | D2 D5 | Validate all payload types, compatible paste, new identities, independent FX state and reversible cut. |
| F10 | Clip dragging between compatible tracks | D2 | Preview grouped moves. Reject the whole move if any clip has an incompatible destination. |
| F11 | Clip splitting | D2 D5 | Split MIDI ties, trimmed audio and automation at the cursor. Check boundary continuity and undo. |
| F12 | Right-click context menus | D2 D5 | Run track, clip, insert and automation menus. Hide invalid actions and protect folder contents. |
| F13 | Creating empty MIDI sections | D2 | Create a blank bar at the clicked grid position. Trim, loop, rename and enter notes independently. |
| F14 | Track numbering | D2 | Renumber nested tracks automatically. Ensure IDs and actual names survive moving and reopening. |
| F15 | Track reordering and drag-and-drop folders | D2 D4 | Drag into, out of and beside folders. Reject cycles and preserve live processors on visual moves. |
| F16 | Folder tracks as real processing tracks | D4 | Process folder children through real inserts. Verify meters, parent automation and effects-only UI. |
| F17 | Master track restrictions | D4 | Protect the fixed Master from deletion, duplication, source editing, hierarchy edits and invalid drops. |
| F18 | Automatic recording count-in | D3 | Count one local measure, hold the playhead, support cancellation and punch while already rolling. |
| F19 | Single-track recording | D3 | Lock exactly one recording destination. Print generated notes once, grow the take and commit once. |
| F20 | Recording engine reliability | D3 | Test sample-timed capture, held notes, cancellation, disconnection, focus loss, looping and click restore. |
| F21 | Investigate missing instruments and effects | D5 | Reconcile each discovered class with its browser entry including multi-class and zero-parameter cases. |
| F22 | Scan Plugins button | D5 | Run quick, full, custom and failed-only discovery through one service with cancellation and honest progress. |
| F23 | Crash-isolated plugin scanning | D5 | Survive hung or crashing scanner children, parse framed results and preserve retry and quarantine history. |
| F24 | Improved plugin browser | D5 | Search and filter both roles, vendor, format, category, recent, favorite, location and availability. |
| F25 | Research current official integration methods | D6 | Recheck official interfaces and installed CLI capabilities at implementation. Archive supported versions. |
| F26 | Unified AI provider architecture | D6 | Negotiate capabilities per provider. Never offer a mode that cannot be selected. |
| F27 | CLI installation detection | D6 | Detect executable paths, versions and overrides. Keep install, account and MCP status distinct. |
| F28 | Provider sign-in buttons | D6 | Use official sign-in. Test reconnection and local disconnect without globally signing out. |
| F29 | Codex integration | D6 | Initialize Codex App Server, discover models, resume threads, stop turns and route approvals. |
| F30 | Antigravity integration | D6 | Test Antigravity structured headless events, explicit conversation IDs, cancellation and MCP discovery. |
| F31 | Reasoning level controls | D6 | Map supported reasoning levels per model. Explain incompatible settings instead of silently substituting. |
| F32 | Persistent AI conversations and turns | D6 | Resume renamed conversations with attachments and isolate projects after closing or switching. |
| F33 | MCP connectivity for both CLI providers | D6 | Verify both agents against scoped local IPC. Test stale credentials, rejection and project mismatch. |
| F34 | AI integration acceptance criteria | D6 | Complete the real 15-step provider exercise including restart and follow-up. Record any unrun step. |
| F35 | Lyria provider integration | D7 | Verify currently callable Lyria models, access, formats, quotas, location and price before enabling. |
| F36 | Lyria mode | D7 | Show supported generation controls and compare actual audio duration, tempo and key to prompt goals. |
| F37 | Lyria conversation history and follow-up turns | D7 | Keep revisions and identify new prompt-based generations separately from editing source audio. |
| F38 | Generated audio result interface | D7 | Play, stop, save and drag a generation. Keep originals and correctly transcode derivatives. |
| F39 | Lyria MCP tools | D7 | Run authorized generate, poll, cancel, preview, import and cross-provider composition with job IDs. |
| F40 | Lyria credentials, generation cost, and failures | D7 | Block unapproved spending. Reconcile uncertain requests and preserve prior results on quota errors. |
| F41 | Third right-hand sidebar tab | D7 | Open a real browser as the third resizable sidebar tab with no forced change to the editor. |
| F42 | Browser engine research | D7 | Compare WebView2 and CEF, test runtime absence, profile lifetime, DPI and resource use. |
| F43 | Browser functionality | D7 | Navigate, search, bookmark, handle popups, view history and offer external browser fallback. |
| F44 | Persistent browser profile | D7 | Persist only the new browser profile. Check independent clearing and separation from project data. |
| F45 | Browser downloads | D7 | Handle collisions, interruption, download choices and import validation. Never run downloaded programs. |
| F46 | Browser security and lifecycle | D7 | Enforce permission boundaries, no access to privileged tools and normal certificate checks at shutdown. |
| F47 | Application-managed folders | D5 | Configure writable project and library roots. Handle a moved, offline or read-only root. |
| F48 | Project folder | D1 D5 | Use one project directory per identity, show it on the dashboard and support portable backup. |
| F49 | Vortex User Library structure | D5 | Separate Audio and MIDI per project. Preserve associations across rename, duplicate titles and Save As. |
| F50 | Save to Library | D5 | Save raw, edited or processed clips deliberately. Check names, duplicate files and genuine MIDI export. |
| F51 | File Explorer improvements | D5 | Check all location shortcuts, favorites, filters and refresh when files appear or disappear. |
| F52 | Single-click preview and stop behavior | D5 | Single-click audition, switch rapidly and stop on whitespace. Verify transport and exports are unchanged. |
| F53 | Project schema compatibility | D1 | Version new project files with atomic saves and recovery. Keep legacy files out of scope. |
| F54 | Centralized editing command architecture | D1 | Use one validated command path across UI, shortcuts, drag and tools. Publish a single change per action. |
| F55 | Extend MCP functionality | D6 D7 | Add track, clip, effects, take, content, scan and music tools with scoped permissions and undo. |
| F56 | Real-time and asynchronous architecture | D1 D7 | Use bounded jobs, cancellation, weak UI links, deferred destruction and explicit teardown tests. |
| F57 | Persistent development documentation | P0 D7 | Keep the documentation, release record, status matrix and manual test gaps current. |
| F58 | Recommended implementation sequence | P0 D7 | Map the stages to this roadmap. Start the full hybrid synth after D7. |
| F59 | Automated test requirements | D7 | Cover hierarchy, editor, recording, scanner, library, providers and browser in both configurations. |
| F60 | Interactive GUI testing | D7 | Verify real mouse and keyboard paths, hardware and native editors. Retain results separately. |
| F61 | Regression and stress testing | D7 | Run concurrent playback, scanning, recording, edits, AI and shutdown tests with crash evidence. |
| F62 | Release completion criteria | D7 | Check every applicable workstation criterion. List external blockers and avoid a legacy version label. |
| F63 | Final deliverables | D7 | Deliver local builds, scanner and MCP helpers, verification report, operator guide and recovery steps. |
| F64 | Autonomous execution directive | P0 | Superseded for code reuse and autonomous continuation. Stop after planning until the owner reviews. |

## Direct instructions

| Ref | Section | Gate | Decision or acceptance evidence |
| --- | --- | --- | --- |
| U01 | Independent personal-use app | P0 | Work only in Vortex-Astra. Keep source, catalog, configs and backups independent of the previous project. |
| U02 | Full plan before development | P0 | Plan presented and review pause honored. The owner then requested implementation. |
| U03 | Logic-style workflow | D2 D4 | Write, synthesize, record and mix in one song. Review extended workflows X1-X4. |
| U04 | Dedicated mixer | D4 | Open docked or separate mixer with channels, groups, buses and a fixed master. Restore layout. |
| U05 | Open-source limiter | D4 | Instantiate Granite on the master and prove ceiling, time alignment, bypass and saved recall. |
| U06 | External sidechain | D4 | Key bass reduction from kick. Prove no key leakage, aligned paths, recovery and missing-source handling. |
| U07 | Around 100 open-source plug-ins | D4 D5 | Verify 100 distinct Airwindows effects against hashes, parameter recall and project reloading. |
| U08 | No dedicated FL integration | D1 | FL-specific path removed. Verify clean-machine operation without FL installed. |
| U09 | Native instant sounds | D2 D5 | Search original or permitted patches, preview, play, edit macro values and recall the variation without FL. |
| U10 | Native insert recording | D3 D4 | Record at multiple signal points, edit non-destructively, drag into a sampler and verify the original survives. |
| U11 | Application name | P0 D1 | Name the app Vortex and its executable Vortex.exe. Vortex-Astra is the folder name only. |
