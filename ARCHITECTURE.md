# What runs on each thread

## Workstation 0.5.0

- Track types keep their 0.4 numeric values. Singularity is appended. SessionIO writes version 4 and reads 3. The stable note record adds role, rank, trigger, size, order and pass. A Singularity track persists a bounded embedded sound snapshot via the study codec. The host owns scheduling, recording, dynamic transpose and export. Per-track Macro 1 through 16 automation is applied before a block renders.
- SignatureVoice and SpectrumProcessor each use three prepared slots. The UI owns staging, FFT gain preparation, serialization and preview cancellation. The callback exchanges integer indices, consumes the active slot and updates atomic meters. Slot assets stay owned outside the callback. A modal editor holds the corresponding shared processor. Apply publishes an undoable song edit.
- Sources render before track inserts. Pre-insert, post-input-trim taps feed Dynamics. Key reads delay by incoming chain latency, so channel order and routing cannot change the detector path. Track, group, send and direct paths compensate at each summing depth. The stereo overlap-add FFT uses 2,048 samples with 512-sample hops. Full-band detection uses the delayed key for alignment. No frame storage is allocated in process. Offline rendering uses the same processors and compensates reported latency. An earlier Granite key retains its original path. See [sidechain behavior](docs/Release05.md).
- Studio collects local and adjacent 0.4 song lists without reading song contents at startup. Older sessions use a fresh UUID and an empty save path. Existing descriptions and performance presets can be read from the adjacent build. New registration and preset writes go to the current build.

## Singularity listening path

The separate target under singularity has no workstation dependency. Model, Sources, Engine, Factory and Performance define a C++20 render core. JUCE supplies the application, device, MIDI and file boundaries. The UI publishes an immutable setup and take through an index exchange with distinct front, middle and back slots. Only the owner copies sample references and destroys obsolete resources. Keyboard and one MIDI device each have a single-producer event queue. The callback renders into device buffers and publishes a finished take for message-thread collection. Voice, event and grain counts are bounded. Table analysis, sample imports, session reads and offline bounces stay outside the callback. See [interface boundaries](docs/SingularityStudy.md) for remaining timing and resource work.

## 0.4 performance path

The song owns generator settings, key variations, order definitions, project presets, per-segment curves, sample edits, the project pitch offset and the explicit cycle. Song files use the 0.4 schema. An explicit cycle survives further clip edits. Global presets live under the portable data root. Native sound programs keep their independent format.

The owner builds a PlayMap outside the callback. Three map slots and an atomic exchange separate the publishing, pending and rendering copies. Scheduler.hpp keeps 128 fixed run slots, individual progress for 128 keys and up to 1,024 exact manual pitch sets. When the manual table fills, new chords recycle entries in insertion order. A reset changes counters only. A 20 ms window collects manual notes for Arp or Strum. Generated keys start directly. Each run schedules the next attack against the musical clock and retains independent key and pedal release state.

Live attacks carry identities, their source pitch and their sounding pitch. MIDI capture records the source pitch and a pattern ID per attack. Take completion applies one quantize delta per pattern. Playback reads printed MIDI without running the live generators again. The same pitched-track predicate gates the project transposition during performance, playback and export. Held owners of a shared pitch remain distinct. Plug-in handling reconciles releases through the final owner.

Pad samples use shared audio with independent per-square settings. Sample bounds and envelopes use normalized positions. Voices render pitch, direction, mode and modulation before overall level and pan. Transferring an edited pad to an audio lane renders one full-velocity pass on the owner side. The original-source gesture bypasses those edits. Shrinking a grid preserves slot identity. Group edits update track order and signal routing in one history entry.

See [the verification ledger](docs/Verification.md) for exercised paths and remaining device checks.

> The song is the source of truth. The audio callback consumes a prepared snapshot. The user can keep playing while a sample or AI response loads.

## Implemented in 0.3.3

- Anchor is transient navigation state in Studio. A ruler seek moves the pin. Space queues stop and seek, with an explicit seek on the next play. A conflicting Cycle is disabled. The pad updates the union of held key pitches. Only changes emit note messages, through the same arpeggiator or live path as typed notes.
- Each immutable score or preview timeline carries per-pitch start indices prepared by the owner. A seek, pause or return from isolated monitoring marks reset channels for a bounded lookup of sustained notes. The callback checks the most recent onset per pitch, skips attacks on the boundary, expired events and existing voices, and restarts eligible notes at their attack. Switching modes with the same focus keeps that instrument running. No saved session or processor lookup occurs on the audio thread.
- Renderer construction on the owner thread records exceptions by unique strip or insert ID when live recovery is enabled. Affected instruments remain silent and effects are skipped. Loaded slots are addressed by ID even after a skipped effect. Strict offline rendering and explicit suspension remain separate. Automatically recovered songs have a fresh ID, an empty save destination and a protected source.
- Scanner checks registration identity and stores changes via a temporary file. Songs store optional descriptive VST3 identities. Only the trusted local catalog supplies module paths. A unique installed match requires the same numeric class, name, manufacturer and role. Relinking also updates instrument automation targets. Recovery.hpp exposes per-slot errors, rescan, retry, manual selection of a matching class and full engine reload.

## Implemented in 0.3.2

- Editing keeps the song validation and undo transaction on the owner thread. Validation uses one bit per common identifier, with a 128 KiB ceiling on the table and a separate set for sparse high IDs. Duplicate checks include notes, regions, tracks and inserts. Literal error messages only allocate on failure.
- Moves.hpp holds transient row order and clip lists on the owner thread. A region move, trim, note edit or timeline undo records affected IDs. While stopped, scheduling waits until Play or Record. While running, the same triple-buffer exchange carries event lists or audio-region references. The callback never deletes the old audio objects.
- Performance.hpp manages free pointer movement, click-to-follow, cursor restoration, velocity, output transpose and the device menu. Transport stores original MIDI-to-output mappings until the matching release. Selected-channel monitoring can subdivide the device callback to 32 samples. Direct renders the source. Track FX includes the channel chain. Both use the selected fader and output gain with peak clamping.
- SessionIO persists optional insert adjustments by parameter ID after a manual VST3 panel edit. Restore applies the preset first, then the saved adjustments. This protects a slider change when a plug-in serializes the previous block. VST3 controllers receive panel changes immediately. Legacy effects take coalesced parameter values at audio block boundaries. Compatible live processors are reused by slot, identity, rate, project and state. Offline graphs always own their processors.
- LibraryPane.hpp and LibraryView.hpp handle the tabs, keyboard focus, browser sizing and preview controls. LibraryModel.hpp indexes one requested folder on a worker and discards superseded results. Pins, bookmarks and monitor level live in StudioData/Library.xml.
- Audition.hpp decodes local audio, renders a separate MIDI score or creates a library voice on its own worker. A request ID cancels obsolete output. Transport reads a preallocated ring of 48 stereo blocks after mix capture. No audition state goes into the song or the export graph.
- Browser.cpp creates a WebView2 child on demand in StudioData/WebProfile. The owner thread updates bounds and mutes hidden pages. Weak callbacks and explicit close let the controller shut down before its parent. Tests use a separate temporary profile.
- Main.cpp and Studio.hpp own the application, window, editor shell, device manager, snapshot publication, export worker and shutdown. Commands.hpp, Arrange.hpp, Editors.hpp, MixWindow.hpp and Ink.hpp handle actions, drawing and both mixer views.
- Song.hpp defines the typed document, validation limits, tempo and meter sections. Document.hpp owns transactions, 64 undo records in memory, project XML, SHA-256 media checks and MIDI files. Split notes share one timing algorithm between the render and MIDI export paths.
- Transport.hpp owns bounded queues and the sample clock, generated steps, pedal, lead-in and a preallocated take. Engine.hpp renders strips, group sends, external key detection, latency compensation and file exports. Voice.hpp runs built-in instruments.
- Plugins.hpp hosts the allowlisted effects and registered VST3 processors. Scanner.hpp polls a child per selected VST3 candidate. The editor can suspend all plug-ins while preserving the song state. A plug-in that crashes during processing can still bring down the host.
- A region retains the complete note event. Document.hpp computes its intersection with the region for both export and playback. Interaction.hpp computes the nearest project grid or bar, tracks the grab offset and previews the selected track. A three-buffer exchange publishes a new immutable event list at a block boundary while playing. A drag commits once on release. Esc returns to the document timeline. Native MIDI note-offs are issued for displaced scheduled notes.
- NativeWindow.hpp owns one nonmodal window and its keyboard strip. A live editor link holds the active processor across compatible edits. A state change is captured on the UI thread, including before save and export. Bypass, removal or incompatible graph changes detach the window. Offline renders have separate instances. Banks.hpp owns TinySoundFont and sfizz playback. Unchanged library instruments can reuse the device's streaming pool.
- Track and master target lists include VST3 parameters declared writable. Insert identity and parameter IDs persist in schema 2. Parameter writes follow block boundaries. Tempo follows bar sections.
- tests/Host.hpp, Studio.hpp and Interface.hpp exercise DSP, files and simulated input. LiveEditor.hpp and Libraries.hpp exercise the bundled content, active plug-in editors, MIDI events, playback and recall. NativeSession.hpp separately requires real plug-ins and the device check is separately invoked.

The remaining sections describe the target design. In the current preview graph preparation, project I/O and native editor operations happen on the owner thread. The audio thread swaps prepared renderers and returns retired graphs for owner-thread destruction. Worker-based loading, disk-backed recording, a durable edit journal and the assistant service are outstanding.

## The document owns intent

Version a project with stable IDs for tracks, regions, notes, processors, ports, routes, parameters and assets. Use 64-bit sample positions and high-resolution musical positions. Integrate a positive tempo map to convert between quarter notes and samples. Meter changes adjust bar layout and accents. Absolute recordings and video keep time independently. Round once at a scheduled boundary.

**Edit service.** The UI, menu, keyboard, drag or permitted agent creates a typed command. Validate expected revision, target type, destination, ranges, cycles and permissions. Apply to a candidate document. Return the visible diff, reversible record and affected resources. On failure leave the published revision unchanged.

## The renderer owns sound

Compile a directed graph of sources, inserts, sends, returns, keyed inputs, buses and outputs. Resolve topology, channel counts, latency and maximum buffer sizes on a worker. Reuse unchanged processors. Activate the prepared state on a block boundary. Acknowledge it before reclaiming retired state on the owning thread.

**Callback.** Drain bounded input queues. Divide blocks at exact events. Process notes, control changes, gain ramps, routing, metering and output. Preallocate storage. No blocking locks, file access, AI, allocation, window lifetime changes or object destruction here. Reserve emergency note-off capacity and surface overflow.

## Shutdown order

Stop new commands, invalidate the project revision, cancel jobs, finalize armed capture, detach publishing, close native editors on their owning thread, drain callbacks, release processors and join workers. Avoid a worker waiting for the message thread that is joining it.

**Acceptance**  
Stress a graph swap while holding a chord. Confirm no freed instance is accessed. Moving a separator must publish zero audio graph revisions. Compare a deterministic real-time stream with the offline path.

Further reading   [Windows audio](https://learn.microsoft.com/en-us/windows-hardware/drivers/audio/low-latency-audio) · [JUCE hosting](https://docs.juce.com/master/classjuce_1_1AudioPluginFormatManager.html) · [MIDI specifications](https://midi.org/specs)

[Plan index](README.md) · [Requirements](docs/Coverage.md)
