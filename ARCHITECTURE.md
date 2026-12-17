# What runs on each thread

> The song is the source of truth. The audio callback consumes a prepared snapshot. The user can keep playing while a sample or AI response loads.

## Implemented in 0.3.1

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
