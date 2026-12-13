# Workstation requirements

> Historical product requirements only. For all decisions and scope follow the current project specification. Legacy implementation references, backup and version claims do not apply.

## 4. Technology research and architecture

Before committing to a technology stack, conduct substantial technical research.

Evaluate suitable technologies including, but not limited to:

- C++.
- JUCE.
- Qt.
- Rust and mature Rust audio frameworks.
- Tracktion Engine.
- FluidSynth.
- SFZ-compatible engines.
- Established audio time-stretching and pitch-shifting libraries.
- Steinberg VST3 SDK.
- Native Windows audio interfaces.
- MIDI processing libraries.

These are candidates, not mandatory selections.

Choose the architecture based on real-time performance, plugin compatibility, reliability, maintainability, licensing, development complexity, and long-term extensibility.

Prioritize:

- Low-latency audio processing.
- Native VST plugin compatibility.
- Hardware audio input and output.
- Real-time MIDI processing.
- Efficient multithreading.
- Sample-accurate scheduling where appropriate.
- Reliable project serialization.
- Large project performance.
- Responsive graphical interfaces.
- High-quality audio rendering.
- Crash recovery.
- Extensibility.

Do not select technologies merely because they are easier for an AI agent to generate code for.

Separate real-time audio processing from UI rendering, disk operations, networking, and AI processing.

Avoid blocking operations, unnecessary allocations, file access, and unpredictable locking inside real-time audio callbacks.

Implement an appropriate audio processing graph capable of handling instruments, effects, tracks, folder buses, master routing, and automation.

## 5. Sound libraries and bundled instruments

Vortex should include a substantial collection of freely distributable instruments and sound libraries, allowing users to begin composing immediately after installation.

Include a complete default General MIDI instrument library, covering the standard 128 melodic programs and appropriate percussion mappings.

Research and acquire suitable libraries from the following sources:

### Musical Artifacts

https://musical-artifacts.com/

Identify useful soundfonts and instrument libraries, including General MIDI collections, acoustic instruments, orchestral instruments, synthesizers, percussion, and other sounds.

### Awesome Soundfonts

https://github.com/ad-si/awesome-soundfonts

Review the repository and its linked soundfont resources.

### Free Soundfonts 2019

https://archive.org/download/free-soundfonts-sf2-2019-04

Inspect the available archive contents, file sizes, formats, duplication, and licensing.

### Salamander Drum Kit

https://sfzinstruments.github.io/drums/salamander/

Acquire and integrate the appropriate instrument library.

### Virtual Playing Orchestra

https://virtualplaying.com/virtual-playing-orchestra/

Acquire and integrate the available orchestral instruments, subject to applicable licensing conditions.

### Asset management requirements

Organize acquired content by:

- Provider.
- Author.
- Instrument family.
- Instrument name.
- File format.
- License.
- Version.

Support SF2 and SFZ instruments and their associated sample files.

Build an automated asset acquisition and verification system where practical.

Track the source URL, download date, version, file size, checksum, license, attribution requirements, and redistribution permissions of acquired assets.

Do not assume that content described as free is automatically open source or legally redistributable.

Separate assets into:

- Approved for commercial redistribution.
- Approved with attribution or other conditions.
- Free for personal use but not redistribution.
- Unverified licensing.
- Incompatible with product distribution.

Aim to acquire the requested collections comprehensively where permitted. However, estimate storage requirements and avoid unnecessarily downloading massive duplicates or distributing unauthorized material.

Consider a downloadable content manager for exceptionally large sound libraries.

## 6. Native VST plugin hosting

**Native VST hosting is a core, non-negotiable requirement of Vortex.**

Vortex must function as a genuine plugin host rather than simply displaying plugin names or simulating their behavior.

Support:

- VST3 instruments.
- VST3 audio effects.
- VST2 instruments where technically and legally permissible.
- VST2 audio effects where technically and legally permissible.
- Third-party synthesizers.
- Third-party samplers.
- Third-party mixing and mastering plugins.
- Native plugin graphical interfaces.
- Plugin parameter discovery.
- Plugin automation.
- Plugin presets and state restoration.
- MIDI input and audio output.
- Mono and stereo processing.
- Multiple plugin instances.
- Multi-output instruments where supported.
- Sidechain routing where supported.
- Plugin latency compensation.
- Offline rendering.

Investigate support for additional plugin formats, such as CLAP, where doing so is architecturally beneficial.

### Plugin discovery

At startup, and whenever manually requested, scan standard and user-configured plugin directories.

On Windows, inspect appropriate locations including:

- Common system-wide VST3 directories.
- Standard VST2 installation directories.
- User-specific plugin directories.
- Custom directories selected through settings.
- Vortex's bundled plugin directories.

Provide a plugin manager that allows users to:

- Add or remove search directories.
- Rescan plugins.
- Search and filter plugins.
- Enable or disable individual plugins.
- Identify failed plugins.
- Retry failed scans.
- View plugin information and compatibility.

Use an isolated scanning process where practical so a defective plugin cannot crash the entire application during discovery.

Investigate plugin process isolation and recovery for runtime failures.

Persist a plugin discovery cache to avoid unnecessarily scanning every plugin on every startup.

Handle unavailable, moved, incompatible, and missing plugins gracefully.

### Bundled plugin collection

Research and acquire freely redistributable plugins from:

**Linux Studio Plugins Project**

https://lsp-plug.in/?page=plugins

**Free Music Plugins Collection**

https://github.com/spnw/free-music-plugins

**Surge XT**

https://surge-synthesizer.github.io/

Surge XT should be included with Vortex if the applicable distribution requirements can be satisfied.

Build a useful default collection containing:

- Equalizers.
- Compressors.
- Limiters.
- Reverbs.
- Delays.
- Saturation.
- Distortion.
- Chorus.
- Modulation effects.
- Noise gates.
- Spectrum analyzers.
- Synthesizers.
- Utility plugins.
- Mixing and mastering tools.

Investigate each plugin's Windows compatibility, actual plugin format, dependencies, and redistribution rights.

Do not assume that every REAPER-compatible plugin is a standalone VST or can legally be bundled with Vortex.

## 7. Application design and visual identity

Design Vortex as a modern, premium, professional digital audio workstation.

Study the workflows and design principles of established DAWs such as:

- FL Studio.
- Ableton Live.
- Logic Pro.
- REAPER.
- Bitwig Studio.
- Studio One.
- Cubase.

Use these applications as references for functionality and usability, not as templates to copy directly.

Create an original and consistent visual identity.

The interface should feature:

- A professional dark theme.
- Clear visual hierarchy.
- Resizable and collapsible panels.
- Consistent iconography.
- Customizable track colors.
- Responsive controls.
- Smooth scrolling and zooming.
- High-DPI support.
- Keyboard shortcuts.
- Accessible tooltips.
- Clear visual indicators for recording, playback, automation, and selection.

Avoid a generic web-dashboard appearance.

The application should feel like a dedicated professional music production environment.

## 8. Project dashboard

When Vortex is launched, display a project dashboard.

Include:

- Recent projects.
- Create new project.
- Open existing project.
- Project templates.
- Project storage location.
- Searchable project library.
- Folder-based project organization.
- Project metadata.
- Recently modified projects.

Below the recent projects section, provide a folder view displaying projects inside the configured project storage directory.

Projects should preserve their complete state, including instruments, plugins, plugin parameters, audio files, MIDI, automation, routing, track organization, tempo maps, and musical settings.

Implement autosaving, recovery, backup versions, and protection against corrupted project files.

## 9. Main DAW workspace

The main workspace should consist of five primary regions:

1. Top menu and transport controls.
2. Left-hand track management sidebar.
3. Central timeline and arrangement editor.
4. Expandable bottom editing panel.
5. Collapsible right-hand AI and file explorer panel.

All major panels should be resizable where appropriate.

The central arrangement editor should remain the primary workspace.

## 10. Header, menus, and transport controls

The top header should include:

### File menu

- New project.
- Open project.
- Save.
- Save as.
- Import.
- Export.
- Project settings.
- Recent projects.
- Exit.

### Audio routing and configuration

Allow users to configure:

- Audio driver.
- Audio engine.
- Input devices.
- Output devices.
- Input channels.
- Output channels.
- Sample rate.
- Buffer size.
- Monitoring.
- Audio latency.

Investigate and support appropriate Windows audio systems, including ASIO, WASAPI, and relevant fallback interfaces such as DirectSound where practical.

### Transport controls

Include:

- Play.
- Pause.
- Stop.
- Record.
- Metronome.
- Loop playback.
- Playback position.
- Tempo.
- Time signature.
- Musical key.
- Count-in.

The metronome must remain synchronized with playback, tempo changes, and time-signature changes.

### Recording

When recording is enabled and the playhead is moving, relevant user actions should be captured in the appropriate form:

- MIDI note clips.
- Audio recordings.
- Drum pad performances.
- Generated chords.
- Generated arpeggios.
- Automation recordings.

Implement track arming, recording modes, and appropriate monitoring behavior.

Avoid recording unrelated UI activity.

## 11. Global musical key and transposition

The project should default to C major.

Provide a global musical key selector supporting major and minor keys, with an architecture extensible to additional scales and modes.

When a user changes the project's key, display a confirmation dialog asking whether they want to transpose the entire composition.

If the user selects No, cancel the requested global transposition.

If Yes, apply the appropriate transposition to eligible musical material.

Support:

- Chromatic transposition.
- Scale-aware transposition.
- Enharmonic spelling.
- Sharps and flats.
- Relative major and minor relationships.
- Key signatures.
- Modal relationships where supported.
- Non-destructive audio pitch shifting.

Changing from C major to D major should appropriately transpose melodic and harmonic material by two semitones.

Changing between different scale types or modes may require scale-degree mapping rather than a simple semitone offset.

Research and implement musically correct behavior.

Do not blindly transpose percussion, drum pads, unpitched samples, or tracks marked as excluded.

Preserve the original material so changes can be undone.

Clearly distinguish between changing the project's musical metadata, transposing its musical content, and automating global pitch changes.

## 12. Track management

Support the following track types:

- Instrument tracks.
- Audio tracks.
- Sampler tracks.
- Drum pad tracks.
- Folder tracks.
- Bus tracks.
- Master track.

Provide an Add Track button that allows users to choose a track type.

Every applicable track header should include:

- Customizable instrument icon.
- Editable track name.
- Customizable track color.
- Volume control.
- Real-time volume meter.
- Pan control.
- Solo.
- Mute.
- Record arm.
- Open editor button.

Multiple tracks may be soloed simultaneously.

Implement correct interactions between solo, mute, folder routing, and master routing.

Support adding, deleting, duplicating, reordering, grouping, and moving tracks.

### Instrument selection

When creating an instrument track, display a searchable instrument browser containing:

- Soundfonts.
- SFZ instruments.
- Built-in instruments.
- VST instruments.
- Bundled synthesizers.
- User-installed instruments.

Allow filtering by provider, author, instrument family, format, and alphabetical order.

Clearly distinguish instrument plugins from effect plugins.

## 13. Timeline and arrangement editor

The timeline is where users construct their compositions.

Display tracks horizontally and arrange musical events against a bar-and-beat grid.

A track section is referred to as a clip.

Support:

- MIDI clips.
- Audio clips.
- Automation clips or lanes.
- Dragging.
- Resizing.
- Splitting.
- Copying.
- Pasting.
- Duplicating.
- Looping.
- Snapping.
- Quantization.
- Multiple selections.
- Timeline zooming.
- Undo and redo.

MIDI clips must follow the project's musical timing.

Audio clips should preserve their original playback speed and duration by default unless time-stretching is explicitly enabled or adjusted.

Design the timeline with a consistent relationship between musical time and absolute sample time.

Support tempo and time-signature changes without introducing synchronization errors.

### MIDI editor

Implement a dedicated piano-roll editor supporting:

- Note creation.
- Note deletion.
- Note movement.
- Note duration.
- Velocity.
- Quantization.
- Multi-note selection.
- Chord editing.
- Scale highlighting.
- Snap-to-grid.
- Transposition.
- Copy and paste.
- MIDI import and export.

Recorded virtual keyboard performances should produce fully editable MIDI clips.

## 14. Virtual keyboard

When the user selects Open on an instrument track, expand the bottom editing panel to approximately 30% of the application height by default.

Display an interactive piano keyboard.

The keyboard should respond to mouse input, computer keyboard input, and external MIDI controllers.

### Computer keyboard mapping

Use a piano-style mapping similar to:

| Piano note | Computer key |
|---|---|
| C | A |
| C# | W |
| D | S |
| D# | E |
| E | D |
| F | F |
| F# | T |
| G | G |
| G# | Y |
| A | H |
| A# | U |
| B | J |
| C, next octave | K |
| C# | O |
| D | L |
| D# | P |
| E | Semicolon |
| F | Configurable adjacent key |

Refine the remaining mapping to ensure logical keyboard positioning and avoid contradictory note assignments.

Allow users to customize keyboard mappings.

Provide octave selection across the supported MIDI note range, including appropriate octave positions from C0 through C8.

Include:

- Horizontal keyboard scrolling.
- Octave shifting.
- Velocity controls.
- Sustain.
- Pitch bend where applicable.
- Visual note highlighting.
- External MIDI input selection.

Handle focus changes, repeated keyboard events, and note release correctly to prevent stuck notes.

## 15. Intelligent chord generator

Within the virtual keyboard panel, provide an expandable chord generator.

The chord generator should be capable of converting single notes into musically appropriate chords.

Include:

- On/off control.
- Musical key selector.
- Scale selector.
- Optional project-key synchronization.
- Chord preview.
- Chord inversion controls.
- Complexity adjustment.
- Voicing and spacing adjustment.

### Two-dimensional chord control

Create a square XY control surface with a draggable point.

The vertical axis represents harmonic complexity.

The horizontal axis represents chord spacing and voicing.

Increasing complexity should progressively introduce appropriate harmonic variations, including:

- Triads.
- Seventh chords.
- Ninth chords.
- Eleventh chords.
- Thirteenth chords.
- Suspended chords.
- Added-tone chords.
- Altered chords.
- Other contextually appropriate harmonies.

Do not apply the same chord-extension rules blindly to every scale degree.

Research diatonic harmony, functional harmony, chord construction, voice leading, inversions, scale relationships, and musically appropriate tensions.

For example, in C major:

- C is the tonic major chord.
- D is a minor chord.
- E is a minor chord.
- F is a major chord.
- G is a major chord with dominant function.
- A is a minor chord.
- B is a diminished chord.

The chord generator should understand these relationships and construct suitable variations according to the selected scale, root, and complexity.

Minor chords should not automatically become suspended chords simply because complexity increases. Determine appropriate chord families using accurate music theory.

Increasing spacing should produce progressively wider voicings using:

- Inversions.
- Octave displacement.
- Open voicings.
- Spread triads.
- Register distribution.
- Appropriate doubling.
- Voice-leading principles.

The generated chords must sound musically coherent rather than random.

When recording, capture the generated MIDI notes themselves so they can subsequently be edited.

## 16. Arpeggio generator

Provide an expandable arpeggiator within the virtual keyboard panel.

The arpeggiator should work with manually played notes, generated chords, and external MIDI input.

Support:

- On/off.
- Tempo synchronization.
- Note rate.
- Swing.
- Gate length.
- Octave range.
- Velocity settings.
- Latch mode.
- Ascending patterns.
- Descending patterns.
- Alternating patterns.
- Random patterns.
- Custom patterns.
- Retrigger behavior.

Provide note divisions including:

1/1, 1/2, 1/4, 1/8, 1/16, 1/32, 1/64, and 1/128.

Consider dotted and triplet subdivisions.

The arpeggiator must remain synchronized with the project's tempo and transport.

When recording generated arpeggios, capture the actual generated MIDI events.

Design the MIDI processing chain so that the chord generator can feed the arpeggiator without timing or note-release problems.

## 17. Audio editor

When the user opens an audio track, display the audio editor instead of the virtual keyboard.

Support:

- Waveform visualization.
- Audio importing.
- Drag-and-drop.
- Trimming.
- Splitting.
- Fades.
- Gain adjustment.
- Pitch shifting.
- Time stretching.
- Playback speed adjustment.
- Reverse playback.
- Looping.
- Audio normalization.
- Non-destructive editing.

Where practical, distinguish between changing playback speed and changing duration while preserving pitch.

Use appropriate audio-processing algorithms to maintain sound quality.

The audio editor should integrate naturally with the timeline and support undo and redo.

## 18. Effects panel and plugin interfaces

The bottom editing panel should contain two primary tabs:

- Instrument / Virtual Keyboard / Audio Editor.
- FX.

Selecting FX should display the track's instrument and its complete effects chain.

### Instrument slot

The first slot should represent the source instrument.

For VST instruments, opening this slot should display the plugin's actual native interface.

For example, opening a Surge XT instrument should display the genuine Surge XT plugin editor with its synthesis controls.

### Effects chain

To the right of the instrument slot, provide an Add Effect button.

Display a searchable browser containing installed effects, filtered by provider, author, category, and format.

Each added effect should appear as a module containing:

- Plugin name.
- Enable or bypass control.
- Exposed adjustable parameters.
- Scrollable parameter controls.
- Open native plugin editor button.
- Preset selection where supported.

Allow users to:

- Add effects.
- Remove effects.
- Reorder effects.
- Duplicate effects.
- Bypass effects.
- Save and load effect-chain presets.

The audio processing order must reflect the displayed effects order.

Changes in native plugin interfaces should synchronize with Vortex's parameter controls wherever supported.

Persist the complete plugin state inside project files.

## 19. Automation system

Implement a comprehensive, unified automation system.

When a user right-clicks an automatable parameter, display a Create Automation option.

Automatable parameters should include:

- Track volume.
- Track pan.
- Mute where appropriate.
- Instrument parameters.
- VST effect parameters.
- Tempo.
- Global pitch or key-related controls.
- Time signature.
- Folder parameters.
- Master track parameters.

Distinguish between continuous automation, discrete events, and musical timeline events.

For example, time-signature changes should not be interpolated like volume automation.

Provide a dedicated automation view accessible from the main header.

Each track should have a dropdown allowing users to choose existing automation lanes or create new ones.

Include:

- Automation points.
- Linear interpolation.
- Stepped interpolation.
- Curved interpolation.
- Point editing.
- Drawing.
- Copy and paste.
- Automation clips.
- Recording of parameter movements.
- Master automation.
- Folder automation.

When a parameter is controlled by automation, its ordinary control should indicate that it is automated and direct the user to its automation editor.

Provide an explicit automation disable or override mechanism rather than leaving parameters permanently inaccessible.

Evaluate automation in synchronization with the audio engine.

## 20. Sampler instrument

Create a built-in sampler track type.

Allow the user to import or drag an audio file into the sampler.

By default, assign the original sample pitch to MIDI note 60 (middle C), while allowing the root note to be changed.

Playing notes above or below the root note should transpose the sample accordingly.

Include:

- Waveform display.
- Root note.
- Pitch adjustment.
- Fine tuning.
- Sample start and end.
- Loop start and end.
- Attack.
- Decay.
- Sustain.
- Release.
- Gain.
- Pan.
- Playback speed.
- Filters.
- Polyphony.
- Reverse playback.

Support three primary playback modes:

- One-shot: plays the sample once.
- Gate: responds to note-on and note-off.
- Loop: repeats the designated region according to the selected release behavior.

Support both pitch-linked playback and independent time/pitch processing where practical.

The sampler should behave as a playable MIDI instrument and support recording and automation.

## 21. Drum pad instrument

Create a built-in drum pad track type.

Support configurable layouts containing:

- 16 pads.
- 24 pads.
- 32 pads.

Users should be able to drag audio files onto individual pads or select files manually.

Every pad should have independent controls similar to the sampler, including:

- Pitch.
- Attack.
- Decay.
- Sustain.
- Release.
- Volume.
- Pan.
- Sample boundaries.
- Playback mode.
- Loop behavior.

For the 16-pad configuration, use the default computer keyboard mapping:

| 1 | 2 | 3 | 4 |
|---|---|---|---|
| Q | W | E | R |
| A | S | D | F |
| Z | X | C | V |

Develop intuitive extended mappings for the 24-pad and 32-pad configurations.

Allow customization.

Assign pads to distinct MIDI note identifiers so performances can be recorded and edited through MIDI clips.

Support pad choke groups, overlapping samples, velocity sensitivity, and external MIDI drum controllers where practical.

## 22. Track folders and group processing

Allow users to create folder tracks and move existing tracks into or out of folders.

Support:

- Collapsible folders.
- Nested folders where architecturally appropriate.
- Folder naming.
- Folder coloring.
- Folder volume.
- Folder pan.
- Folder mute.
- Folder solo.
- Folder effects.
- Folder automation.
- Group processing.

Folder tracks should support routing child tracks into a shared processing bus.

Keep visual organization and audio routing explicit so users understand how tracks are processed.

## 23. Integrated AI music production agent

One of Vortex's defining features is a deeply integrated artificial intelligence agent.

Create a collapsible right-hand panel containing an AI assistant capable of understanding and manipulating the active DAW project.

The AI must not merely provide conversational suggestions. It should be capable of performing actual production tasks through structured application tools.

### AI providers

Investigate integration with:

- OpenAI.
- OpenAI Codex or supported coding/agent CLI tools.
- Google Gemini.
- Gemini CLI.
- Google Antigravity where supported.
- Other compatible model providers in the future.

Research official authentication methods, supported SDKs, CLI integration mechanisms, MCP compatibility, and provider restrictions.

Where officially supported, allow users to authenticate through their existing provider accounts.

Do not assume consumer subscriptions automatically grant API access or authorize third-party use.

Never extract credentials from browser sessions or bypass authentication mechanisms.

Design a provider abstraction layer so the underlying AI model can be changed without rebuilding the DAW integration.

### AI capabilities

The AI should be able to:

- Inspect the entire project.
- Understand project tempo and key.
- Inspect track arrangements.
- Inspect MIDI notes.
- Understand existing chord progressions.
- Search available instruments.
- Search installed VST plugins.
- Create instrument tracks.
- Create audio tracks.
- Load instruments.
- Add effects.
- Modify plugin parameters.
- Create melodies.
- Create chord progressions.
- Create basslines.
- Create drum patterns.
- Create orchestral arrangements.
- Write and modify MIDI clips.
- Edit existing arrangements.
- Modify automation.
- Organize tracks.
- Analyze audio.
- Assist with mixing.
- Assist with mastering.
- Recommend production improvements.
- Execute multi-step creative workflows.

The AI should understand project context rather than treating every request as an isolated instruction.

For example, a user should be able to request:

"Create a cinematic orchestral arrangement in D minor at 90 BPM, using strings, brass, percussion, and a gradually evolving synthesizer. Add appropriate dynamics, reverb, and automation."

The AI should be capable of executing the relevant production actions through its available tools.

## 24. Dedicated Vortex MCP server

Build a comprehensive Model Context Protocol server that exposes structured Vortex functionality to authorized AI agents.

The MCP server should communicate with the DAW through a secure, documented application interface.

Develop tools conceptually similar to:

### Project tools

- `get_project_state`
- `get_project_metadata`
- `get_tempo_map`
- `get_time_signature_map`
- `get_project_key`
- `set_project_tempo`
- `set_project_key`

### Track tools

- `list_tracks`
- `create_track`
- `delete_track`
- `rename_track`
- `move_track`
- `create_folder`
- `set_track_volume`
- `set_track_pan`
- `set_track_mute`
- `set_track_solo`

### Instrument and plugin tools

- `list_available_instruments`
- `list_available_plugins`
- `search_instruments`
- `search_plugins`
- `load_instrument`
- `add_effect`
- `remove_effect`
- `get_plugin_parameters`
- `set_plugin_parameter`
- `load_plugin_preset`

### MIDI and composition tools

- `get_midi_clips`
- `create_midi_clip`
- `insert_midi_notes`
- `modify_midi_notes`
- `delete_midi_notes`
- `transpose_midi_clip`
- `quantize_midi_clip`
- `analyze_chord_progression`
- `get_scale_information`

### Audio tools

- `import_audio`
- `get_audio_clip`
- `analyze_audio`
- `modify_audio_clip`
- `set_audio_pitch`
- `set_audio_stretch`
- `render_audio_preview`

### Automation tools

- `list_automation`
- `create_automation`
- `insert_automation_points`
- `modify_automation`
- `remove_automation`

### Transport and rendering tools

- `play`
- `pause`
- `stop`
- `set_playhead`
- `render_project`
- `export_project`

These are proposed tool names. Improve the interface as necessary.

Use structured schemas, validated parameters, consistent object identifiers, and descriptive error messages.

Support batch operations to avoid requiring a separate AI tool call for every individual MIDI note.

Implement transactional project modifications so AI-generated changes can be grouped into meaningful undo operations.

Provide permission controls, action previews, audit logs, and confirmation mechanisms for destructive operations.

Ensure AI processing cannot block or interrupt the real-time audio engine.

Treat imported files, plugin metadata, and other external content as untrusted data.

## 25. Integrated file explorer

The right-hand panel should contain two primary tabs:

- AI Assistant.
- File Explorer.

The file explorer should allow users to browse accessible directories on their computer.

Include:

- Directory navigation.
- Search.
- Favorite folders.
- Recent folders.
- File-type filtering.
- Drag-and-drop.
- Audio preview.
- Waveform display.

When the user single-clicks an audio file, play an audio preview and display its waveform at the bottom of the panel.

Do not require double-clicking or opening a separate audio player.

Allow previews to be stopped, restarted, and volume-adjusted.

Keep preview audio separate from the project's recorded and exported audio unless explicitly routed otherwise.

Users should be able to drag files directly into:

- Audio tracks.
- The timeline.
- Samplers.
- Drum pads.
- Compatible instrument slots.

Below the tab selector, include a dropdown for favorited sound-library folders.

## 26. Mixing, rendering, and project export

For Vortex to function as a complete DAW, implement a coherent mixing and export system.

Include:

- Track gain staging.
- Master volume.
- Stereo metering.
- Clipping indicators.
- Bus routing.
- Effect processing.
- Latency compensation.
- Master effects.
- Audio input monitoring.

Support appropriate export formats including WAV, FLAC, and MIDI, with additional compressed audio formats where licensing and available libraries permit.

Provide configurable:

- Sample rate.
- Bit depth.
- Export range.
- Full-project rendering.
- Individual track stems.
- Normalization options.
- Dithering where appropriate.
- Effect tails.

Verify that offline rendering reproduces the intended project sound and correctly handles instruments, automation, routing, and effects.

## 27. Performance and reliability requirements

Vortex should be capable of handling legitimate music production workloads.

Design for:

- Large MIDI arrangements.
- Hundreds of clips.
- Numerous simultaneous tracks.
- Multiple VST instances.
- Large sample libraries.
- Extended recording sessions.
- Complex automation.
- Low audio latency.
- Efficient memory management.
- Responsive interaction during playback.

Implement suitable diagnostic tools for CPU usage, audio dropouts, plugin failures, and audio processing performance.

Do not sacrifice audio stability for graphical effects or AI functionality.

Implement defensive programming around plugin loading, project files, external assets, and asynchronous operations.

## 28. Testing and verification

Testing is a continuous part of development, not merely a final step.

Create automated tests where appropriate for:

- MIDI note scheduling.
- Tempo conversion.
- Time signatures.
- Audio processing.
- Transposition.
- Music theory calculations.
- Chord generation.
- Arpeggiation.
- Plugin discovery.
- Plugin state restoration.
- Automation interpolation.
- Project saving and loading.
- Undo and redo.
- Sampler playback.
- Drum pad playback.
- Audio routing.
- MCP tool validation.
- AI-generated project operations.

Perform integration and end-to-end testing.

Verify complete workflows such as:

1. Create a project.
2. Load an actual VST instrument.
3. Play the instrument through the virtual keyboard.
4. Record a MIDI performance.
5. Edit the recording in the piano roll.
6. Add a genuine VST effect.
7. Automate an exposed plugin parameter.
8. Save and reopen the project.
9. Verify that the plugin state is restored.
10. Render the project to an audio file.
11. Verify the rendered output.

Where testing requires actual audio hardware or graphical interaction unavailable in your environment, document the limitation and provide reproducible manual testing instructions.

Do not mark a feature as fully verified when it has only passed compilation.

## 29. Development roadmap

Create a dependency-aware implementation roadmap.

A suggested order is:

### Phase 1 — Research and architecture

- Technology selection.
- Dependency research.
- Licensing analysis.
- Repository initialization.
- Technical architecture.
- Persistent project documentation.

### Phase 2 — Core audio engine

- Audio devices.
- Audio processing graph.
- Transport.
- MIDI scheduling.
- Playback.
- Track abstraction.
- Audio routing.

### Phase 3 — Native plugin hosting

- VST discovery.
- VST loading.
- Plugin processing.
- Plugin interfaces.
- Parameter exposure.
- State persistence.

### Phase 4 — Core DAW workspace

- Project dashboard.
- Timeline.
- Track management.
- Recording.
- MIDI editor.
- Project serialization.

### Phase 5 — Instruments and creative tools

- Soundfont support.
- SFZ support.
- Virtual keyboard.
- Chord generator.
- Arpeggiator.
- Sampler.
- Drum pads.

### Phase 6 — Advanced production tools

- Audio editor.
- Automation.
- Effects chains.
- Folder routing.
- Mixing.
- Exporting.

### Phase 7 — AI and MCP integration

- MCP server.
- Project inspection tools.
- Project mutation tools.
- AI provider integration.
- AI interface.
- Multi-step AI production workflows.

### Phase 8 — Content integration

- Sound library acquisition.
- Plugin bundling.
- Asset organization.
- Content manager.
- Licensing verification.

### Phase 9 — Refinement and distribution

- UI refinement.
- Performance optimization.
- Regression testing.
- Crash recovery.
- Windows installer.
- Documentation.
- Distribution preparation.

Adjust this roadmap if technical dependencies suggest a better implementation order.

Develop functional vertical slices throughout the project rather than building every subsystem in isolation before testing integration.

## 30. Definition of completion

A feature is considered complete only when:

- Its underlying functionality is implemented.
- Its interface is implemented where applicable.
- It integrates with relevant subsystems.
- Appropriate error handling exists.
- Its state is saved and restored where applicable.
- Undo and redo are supported where appropriate.
- It has been tested.
- Its limitations are documented.
- It does not introduce known critical regressions.

Do not mark features as complete based on placeholder interfaces, stub functions, hardcoded outputs, simulated plugin behavior, or untested assumptions.

Classify development status accurately as planned, in progress, implemented but unverified, verified, or blocked.
