# Workflow requirements

> Historical product requirements only. For all decisions and scope follow the current project specification. Legacy implementation references, backup and version claims do not apply.

## 4. Resizable individual track heights

Every track in the left-hand track sidebar must support independent vertical resizing.

When the mouse hovers over the bottom boundary of a track row, change the cursor to a vertical resize cursor.

When the user clicks and drags that boundary:

- Dragging downward increases the track height.
- Dragging upward decreases the track height.
- The corresponding timeline lane changes height simultaneously.
- All following tracks reposition automatically.
- Existing clips remain correctly aligned with their tracks.

Support resizing:

- Instrument tracks.
- Audio tracks.
- Sampler tracks.
- Drum pad tracks.
- Folder tracks.
- Bus tracks.
- Master tracks, where displayed.
- Visible automation lanes.

Implement reasonable minimum and maximum heights.

At small heights, simplify or hide secondary track controls rather than allowing controls to overlap.

At large heights, expand available waveform, MIDI, and automation visualization space.

Track resizing must be visually responsive.

Do not reconstruct the audio processing graph merely because a track's graphical height changes.

Store track height preferences persistently. Restore them when reopening the project.

### Acceptance criteria

- Resizing a track never modifies its musical content.
- The left sidebar and timeline remain perfectly aligned.
- Vertical scrolling remains synchronized.
- Resizing works during playback without audio interruption.
- Folder expansion and collapse preserve child-track heights.
- Project save and reload preserve track heights.

## 5. Resizable application panels

Extend resizing functionality to all appropriate sections of the Vortex interface.

Provide draggable boundaries between:

- Left track sidebar and timeline.
- Timeline and bottom editing panel.
- Timeline and right-hand sidebar.
- Virtual keyboard and its auxiliary tools, where practical.
- Piano roll and associated editor sections.
- FX panel sections.
- AI, browser, and file explorer subpanels.
- Other appropriate split-panel layouts.

Use suitable horizontal or vertical resize cursors.

Support smooth resizing, appropriate minimum dimensions, maximum dimensions, and collapse/expand behavior.

Persist the user's workspace layout across application restarts.

Provide a Reset Workspace Layout option in settings.

Do not allow dragging a panel boundary to make essential application controls permanently inaccessible.

## 6. Simplified automation toggle

Redesign the existing automation button.

The automation button should be a simple on/off visibility toggle.

Do not use a separate workspace that replaces or hides the normal arrangement editor.

### Automation enabled

When the toggle is on:

- Display automation lanes directly within the existing arrangement timeline.
- Show automation underneath their associated tracks.
- Allow users to expand or collapse automation lanes individually.
- Allow selection of existing automatable parameters.
- Allow creation of new automation lanes.
- Allow editing automation points, curves, and clips.
- Allow folder and master automation to appear alongside regular tracks.

The user must still be able to view and edit MIDI and audio clips while automation is visible.

### Automation disabled

When the toggle is off:

- Hide the automation lanes.
- Restore the ordinary arrangement layout.
- Preserve all automation data.
- Continue processing automation during playback and rendering.

This button controls visibility only.

Turning off the automation display must not disable automation processing, delete automation data, or alter the sound of the project.

Preserve automation selection, lane expansion states, and appropriate lane heights when toggling visibility.

## 7. Unified selection system

Implement a consistent selection model throughout the editing interface.

Users should be able to select:

- Individual tracks.
- Multiple tracks.
- MIDI clips.
- Audio clips.
- MIDI notes.
- Automation points.
- Automation clips.
- FX plugins.
- File explorer items where appropriate.

Support:

- Single-click selection.
- Ctrl-click to add or remove items from a selection.
- Shift-click range selection where appropriate.
- Clicking and dragging across empty timeline space to draw a selection rectangle.
- Dragging selected groups together.
- Clicking empty space to clear selection.
- Escape to cancel the current selection or drag operation.
- Ctrl+A to select all items within the currently focused editor.

Make the selection state visually obvious.

The selection architecture should support reusable editing commands rather than implementing unrelated copy, paste, and delete behavior in every individual GUI component.

Use stable document identifiers rather than relying on row indexes or pointers that may become invalid after project changes.

## 8. Keyboard shortcuts

Implement a centralized, context-sensitive keyboard shortcut system.

Required default shortcuts:

| Shortcut | Action |
|---|---|
| Spacebar | Start playback when stopped; stop playback when playing |
| S | Split selected clips at the current playhead |
| Backspace | Delete selected editable items |
| Delete | Delete selected editable items |
| Ctrl+X | Cut selection |
| Ctrl+C | Copy selection |
| Ctrl+V | Paste clipboard contents |
| Ctrl+Z | Undo |
| Ctrl+Y | Redo |
| Ctrl+Shift+Z | Alternative redo |
| Ctrl+A | Select all within the focused editor |
| Escape | Cancel current operation or clear selection |

If recording is active, pressing Spacebar should stop playback, finish recording, and commit the recorded clip.

### Context-sensitive shortcut handling

Pay close attention to conflicts with:

- The computer-based virtual piano keyboard.
- Drum pad keyboard mappings.
- Text input fields.
- Track renaming.
- The AI prompt input.
- The embedded web browser.
- Native VST and CLAP plugin windows.

For example, pressing S while playing the virtual keyboard should play the mapped musical note, not split a clip.

Pressing Backspace while typing should delete text, not delete a selected track.

When the browser or a third-party plugin has keyboard focus, respect its own shortcuts.

Implement a documented focus and command-routing system to prevent ambiguous behavior.

Consider user-customizable keyboard shortcuts and expose the architecture for future shortcut customization.

## 9. Universal clipboard

Develop a typed Vortex clipboard capable of copying, cutting, and pasting actual project objects.

Support:

- MIDI clips.
- Individual MIDI notes.
- Groups of MIDI notes.
- Audio clips.
- Automation points.
- Automation clips.
- Entire automation lanes where compatible.
- Tracks.
- Groups of tracks.
- Folder tracks and their children.
- FX plugins.
- Complete FX chains.

### MIDI clipboard

Preserve:

- Note pitches.
- Note start times.
- Note durations.
- Velocities.
- Channel information.
- Relevant expression data.
- Relative timing between copied items.

### Audio clipboard

Preserve:

- Source asset references.
- Source offsets.
- Clip duration.
- Pitch adjustments.
- Time-stretch settings.
- Gain.
- Fades.
- Loop settings.
- Other clip-specific processing.

Copying an audio clip inside a project should not unnecessarily duplicate the underlying audio file.

### Automation clipboard

Preserve:

- Automation values.
- Relative timing.
- Interpolation curves.
- Parameter identifiers.
- Relevant modulation or automation metadata.

When pasting automation onto an incompatible parameter, reject the operation clearly rather than silently applying incorrect values.

### FX clipboard

Users must be able to copy an effect plugin, including its current settings, and paste it onto another compatible track.

Preserve:

- Plugin format.
- Unique plugin identifier.
- Serialized plugin state.
- Exposed parameters.
- Bypass state.
- Routing information where compatible.

Create an independent plugin instance when pasting. Do not accidentally share a mutable processor instance between tracks.

Support copying an entire FX chain with all plugin settings intact.

Handle unavailable plugins gracefully.

### Track clipboard

When copying tracks, preserve their relevant instruments, clips, effects, settings, and automation.

Assign new object identifiers to duplicated tracks, clips, and automation objects.

Remap internal references appropriately.

Pasting a folder should preserve its internal hierarchy.

### Clipboard behavior

When pasting timeline objects, use the playhead as the default insertion position and preserve relative timing between copied items.

Allow compatible cross-project copying where practical.

Treat cut, paste, duplication, and grouped deletion as undoable transactions.

Validate a destination before completing a cut-and-paste move so incompatible destinations cannot cause data loss.

---

## 10. Clip dragging between compatible tracks

Allow existing timeline clips to be moved horizontally and vertically by dragging.

### MIDI compatibility

MIDI clips may be moved between:

- Instrument tracks.
- Sampler tracks.
- Drum pad tracks.

These tracks share MIDI playback as their underlying clip type.

When moving a MIDI clip to a different instrument, preserve its notes, velocities, timing, duration, and relevant expression.

Do not automatically transpose notes or remap drum assignments unless the user explicitly requests it.

### Audio compatibility

Audio clips may be moved between compatible audio tracks.

Preserve all clip-specific editing settings and source asset references.

### Incompatible destinations

When hovering over an incompatible track:

- Display a clear invalid-drop visual state.
- Change the cursor appropriately.
- Do not modify the project.

When the mouse is released over an incompatible destination, return the clip to its original position.

The clip should visibly snap or animate back where practical.

Never delete or silently convert the clip.

### Additional behavior

Support moving multiple selected clips as a group.

Preserve their relative horizontal timing and vertical track relationships wherever compatible.

For grouped moves, reject the complete operation if an essential destination is incompatible rather than partially moving objects unexpectedly.

Support snapping to the timeline grid.

Allow appropriate modifier keys to temporarily disable snapping or duplicate clips while dragging.

Do not continuously mutate the project document during every mouse-movement event. Use a visual drag preview and commit the final valid operation as a single undoable transaction.

## 11. Clip splitting

Pressing S should split selected compatible clips at the current playhead position.

Also provide Split at Playhead through the right-click context menu.

For audio clips:

- Preserve source offsets correctly.
- Preserve gain and pitch settings.
- Preserve appropriate fades.
- Preserve time-stretch information.
- Ensure the resulting clips play the correct portions of the source audio.
- Avoid introducing clicks unnecessarily.

For MIDI clips:

- Preserve all notes on their appropriate sides of the split.
- Handle notes crossing the split boundary deterministically.
- Define how sustained notes are divided and retriggered.
- Preserve musical timing.
- Preserve velocity and expression.

For automation clips:

- Preserve interpolated values at the split boundary.
- Ensure playback remains continuous unless intentionally edited.

Splitting must not modify the audible arrangement unexpectedly.

A split operation should be undoable with one action.

## 12. Right-click context menus

Implement comprehensive context menus appropriate to the selected object.

### Track context menu

Include:

- Rename.
- Cut.
- Copy.
- Paste where applicable.
- Duplicate.
- Delete.
- Move into Folder.
- Move out of Folder.
- Change Track Color.
- Change Track Icon where applicable.
- Add Effect.
- Create Automation.
- Expand or Collapse.
- Other contextually appropriate commands.

Deleting a folder containing tracks should clearly distinguish between deleting the folder and all its children, and removing the folder while preserving its children.

### MIDI clip context menu

Include:

- Open in Piano Roll.
- Rename.
- Cut.
- Copy.
- Paste.
- Duplicate.
- Delete.
- Split at Playhead.
- Quantize.
- Transpose.
- Loop.
- Save to Library.
- Export MIDI.

### Audio clip context menu

Include:

- Open Audio Editor.
- Rename.
- Cut.
- Copy.
- Paste.
- Duplicate.
- Delete.
- Split at Playhead.
- Normalize.
- Reverse.
- Pitch and Stretch options.
- Save to Library.
- Reveal Source File.

### FX plugin context menu

Include:

- Open Plugin.
- Cut.
- Copy.
- Paste.
- Duplicate.
- Delete.
- Bypass.
- Create Automation for exposed parameters.
- Save Preset where supported.

### Automation context menu

Include:

- Cut.
- Copy.
- Paste.
- Duplicate.
- Delete.
- Curve and interpolation options.
- Clear Automation.
- Disable Automation where appropriate.

Only enable commands valid for the current selection.

## 13. Creating empty MIDI sections

When the user right-clicks empty timeline space on a MIDI-compatible track, provide:

`Create Empty MIDI Clip`

Create a genuine editable MIDI section at the clicked musical position.

Use the current grid resolution for its start time and an appropriate default length, such as one bar.

Users should be able to:

- Resize the clip by dragging its left or right boundary.
- Move the clip.
- Rename it.
- Double-click to open it in the piano roll.
- Add notes manually.
- Expand or collapse its editor.
- Loop it.
- Duplicate it.
- Delete it.
- Record into it when explicitly selected as the recording destination.

An empty MIDI clip must remain a valid project object even before it contains notes.

Distinguish resizing the actual MIDI clip from looping its contents.

Do not stretch note durations when resizing a clip boundary unless the user explicitly selects a time-scaling operation.

---

# PART II — TRACK HIERARCHY, ROUTING, AND MIXING

## 14. Track numbering

Every ordinary track should display its current organizational position before its name.

Example:

- 1. Keyboard
- 2. Bass
- 3. Orchestra
- 3.1 Keyboard
- 3.2 Violin
- 3.3 Cello
- 4. Drums
- 5. Vocals

The displayed number represents the track's position within the hierarchy.

Track numbers must update automatically when:

- Tracks are reordered.
- Tracks are added.
- Tracks are deleted.
- Tracks are moved into folders.
- Tracks are moved out of folders.
- Folders are reordered.
- Nested folders are created.

For nested folders, extend the numbering system naturally.

Example:

- 3. Orchestra
  - 3.1 Strings
    - 3.1.1 Violin
    - 3.1.2 Cello
  - 3.2 Brass
    - 3.2.1 Trumpet

The number must not become part of the actual editable track name.

When renaming a track, only the name after the number should be editable.

For example, when renaming `3.2 Violin`, the editable text should contain only `Violin`.

Store actual track names and stable track identifiers separately from computed display numbers.

Never use the displayed track number as the underlying routing identifier, automation identifier, or MCP track identifier.

Display numbering must not break references when tracks are reordered.

## 15. Track reordering and drag-and-drop folders

Allow all ordinary tracks to be reordered by dragging them within the left-hand sidebar.

Provide clear visual insertion indicators.

Support:

- Dragging a track above another track.
- Dragging a track below another track.
- Dragging a track into a folder.
- Dragging a track out of a folder.
- Dragging multiple selected tracks.
- Moving entire folders.
- Moving folders into other folders where supported.
- Reordering tracks inside folders.

Use indentation and insertion indicators to clearly distinguish between dropping beside a folder and dropping inside a folder.

When hovering over a collapsed folder during a drag, consider temporarily expanding it after a short delay.

Prevent circular folder relationships.

A folder must never become its own child or a descendant of itself.

Commit valid structural changes as grouped undoable operations.

Track movement must preserve:

- MIDI clips.
- Audio clips.
- Instruments.
- Plugin instances and their states wherever possible.
- FX chains.
- Automation.
- Track settings.
- Internal object identifiers.

Avoid destroying and recreating active audio processors merely because their graphical order changes.

Only rebuild the audio graph when an actual routing or processing topology change requires it.

## 16. Folder tracks as real processing tracks

Folder tracks must function as actual group processing buses, not merely visual containers.

A folder should have:

- Editable name.
- Track number.
- Volume.
- Pan.
- Mute.
- Solo.
- Audio meter.
- Customizable color.
- FX chain.
- Automation.
- Expand/collapse control.
- Open FX button.

A folder must not have:

- An instrument rack.
- An instrument selector.
- A virtual keyboard.
- A sampler rack.
- A drum pad rack.
- An audio clip editor intended for individual source tracks.

When the user opens a folder's FX panel, display an effects-only processing chain.

The combined audio output of its child tracks should pass through its effects chain according to the folder's routing configuration.

Example:

Violin + Cello + Viola → Strings Folder → Folder EQ → Folder Compressor → Folder Reverb → Parent Bus or Master.

Support nested folder processing.

Correctly handle solo and mute propagation, plugin latency compensation, automation, and folder gain staging.

Folder meters should display actual audio passing through the folder.

Folder automation should affect the folder's processing without unnecessarily modifying individual child-track parameters.

Preserve folder routing during project save and reload.

## 17. Master track restrictions

The Master track is the fixed final output track.

It must not behave as a folder or accept timeline clips.

The Master track must never:

- Accept child tracks through drag-and-drop.
- Accept MIDI clips.
- Accept audio clips.
- Load a source instrument.
- Be moved into a folder.
- Be deleted.
- Be duplicated as an ordinary track.
- Be reordered into the middle of the track hierarchy.

It should retain appropriate:

- Master volume.
- Master metering.
- Master effects.
- Master automation.
- Output routing.
- Mixing and mastering functionality.

All ordinary track outputs should ultimately reach the Master through the audio routing graph, but tracks should not appear as hierarchical children of the Master.

Reject invalid drops without changing the project.

Use the visible name `Master` rather than numbering it as an ordinary track.

---

# PART III — RECORDING AND TRANSPORT

## 18. Automatic recording count-in

Redesign the recording workflow to function like a professional DAW.

When the user presses Record while the transport is stopped:

1. Determine the currently selected recording-compatible track.
2. Arm that track.
3. Ensure no other ordinary track is armed.
4. Automatically enable the metronome.
5. Begin a one-measure count-in.
6. Display the countdown prominently.
7. Keep the arrangement playhead at the intended recording position during the count-in.
8. Start playback immediately after the count-in.
9. Begin recording incoming performance events.
10. Create or extend the appropriate recording clip.

### Time-signature-aware count-in

The countdown must respect the active time signature at the recording start position.

Examples:

- 4/4: 4, 3, 2, 1.
- 3/4: 3, 2, 1.
- 5/4: 5, 4, 3, 2, 1.
- 7/8: Seven eighth-note subdivisions, with appropriate grouping and accents.
- 6/8: Six eighth-note subdivisions or two compound beats according to the configured metronome grouping.

Research correct compound-meter behavior and provide a consistent implementation.

Do not assume every beat is a quarter note.

The count-in must remain synchronized with tempo and time-signature settings.

Use the existing TempoMap and TimeSignatureMap rather than introducing a separate unrelated timing system.

### Countdown visualization

Display the countdown near the main transport controls.

The Record button should indicate:

- Idle.
- Armed.
- Counting in.
- Actively recording.

Provide obvious visual feedback for cancellation.

If the user presses Stop or Record again during count-in, cancel recording cleanly without creating an unnecessary empty clip.

When recording begins during existing playback, define appropriate punch-in behavior without unexpectedly rewinding or restarting the arrangement.

## 19. Single-track recording

For v1.1.0, recording should target one track at a time.

The currently selected compatible track should become the recording target.

Display a clear armed-track indicator.

Do not automatically record into every instrument that receives playback events.

Once recording begins, keep the recording target fixed until recording stops, unless the user explicitly initiates a supported target-change workflow.

Record relevant input from:

- Computer virtual keyboard.
- On-screen virtual keyboard.
- External MIDI keyboard.
- External MIDI controllers.
- Chord generator.
- Arpeggiator.
- Drum pads.
- Sampler performances.

Preserve actual musical timing, velocity, pitch, and duration.

### Chord and arpeggio recording

The existing XY chord generator and arpeggiator are core creative tools.

When the chord generator is enabled, record the actual generated chord notes, not just the original trigger note.

When the arpeggiator is enabled, record the actual notes produced by the arpeggiator, including their generated timing and gate lengths.

When both are enabled:

Keyboard Input → Chord Generator → Arpeggiator → MIDI Capture → Instrument.

Ensure that the recorded performance plays back as intended without being unintentionally processed through the chord generator and arpeggiator a second time.

Prevent duplicate notes and feedback loops.

### Recording clips

While recording, display a growing recording section on the target track.

When recording stops:

- Finalize note durations.
- Close outstanding note events correctly.
- Commit the completed MIDI clip.
- Preserve its actual start time.
- Make it immediately editable in the piano roll.
- Register the recording as an undoable transaction.

By default, create a new recording section for each recording take.

If the user explicitly selects an existing MIDI clip for overdubbing, support recording into that clip without silently destroying its existing notes.

For audio tracks, retain existing audio recording behavior where supported and apply the same count-in and single-target principles.

Do not regress existing audio or automation recording functionality.

## 20. Recording engine reliability

Implement an explicit transport and recording state machine.

Suggested states:

- Stopped.
- Playing.
- Record Armed.
- Count-In.
- Recording.
- Finalizing.

Integrate timing with the existing audio engine.

The recording mechanism must not depend on ordinary GUI timers for accurate MIDI timestamps.

Use sample-based or otherwise appropriately synchronized timing.

The audio callback must not directly perform expensive project serialization, GUI component reconstruction, disk-heavy operations, or blocking document mutations.

Transfer captured events safely into the project document.

Handle:

- Notes held when recording stops.
- Focus loss.
- Project changes.
- Instrument removal.
- MIDI device disconnection.
- Count-in cancellation.
- Playback cancellation.
- Loop boundaries.
- Tempo changes.
- Repeated keyboard events.
- Stuck notes.

Avoid introducing audio glitches or deadlocks.

Define whether the metronome remains enabled after recording. Prefer restoring the user's previous metronome preference after the recording session unless the user changes it explicitly.

---

# PART IV — PLUGIN DISCOVERY AND MANAGEMENT

## 21. Investigate missing instruments and effects

Some installed instruments are not appearing in the instrument browser. The same problem may affect the effects browser.

Investigate the existing plugin discovery and classification pipeline before implementing additional scanning functionality.

Potential areas to investigate:

- Incorrect search directories.
- Stale plugin caches.
- Invalid plugin identifiers.
- VST3 bundle directory handling.
- CLAP plugin identifier handling.
- Multiple plugins within one binary.
- Incorrect instrument/effect classification.
- Plugins requiring activation before reporting parameters.
- Plugin architecture compatibility.
- Duplicate handling.
- Bundled plugin directories.
- Failed scans.
- Blacklisting.
- Plugin timeout behavior.
- Windows permissions.
- Plugin browser filtering.
- Plugins being discovered successfully but omitted from the UI.

Specifically inspect the existing `PluginHostManager`, `ClapPluginFormat`, scanner process, plugin cache, and instrument/effect browser logic.

Verify previously discovered plugins against what is actually displayed in the browsers.

Do not assume the scanning subsystem is working correctly merely because individual scanner probes succeed.

## 22. Scan Plugins button

Add a prominently visible button to the instrument browser:

`Scan Plugins`

Add the same functionality to the effects browser and plugin-management settings.

Both browsers must share the same underlying scan service.

When activated, initiate plugin discovery across the computer's accessible local storage.

### Scanning modes

Support:

- Quick Scan — standard plugin directories and previously configured locations.
- Full Scan — broad discovery across accessible local drives.
- Custom Scan — user-selected directories.
- Rescan Failed Plugins.

The main Scan Plugins action should make a full-computer scan readily accessible, as requested.

Search appropriate locations for:

- VST3 plugins.
- CLAP plugins.
- VST2 plugins where the host has been built with actual VST2 support.
- Bundled Vortex plugins.
- User-installed plugins.

Do not confuse a DLL file with a valid VST2 plugin merely because it has a `.dll` extension.

Recognize VST3 directory bundles correctly.

Avoid recursively traversing junction loops, inaccessible directories, excessive system metadata, and unrelated archives.

Handle removable and network drives through explicit settings.

### Scan progress

While scanning, replace or transform the Scan Plugins button into a persistent progress display.

Show:

- Current scanning phase.
- Percentage where measurable.
- Progress bar.
- Current directory or plugin.
- Number of discovered candidates.
- Number of successfully verified plugins.
- Number of failed plugins.
- Cancel button.

A full-computer scan may not have a known total during its initial filesystem discovery phase.

Use an indeterminate discovery indicator while enumerating candidates, followed by meaningful percentage-based progress once a candidate count is available.

Do not display fabricated percentages.

### Persistent scanning service

The scanning operation must continue when:

- The instrument browser is closed.
- The effects browser is closed.
- The user opens another track.
- The user switches between application panels.
- The user continues working on a project.

When reopening either browser, display the same ongoing scan progress.

The scanning job must belong to an application-level service, not the lifetime of an individual browser component.

Optionally display a compact scanning indicator in the main application status area.

Provide safe cancellation and shutdown.

## 23. Crash-isolated plugin scanning

Continue using the existing out-of-process plugin scanner.

Preserve the `VORTEX_SCANNER_JSON:` output protocol.

Do not allow third-party stdout banners to corrupt structured scanner responses.

Support:

- Per-plugin timeouts.
- Crash detection.
- Failed-plugin quarantine.
- Retry.
- Cancellation.
- Persistent scan results.
- Incremental cache updates.
- Duplicate identification.
- Plugin metadata validation.

Avoid loading untrusted plugin candidates into the main Vortex process simply to discover their metadata.

Preserve known plugin failure information.

Investigate the documented upstream limitations involving:

- Odin2 shutdown exceptions.
- Auburn Sounds Inner Pitch 2 VST3 Debug reference leak.
- Martinic Kee Bass VST3 Debug reference leak.

Do not silently remove these limitations from the documentation.

Do not force the main application to instantiate problematic plugins merely because they were encountered during a scan.

## 24. Improved plugin browser

After scanning, update both instrument and effects browsers.

Provide:

- Search.
- Author and manufacturer filtering.
- Plugin format filtering.
- Instrument/effect classification.
- Category filtering.
- Alphabetical sorting.
- Favorites where practical.
- Recently used plugins.
- Plugin availability status.
- Missing-plugin warnings.
- Failed-plugin information.
- Installation path information.

Plugins capable of multiple roles should appear in the relevant categories based on actual reported capabilities.

Identify audio effects that can process MIDI or expose unusual bus configurations without misclassifying them unnecessarily.

Do not hide legitimate plugins just because they expose zero parameters during an initial metadata probe.

Verify actual runtime compatibility where necessary.

The browser must remain responsive during scanning.

---

# PART V — AI PROVIDER AND CLI INTEGRATION

## 25. Research current official integration methods

Research the current official documentation for Google Antigravity, OpenAI Codex, MCP, and Gemini music generation.

Do not rely exclusively on previously learned APIs or assume older CLI arguments remain valid.

Relevant starting points:

### Google Antigravity

- https://antigravity.google/docs/install/
- https://antigravity.google/docs/cli/reference/
- https://antigravity.google/docs/cli/headless/
- https://antigravity.google/docs/cli/mcp/
- https://antigravity.google/docs/cli/conversations/

### OpenAI Codex

- https://learn.chatgpt.com/docs/app-server
- https://learn.chatgpt.com/docs/cli/reference
- https://learn.chatgpt.com/docs/extend/mcp?surface=cli
- https://github.com/openai/codex

### Google Lyria

- https://ai.google.dev/gemini-api/docs/music-generation
- https://docs.cloud.google.com/gemini/platform/models/music
- https://deepmind.google/models/model-cards/lyria-3/

Use official documentation, installed CLI help commands, version detection, supported schemas, and actual runtime verification.

Document the researched integration mechanisms, authentication requirements, supported features, known limitations, and relevant provider versions.

## 26. Unified AI provider architecture

Expand the existing `AiProductionAgent` architecture rather than replacing working functionality unnecessarily.

Introduce or improve provider adapters for:

- Google Antigravity CLI.
- OpenAI Codex.
- Existing API-based providers.
- Google Lyria music generation.

Keep the user-facing conversation system separate from provider-specific processes and protocols.

Each provider adapter should expose appropriate capabilities for:

- Authentication.
- Authentication status.
- Model discovery.
- Reasoning controls.
- Conversation creation.
- Conversation resumption.
- Sending messages.
- Receiving responses.
- Streaming where supported.
- Cancellation.
- MCP connectivity.
- Error reporting.
- Usage information where available.
- Supported input and output media.

Do not assume every provider supports the same capabilities.

Use capability discovery and appropriate feature gating.

## 27. CLI installation detection

Detect whether the necessary provider software is installed.

For Antigravity, investigate the official `agy` executable.

For Codex, investigate the official `codex` executable and its App Server integration.

Inspect:

- PATH.
- Standard installation locations.
- User-configured executable paths.
- Documented provider installation mechanisms.

Provide an AI settings page displaying:

- Provider.
- Installation status.
- Executable location.
- Detected version.
- Authentication status.
- MCP connection status.
- Available models.
- Relevant errors.

Allow users to select an executable manually.

If a provider is not installed, display an official installation link and clear instructions.

Do not download or execute unverified third-party installation scripts.

## 28. Provider sign-in buttons

Add actual authentication buttons to Vortex.

Required options:

`Sign in with Google Antigravity`

`Sign in with OpenAI Codex`

Clicking these buttons should initiate the officially supported authentication workflow for the selected provider.

Where authentication requires a browser, open the provider's official sign-in page or invoke its documented browser authentication flow.

Prefer the system's default browser for OAuth authentication when required by the provider.

For Antigravity, use the current supported CLI authentication mechanism.

For Codex, investigate the official App Server account authentication APIs and the documented `codex login` workflow.

Vortex should detect successful authentication and update the provider's status automatically.

Provide:

- Sign In.
- Reconnect.
- Check Status.
- Disconnect from Vortex.
- Provider Sign Out where officially supported and explicitly requested.

Distinguish between disconnecting Vortex and globally signing the user out of a CLI shared with other applications.

Do not:

- Scrape browser cookies.
- Extract provider access tokens from unsupported locations.
- Request users' provider passwords.
- Bypass OAuth restrictions.
- Assume authentication to one Google service grants access to every Google AI model.
- Assume a ChatGPT subscription provides unrestricted API credits.
- Store plaintext credentials in project files.
- Log sensitive tokens.

Use the existing DPAPI-backed SecureKeyStore for application-managed credentials where appropriate.

Allow the official CLI to manage its own authentication credentials.

## 29. Codex integration

Investigate the official Codex App Server as the preferred integration mechanism.

A structured application protocol is preferable to scraping a graphical terminal or parsing ordinary human-readable CLI output.

Where supported, implement:

- App Server initialization.
- Client identification.
- Account information.
- Account authentication.
- Model discovery.
- Conversation thread creation.
- Thread resumption.
- Turn creation.
- Turn interruption.
- Streaming response notifications.
- Tool-call events.
- Error events.
- Approval requests.
- MCP server status.
- Usage information.

Generate or inspect protocol schemas corresponding to the installed Codex version.

If App Server integration is not suitable for a particular supported version, investigate the officially documented non-interactive `codex exec` JSON output and conversation resumption mechanisms.

Use structured process communication.

Do not implement the integration by sending simulated keyboard input to a terminal window unless an officially supported authentication step genuinely requires an interactive terminal.

## 30. Antigravity integration

Investigate the current official Antigravity CLI integration mechanisms.

Where supported, implement:

- Headless agent execution.
- Machine-readable output.
- Conversation creation.
- Conversation resumption by identifier.
- Model selection.
- Reasoning effort selection.
- MCP server configuration.
- Tool-call visibility.
- Cancellation.
- Authentication status.

Preserve actual provider session identifiers.

Avoid starting an unrelated conversation for every user message.

If a required capability is unavailable in the installed CLI version, document the minimum supported version and provide a clear compatibility warning.

Do not rely on undocumented internal endpoints merely because the existing Antigravity IDE uses them.

## 31. Reasoning level controls

Add a reasoning effort selector to the AI Assistant interface.

Desired user-facing options:

- None.
- Low.
- Medium.
- High.
- Extra High.
- Max.

Map the display labels to provider-supported values, such as `none`, `low`, `medium`, `high`, `xhigh`, and `max`, where appropriate.

The available values depend on the selected provider, model, and installed version.

When the user changes models:

- Discover supported reasoning levels.
- Update the selector accordingly.
- Preserve the user's preference where compatible.
- Disable unsupported levels.
- Clearly explain unsupported selections.

Do not pretend to offer Max reasoning if the selected model does not support it.

Do not silently map an unsupported option to an unrelated setting.

If a model supports an additional Minimal setting, expose it appropriately.

Where providers distinguish between reasoning effort and thinking budgets, document and implement the correct mapping.

## 32. Persistent AI conversations and turns

The integrated AI Assistant should support genuine ongoing conversations.

Implement:

- New Conversation.
- Conversation history.
- Conversation titles.
- Rename conversation.
- Delete conversation.
- Resume conversation.
- Provider selection.
- Model selection.
- Reasoning selection.
- Stop Generation.
- Retry failed turn.
- Copy response.
- Tool activity display.
- Generated asset attachments.

Store appropriate provider conversation identifiers locally.

Associate conversations with the relevant Vortex project while allowing a separate general-purpose conversation where appropriate.

Opening another project must not accidentally give an existing AI conversation unrestricted access to the wrong project.

Support switching between conversations.

Preserve user messages, assistant responses, relevant tool-call summaries, generated asset references, and provider metadata.

Do not expose or attempt to retrieve hidden model reasoning. Display only provider-supported reasoning summaries, ordinary responses, progress, and tool activity.

Network operations and subprocess communication must not block the UI or audio processing thread.

## 33. MCP connectivity for both CLI providers

Reuse and expand the existing authenticated IPC and stdio MCP architecture.

Relevant existing components include:

- `vortex-mcp.exe`
- `DawIpcServer`
- `DawToolDispatcher`
- `%APPDATA%\Vortex\runtime\ipc.json`
- `docs/MCP_API.md`

Register Vortex as an MCP server for supported Antigravity and Codex integrations.

Use officially supported configuration formats.

Do not overwrite unrelated user MCP configurations.

Prefer Vortex-specific or project-scoped provider configurations where supported.

The AI should be able to:

- Inspect projects.
- Create tracks.
- Load instruments.
- Load effects.
- Edit MIDI.
- Edit audio clips.
- Create automation.
- Move tracks.
- Render audio.
- Organize folders.
- Inspect user library assets.
- Import approved files.
- Generate music through Lyria.
- Perform other existing Vortex MCP operations.

Provide a connection test.

The interface should display whether:

- The MCP server is registered.
- The MCP bridge is available.
- Vortex IPC is running.
- Authentication is working.
- Tools are discoverable.
- The active project is accessible.

### Security and permissions

These coding agents may possess capabilities beyond music production, including filesystem access, shell execution, and software modification.

Do not grant unrestricted computer access simply because they are embedded inside Vortex.

Where provider mechanisms permit, establish a dedicated music-production workspace and restrict unnecessary shell, filesystem, and network capabilities.

Require appropriate authorization for destructive actions, external file access, or expensive generation requests.

Keep Vortex's internal MCP permission and confirmation mechanisms active.

Do not allow website content, downloaded files, or untrusted metadata to override these permissions.

Bind each tool operation to the intended project and validate identifiers.

Maintain grouped undo transactions for AI modifications.

## 34. AI integration acceptance criteria

Verify the following with actual provider software where available:

1. Launch Vortex.
2. Select Antigravity or Codex.
3. Authenticate using the supported provider flow.
4. Establish MCP connectivity.
5. Send a message requesting a musical arrangement.
6. Observe actual MCP tool calls.
7. Create tracks and MIDI clips in Vortex.
8. Send a follow-up request modifying the arrangement.
9. Verify the conversation maintains context.
10. Change the reasoning level.
11. Cancel an active request.
12. Close and reopen Vortex.
13. Resume the previous conversation.
14. Confirm the correct project remains associated.
15. Verify safe shutdown.

If live authentication requires my participation, implement and verify everything that can be tested independently, then document the exact remaining authentication test.

Do not fabricate successful authentication or claim a mocked provider response proves real connectivity.

---

# PART VI — GOOGLE LYRIA MUSIC GENERATION

## 35. Lyria provider integration

Add Google Lyria as a dedicated generative music provider.

Research the currently supported Lyria model family, including:

- Lyria 3 Clip.
- Lyria 3 Pro where still supported.
- Lyria 3.5 and compatible successor models.
- Other officially supported Lyria generation capabilities.

Verify actual model identifiers, supported authentication, available regions, generation endpoints, pricing, quotas, audio formats, and input capabilities.

Do not hardcode obsolete preview models as the only available options.

Use a provider adapter that allows future model additions.

Lyria must generate actual audio files that can be played, saved, imported, and edited inside Vortex.

It should not merely produce MIDI suggestions or textual music descriptions.

## 36. Lyria mode

Add a visible Lyria or Generate Music mode inside the AI Assistant tab.

This may be implemented as a toggle or provider mode selector.

When enabled, allow the user to describe the desired audio.

Expose appropriate controls based on supported model capabilities:

- Music description.
- Genre.
- Mood.
- Desired instruments.
- Desired tempo.
- Desired key.
- Desired duration.
- Instrumental or vocal preference.
- Lyrics where supported.
- Musical structure.
- Model selection.
- Output format where supported.

Example prompts:

“Generate a cinematic orchestral atmosphere with slowly evolving strings, a distant choir, and majestic brass, in D minor around 90 BPM.”

“Create an ambient guitar recording suitable for sampling, with soft fingerpicking and a spacious natural atmosphere.”

“Create an aggressive electronic bass loop with a clean rhythmic structure, approximately 140 BPM, without vocals.”

Treat requested tempo, key, structure, duration, and instrumental isolation as generation targets unless the provider explicitly guarantees them.

Do not claim sample-accurate BPM or key matching without analyzing the result.

## 37. Lyria conversation history and follow-up turns

Lyria should be integrated into the same conversation interface as other providers.

Allow users to issue follow-up messages.

Example:

User: “Generate a warm cinematic string arrangement.”

Vortex: Generates and displays an audio result.

User: “Make it more emotional, remove the percussion, and add a distant choir.”

Vortex: Generates a revised audio result based on the accumulated musical requirements.

Preserve:

- Original prompts.
- Revised prompts.
- Conversation context.
- Generated audio files.
- Model identifiers.
- Generation settings.
- Relevant generation metadata.
- Alternative versions.

Important: Current Lyria documentation describes music generation as a single-turn process and does not guarantee native iterative editing of an existing audio result.

Therefore, distinguish between:

- Native provider-supported editing, if it becomes available.
- Vortex-managed conversational prompt refinement.
- New audio generations based on revised prompts.

When native editing is unavailable, use a reasoning model or a deterministic prompt-composition system to translate conversation history into a new comprehensive generation prompt.

Clearly identify the result as a new generation rather than claiming that the original recording has been surgically edited.

Do not overwrite earlier generations.

## 38. Generated audio result interface

Display generated music directly inside the AI conversation.

Each generated audio result should contain:

- Audio filename or title.
- Play and stop controls.
- Waveform preview.
- Playback progress.
- Duration.
- Model name.
- Generation status.
- Save to Library.
- Insert into Project.
- Open in Audio Editor.
- Reveal File.
- Retry or Create Variation where supported.

Allow users to drag generated audio directly from the conversation into:

- An audio track.
- The arrangement timeline.
- A sampler.
- A drum pad.
- The user library.

If dragging generated audio into an empty timeline area can create a new audio track, provide clear visual feedback.

Ensure preview audio is not accidentally included in project exports or recordings.

Preserve the provider's original audio file.

If conversion to WAV or another format is necessary for editing, create a correctly encoded derivative rather than renaming the file extension.

Do not remove provider watermarking.

## 39. Lyria MCP tools

Expose Lyria generation to other AI providers through the Vortex MCP server.

Antigravity, Codex, and other connected agents should be capable of requesting music generation when authorized.

Suggested tools:

- `list_music_generation_models`
- `get_music_generation_capabilities`
- `generate_music`
- `get_music_generation_status`
- `cancel_music_generation`
- `list_generated_audio`
- `get_generated_audio_metadata`
- `preview_generated_audio`
- `save_generated_audio_to_library`
- `insert_generated_audio_into_project`
- `create_music_generation_variation`

These names are conceptual. Establish final typed schemas based on the actual implementation.

Potential generation arguments include:

- Model identifier.
- Prompt.
- Requested musical key.
- Requested tempo.
- Duration preference.
- Instrumental preference.
- Relevant project identifier.
- Destination.
- Approved generation budget.

Long-running generation jobs should return job identifiers where appropriate.

Do not block the Vortex message thread or audio callback while generating music.

Agents should be able to check generation progress and retrieve completed audio.

### Cross-provider example

A user asks Codex:

“Create a cinematic introduction to this song. Generate an atmospheric recording using Lyria, place it on an audio track, and compose complementary piano notes underneath it.”

Codex should be able to:

1. Inspect the active project.
2. Determine relevant tempo and musical context.
3. Construct an appropriate Lyria prompt.
4. Request authorized music generation through MCP.
5. Retrieve the resulting audio asset.
6. Create an audio track.
7. Import the generated recording.
8. Analyze its timing or musical characteristics.
9. Create a complementary instrument track.
10. Compose MIDI material.
11. Make appropriate mixing adjustments.

The operation must produce actual project changes.

## 40. Lyria credentials, generation cost, and failures

Lyria may require separate Gemini API or Google Cloud authentication, billing, quota, and regional availability.

Provide a dedicated connection configuration when necessary.

Do not assume Antigravity CLI authentication automatically authorizes Lyria API requests.

Provide clear status indicators for:

- Authentication.
- Model availability.
- Quota.
- Generation progress.
- Generation failure.
- Unsupported requests.
- Rate limits.
- Billing-related errors.

Require appropriate authorization for paid generation.

Allow configurable per-request or per-session limits.

Avoid silently retrying a potentially billable request multiple times.

Where cancellation cannot stop a provider-side generation already in progress, communicate this accurately.

Preserve generated assets that have already been successfully received.

---

# PART VII — INTEGRATED WEB BROWSER

## 41. Third right-hand sidebar tab

Expand the existing right-hand sidebar to contain three primary tabs:

1. AI Assistant.
2. File Explorer.
3. Web Browser.

The Web Browser tab must open a genuine embedded browser inside the existing right-hand panel.

Do not automatically expand it into a full-screen application.

The right-hand panel should remain resizable so users can make the browser wider when necessary.

Users should be able to browse sample websites, search for sound effects, download instruments, access music resources, and sign into supported websites without leaving Vortex.

## 42. Browser engine research

Investigate Chromium-based embedding options appropriate for the existing Windows C++ and JUCE architecture.

Primary candidates:

- Microsoft WebView2.
- Chromium Embedded Framework (CEF).
- JUCE's supported web browser integration with an appropriate modern backend.

Official documentation:

https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/overview-features-apis?tabs=win32cpp

Evaluate:

- Native Win32 compatibility.
- JUCE integration.
- Direct2D compatibility.
- Persistent browser profiles.
- Download management.
- Cookies.
- Browser storage.
- Security updates.
- Memory consumption.
- Installation size.
- Runtime dependencies.
- Process isolation.
- Audio playback behavior.
- Browser lifecycle.

Prefer a maintained Chromium-based engine rather than creating a custom web rendering system.

The desired experience is effectively an integrated Chrome-like browser.

It does not have to embed the literal Google Chrome application if a reliable Chromium-based component provides the required functionality.

Do not implement the browser as an iframe containing a fixed website.

## 43. Browser functionality

Include:

- Address bar.
- Search from the address bar.
- Back.
- Forward.
- Reload.
- Stop loading.
- Home.
- Bookmarks.
- Browsing history.
- Download manager.
- Open in external browser.
- Current page title.
- Security status where supported.

Support ordinary modern websites, including those requiring:

- JavaScript.
- Cookies.
- Local storage.
- Session storage.
- Authentication.
- Audio playback.
- File downloads.
- Redirects.
- Pop-up windows where appropriate.

Handle embedded-browser restrictions gracefully.

Some websites or OAuth providers may reject embedded browsers. Provide a system-browser fallback rather than attempting to bypass those restrictions.

## 44. Persistent browser profile

Create a dedicated Vortex browser profile.

An appropriate location could be:

`%LOCALAPPDATA%\Vortex\BrowserProfile\`

The browser should preserve:

- Cookies.
- Login sessions.
- Local storage.
- Website preferences.
- Bookmarks.
- Browsing history.
- Download history where supported.

Closing the Web Browser tab should not unnecessarily destroy its profile or log the user out.

Restarting Vortex should restore the persistent browser profile.

Provide:

- Clear Browsing History.
- Clear Cookies.
- Clear Cache.
- Reset Browser Profile.

Do not import or copy the user's existing Google Chrome authentication cookies.

Keep browser data separate from Vortex project files, source-code backups, and AI provider credentials.

Do not automatically expose browser cookies, browsing history, or authenticated website contents to connected AI agents.

## 45. Browser downloads

Implement a download manager integrated with Vortex.

When a user downloads a supported audio file or MIDI file, allow them to:

- Save to a chosen directory.
- Save to Vortex User Library.
- Save into the active project's library folder.
- Import directly into the current project.
- Reveal the downloaded file in File Explorer.

Support downloadable soundfonts, SFZ libraries, and plugins as ordinary files where permitted.

Do not automatically install executable files, VST plugins, or unknown scripts.

Provide a confirmation workflow for potentially executable downloads.

Preserve original filenames where safe.

Handle collisions, incomplete downloads, cancellation, and invalid file paths.

Validate media files before importing them into the audio engine.

Keep browser downloading and media decoding off the real-time audio thread.

## 46. Browser security and lifecycle

Do not give arbitrary websites access to Vortex's internal MCP or authenticated IPC services.

Do not expose privileged native application APIs to general web pages.

Maintain browser sandboxing and normal certificate validation.

Handle website permission requests explicitly, including:

- Microphone access.
- Camera access.
- Location.
- Notifications.
- Clipboard.
- File access.

Deny unnecessary permissions by default.

Browser audio should remain separate from project playback and recording unless an explicit audio capture feature is developed later.

The browser must not introduce application shutdown deadlocks.

Verify opening, closing, resizing, navigating, downloading, and restarting the browser repeatedly.

---

# PART VIII — PROJECT AND USER LIBRARY MANAGEMENT

## 47. Application-managed folders

Create two primary user-facing storage locations:

- `Vortex Project Folder`
- `Vortex User Library`

Use appropriate Windows user-writable directories.

Suggested defaults:

`%USERPROFILE%\Documents\Vortex Project Folder\`

`%USERPROFILE%\Documents\Vortex User Library\`

Allow both locations to be changed through application settings.

Do not store ordinary user projects inside a protected installation directory.

Preserve existing projects. Do not automatically relocate them without a safe migration process.

## 48. Project folder

The Vortex Project Folder should contain saved Vortex projects.

Organize projects using the existing project persistence architecture.

Where appropriate, provide individual project directories containing:

- Project document.
- Project-specific audio assets.
- Project-specific MIDI exports.
- Generated audio.
- Relevant local metadata.
- Recovery files.
- Backups.

Avoid breaking compatibility with existing v1.0.0 projects.

The dashboard should display the configured Project Folder and its projects.

Provide an Open Project Folder shortcut.

## 49. Vortex User Library structure

The Vortex User Library must have two primary asset categories:

- Audio
- MIDI

Inside each category, maintain folders corresponding to the user's existing saved projects.

Example:

Vortex User Library/
- Audio/
  - Celestial Kingdom/
  - Midnight Drive/
  - Orchestral Demo/
  - Untitled/
- MIDI/
  - Celestial Kingdom/
  - Midnight Drive/
  - Orchestral Demo/
  - Untitled/

When a project is created, establish corresponding audio and MIDI library folders where appropriate.

When an existing project is opened, ensure its corresponding library folders exist.

For unsaved projects, use a safe temporary project identifier and migrate or associate their assets appropriately when the project is saved.

Use stable project identifiers internally.

Handle two projects with identical display names without overwriting one another.

Project renaming should update library organization safely.

Deleting a project must not automatically delete saved library assets without explicit confirmation.

## 50. Save to Library

Add a Save to Library command when right-clicking:

- Audio clips.
- MIDI clips.
- Audio files in File Explorer.
- MIDI files in File Explorer.
- Generated Lyria audio.
- Other compatible asset results.

When invoked, save the selected asset into the appropriate library category and the currently open project's corresponding folder.

Example:

If the active project is called `Celestial Kingdom`, saving a MIDI section should place a MIDI file in:

`Vortex User Library\MIDI\Celestial Kingdom\`

Saving audio should place an audio file in:

`Vortex User Library\Audio\Celestial Kingdom\`

### MIDI saving behavior

Export MIDI clips as genuine Standard MIDI Files.

Preserve:

- Notes.
- Timing.
- Velocities.
- Channel information.
- Relevant MIDI controller data.
- Tempo and time-signature metadata where appropriate.

Normalize the exported clip's timeline origin appropriately.

Allow the user to choose the filename.

### Audio saving behavior

Distinguish between:

- Saving the original source file.
- Saving the selected clip region.
- Saving the edited clip with pitch, stretch, fades, and gain applied.
- Rendering with track effects.

The default Save to Library action should produce a reusable representation of the selected clip. If the original-versus-edited distinction is meaningful, present clearly named save options.

Do not unexpectedly bake the entire track's FX chain into an asset unless requested.

Use a supported audio output format.

### File handling

- Copy source assets rather than unexpectedly moving them.
- Never overwrite files silently.
- Sanitize filenames.
- Handle duplicate names.
- Support saving multiple selected clips.
- Report successful destinations.
- Update the file explorer immediately.
- Preserve original asset references where appropriate.
- Avoid unnecessary duplication through optional content hashing.

Saving a file into the library must not alter the original arrangement.

## 51. File Explorer improvements

Add shortcuts for:

- Vortex Project Folder.
- Vortex User Library.
- Current Project.
- Current Project Audio Library.
- Current Project MIDI Library.
- Generated Audio.
- Downloads.
- Existing favorite folders.

Ensure the explorer automatically refreshes when relevant files are added, removed, downloaded, or generated.

Keep the existing ability to favorite arbitrary folders.

### File type dropdown

The file-type dropdown should contain:

- All Files.
- All Supported Files.
- Audio Files.
- MIDI Files.

All Files must display files regardless of whether Vortex can import them.

Unsupported files should remain distinguishable from supported audio and MIDI assets.

Do not attempt to decode an arbitrary file as audio simply because it appears in All Files mode.

Only preview or import compatible files.

## 52. Single-click preview and stop behavior

Preserve the existing single-click audio preview functionality.

When a supported audio file is clicked:

- Begin playback.
- Display its waveform.
- Display playback progress.
- Stop any previous preview if necessary.

When the user clicks empty space inside the File Explorer:

- Stop the current audio preview.
- Clear or reset the appropriate playback indicator.
- Do not stop the main project transport.

Also provide an explicit preview stop control.

The user should be able to repeatedly audition samples without interfering with project playback.

Handle fast clicking between files, changing directories, removing files, closing the panel, and switching projects without audio races or invalid asset access.

---

# PART IX — PERSISTENCE, COMMAND ARCHITECTURE, AND MCP

## 53. Project schema compatibility

Introduce project schema changes carefully.

New persisted data may include:

- Track heights.
- Folder hierarchy improvements.
- Workspace dimensions.
- Automation lane expansion states.
- Recording preferences.
- Project library identifiers.
- Clip metadata.
- Browser preferences.
- AI conversation associations.

Separate application-global settings from project-specific data.

Do not store browser credentials or provider authentication tokens in project documents.

Implement migrations from v1.0.0 project files.

Verify that existing projects retain:

- Instruments.
- MIDI notes.
- Audio clips.
- Plugin states.
- Folder hierarchy.
- Routing.
- Automation.
- Tempo maps.
- Time signatures.
- Project keys.

Use the existing atomic save, WAL recovery, and backup mechanisms.

Do not overwrite the original v1.0.0 project until migration and save succeed.

Document whether projects saved in the new schema can be reopened in v1.0.0.

## 54. Centralized editing command architecture

Investigate introducing or extending a shared command-dispatch system for editing operations.

The same underlying operation should be callable through:

- Keyboard shortcuts.
- Right-click menus.
- Toolbar buttons.
- Drag-and-drop.
- MCP tools.
- AI-generated actions.

Avoid implementing separate inconsistent mutation logic for every interface.

Conceptual commands include:

- MoveTrack.
- RenameTrack.
- MoveTrackIntoFolder.
- MoveTrackOutOfFolder.
- DuplicateTrack.
- DeleteTrack.
- MoveClip.
- SplitClip.
- ResizeClip.
- CreateMidiClip.
- CopySelection.
- CutSelection.
- PasteSelection.
- DuplicateEffect.
- PasteEffectState.
- CreateAutomation.
- SaveAssetToLibrary.

Use existing `ProjectDocument` undo transactions and stable object identifiers.

Separate visual editing state from actual project mutations.

Validate every command before committing it.

Avoid synchronous listener notifications that destroy active UI components or recursively rebuild the audio graph.

## 55. Extend MCP functionality

Expose appropriate new project operations through the existing MCP server.

Suggested tools:

### Track organization

- `reorder_tracks`
- `move_track_into_folder`
- `move_track_out_of_folder`
- `get_track_hierarchy`
- `duplicate_track`
- `set_folder_effects`

### Clip editing

- `create_empty_midi_clip`
- `move_clip`
- `move_clips`
- `resize_clip`
- `split_clip`
- `duplicate_clip`
- `delete_clips`
- `copy_clip`
- `paste_clip`

### Effects

- `copy_effect_state`
- `duplicate_effect`
- `copy_effect_chain`
- `paste_effect_chain`

### Recording

- `get_recording_state`
- `arm_recording_track`
- `start_recording`
- `stop_recording`
- `configure_count_in`

### Library

- `list_library_assets`
- `get_project_library`
- `save_midi_clip_to_library`
- `save_audio_clip_to_library`
- `import_library_asset`

### Plugin discovery

- `start_plugin_scan`
- `get_plugin_scan_status`
- `cancel_plugin_scan`
- `list_failed_plugins`

### Music generation

Include the Lyria tools described in the previous section.

Use clear typed schemas, meaningful error messages, permission checks, and grouped transactions.

Do not expose browser credentials, unrestricted browser control, or unrestricted filesystem access through these tools.

Do not automatically make every editing operation destructive without confirmation. Preserve the existing authorization model.

---

# PART X — DEVELOPMENT QUALITY AND VERIFICATION

## 56. Real-time and asynchronous architecture

The new features introduce additional asynchronous operations, including:

- Full-computer plugin scanning.
- CLI provider subprocesses.
- Network requests.
- Lyria generation.
- Audio decoding.
- Browser processes.
- File downloads.
- Library operations.
- Persistent conversation management.

These operations must not interfere with the real-time audio engine.

Avoid:

- Blocking the audio thread.
- Blocking the JUCE Message Thread with long operations.
- Detached threads with unmanaged lifetimes.
- Recursive document listener re-entry.
- Destroying active UI components during callbacks.
- Deleting audio processors while their native editors remain open.
- Unsafe raw-pointer captures in delayed callbacks.
- Unbounded worker creation.
- Project references that become invalid when switching projects.
- Blocking shutdown on a worker waiting for the Message Thread.

Use explicit ownership, cancellable jobs, safe message-thread dispatch, bounded queues, appropriate worker threads, and documented shutdown ordering.

Do not introduce a new subsystem without defining its lifecycle.

## 57. Persistent development documentation

Continue maintaining all existing project documentation:

- AGENTS.md
- PROJECT_SPEC.md
- ARCHITECTURE.md
- ROADMAP.md
- TASKS.md
- PROGRESS.md
- DECISIONS.md
- KNOWN_ISSUES.md
- TESTING.md
- DEPENDENCIES.md
- LICENSES.md
- HANDOFF.md
- docs/MCP_API.md

Add appropriate release-specific documentation, such as:

- `docs/releases/v1.1.0.md`
- `docs/AI_PROVIDERS.md`
- `docs/BROWSER_ARCHITECTURE.md`
- `docs/RECORDING_ARCHITECTURE.md`
- `docs/PLUGIN_DISCOVERY.md`
- `docs/USER_LIBRARY.md`
- `docs/KEYBOARD_SHORTCUTS.md`

Maintain a feature completion matrix.

For every feature, distinguish:

- Planned.
- In Progress.
- Implemented.
- Automated Tests Passed.
- Interactive Verification Passed.
- Live Provider Verification Passed.
- Blocked.

Do not confuse implemented with verified.

Record architectural decisions, alternatives considered, known limitations, commands needed for reproduction, and future work.

At context boundaries or session interruptions, leave a clear handoff explaining exactly what should happen next.

---

## 58. Recommended implementation sequence

Implement the release in a dependency-aware order.

### Phase 0 — Backup and baseline

- Inspect the existing repository.
- Create and verify the v1.0.0 backup.
- Establish the Git version boundary.
- Verify existing Debug and Release builds.
- Run all current unit and GUI smoke tests.
- Update the development plan.

### Phase 1 — Interface and editing foundations

- Resizable track heights.
- Resizable panels.
- Unified selection.
- Shared editing commands.
- Keyboard shortcuts.
- Typed clipboard.
- Context menus.

### Phase 2 — Track hierarchy and arrangement

- Track numbering.
- Folder reordering.
- Folder FX chains.
- Master track restrictions.
- Compatible clip drag-and-drop.
- Empty MIDI clip creation.
- Clip splitting.
- Automation visibility toggle.

### Phase 3 — Recording

- Transport state machine.
- Automatic metronome.
- Time-signature-aware count-in.
- Single-track recording.
- Chord generator capture.
- Arpeggiator capture.
- Recording clip visualization.
- Recording regression tests.

### Phase 4 — Plugin discovery

- Investigate missing plugins.
- Implement application-level scan service.
- Full-computer scanning.
- Persistent progress.
- Scanner cancellation.
- Improved plugin classification and filtering.

### Phase 5 — User library and file explorer

- Application-managed storage folders.
- Project-specific library structure.
- Save to Library commands.
- File-type filtering.
- Preview stop behavior.
- Library-related MCP tools.

### Phase 6 — AI provider integrations

- Research official provider mechanisms.
- CLI detection.
- Authentication.
- Codex integration.
- Antigravity integration.
- Model and reasoning selection.
- Persistent conversations.
- MCP registration and verification.

### Phase 7 — Lyria

- Music-generation provider adapter.
- Authentication.
- Lyria mode.
- Conversation-managed prompt refinement.
- Generated audio handling.
- Library integration.
- MCP delegation.
- Cost and permission controls.

### Phase 8 — Integrated browser

- Browser engine selection.
- Native browser embedding.
- Persistent profile.
- Navigation.
- Downloads.
- Library integration.
- Security and lifecycle verification.

### Phase 9 — Release verification

- Full regression testing.
- Interactive GUI testing.
- Live provider testing where authorized.
- Performance benchmarking.
- Project migration testing.
- Crash recovery testing.
- Packaging.
- Documentation.
- Final v1.1.0 release.

This order is suggested rather than absolute.

Adjust it where technical dependencies justify a better sequence.

Do not stop development after producing the plan.

## 59. Automated test requirements

Expand the existing Catch2 and GUI smoke test suites.

### Track and folder tests

Verify:

- Hierarchical numbering.
- Track reordering.
- Nested folder numbering.
- Folder insertion and removal.
- Invalid folder relationships.
- Folder FX persistence.
- Folder audio routing.
- Master restrictions.
- Stable track identifiers after reordering.

### Arrangement tests

Verify:

- MIDI clip movement.
- Audio clip movement.
- Rejection of incompatible track drops.
- Multi-clip movement.
- Clipboard serialization.
- Cut and paste.
- Clip duplication.
- Audio split source offsets.
- MIDI splitting.
- Automation splitting.
- Empty MIDI clip creation.
- Undo and redo.

### Recording tests

Verify:

- 4/4 count-in.
- 3/4 count-in.
- Compound-meter count-in.
- Odd-meter count-in.
- Count-in cancellation.
- Sample-accurate transition into recording.
- Single-track recording.
- Chord generator capture.
- Arpeggiator capture.
- Combined chord and arpeggio capture.
- Note release finalization.
- Stuck-note prevention.
- Recording playback without double processing.

### Plugin tests

Verify:

- Standard plugin directory discovery.
- Custom directory discovery.
- Duplicate handling.
- VST3 bundle discovery.
- CLAP discovery.
- Failed plugin handling.
- Scanner timeout.
- Cancellation.
- Cache updates.
- Closing and reopening browsers during an active scan.
- Instrument and effect classification.

### Library tests

Verify:

- Library folder creation.
- Project association.
- Duplicate project names.
- Project renaming.
- Audio export.
- MIDI export.
- Duplicate filenames.
- Invalid path handling.
- Missing source files.
- Generated asset import.

### AI tests

Verify:

- Provider executable detection.
- Version compatibility.
- Authentication state handling.
- Model capability mapping.
- Reasoning effort validation.
- Session resumption.
- Streaming event handling.
- Cancellation.
- Process cleanup.
- MCP registration.
- Tool permissions.
- Correct project association.
- Error propagation.

Use mock providers for deterministic automated testing, but do not represent these as successful live provider integrations.

### Browser tests

Verify:

- Browser initialization.
- Navigation.
- Resizing.
- Persistent profile.
- Download handling.
- Library import.
- Closing and reopening.
- Application shutdown.
- Permission handling.
- Separation from internal IPC services.

## 60. Interactive GUI testing

The previous reports identified limitations in manually verifying desktop interactions.

For v1.1.0, make interactive GUI testing a major priority.

Where your environment provides desktop interaction, actively launch and operate Vortex.

Do not rely exclusively on direct calls to internal functions.

Test the same actions a real user performs with a mouse and keyboard.

Where practical, use Windows UI Automation, graphical automation, and existing GUI smoke infrastructure.

Test:

- Hovering over track boundaries.
- Dragging individual track heights.
- Dragging panel dividers.
- Reordering tracks.
- Moving tracks into folders.
- Expanding and collapsing folders.
- Right-clicking clips.
- Drawing selection rectangles.
- Moving multiple clips.
- Dropping a clip onto an incompatible track.
- Pressing keyboard shortcuts.
- Typing into text inputs without triggering DAW shortcuts.
- Opening and closing native plugin windows.
- Recording through the virtual keyboard.
- Recording generated chords and arpeggios.
- Watching the count-in.
- Toggling automation visibility.
- Copying and pasting actual VST effects.
- Starting plugin scans.
- Closing and reopening plugin browsers during scans.
- Clicking audio files to preview.
- Clicking empty File Explorer space to stop preview.
- Navigating the embedded browser.
- Downloading an audio file.
- Saving MIDI and audio into the user library.

Capture diagnostic evidence where appropriate.

If graphical interaction is genuinely unavailable, document that limitation and provide reproducible manual verification steps.

Do not claim interaction tests passed if only the underlying methods were invoked.

## 61. Regression and stress testing

Run the existing and expanded test suites in both Debug and Release configurations.

Use the existing build scripts and CDB debugging infrastructure.

Verify appropriate commands, including:

`powershell -ExecutionPolicy Bypass -File scripts\build.ps1 -Config Release`

`powershell -ExecutionPolicy Bypass -File scripts\build.ps1 -Config Debug`

`powershell -ExecutionPolicy Bypass -File scripts\smoke_test.ps1 -Config Debug -UseCdb`

`powershell -ExecutionPolicy Bypass -File scripts\smoke_test.ps1 -Config Release -UseCdb`

Inspect actual script parameters before running them.

Only use the existing `-KillRunning` option when appropriate and after protecting unsaved project state.

Stress-test simultaneous activities, including:

- Playing a project while scanning plugins.
- Playing a project while downloading audio.
- Playing a project while using an AI provider.
- Recording while resizing panels.
- Opening and closing plugin editors repeatedly.
- Creating and deleting tracks repeatedly.
- Reordering folders during playback.
- Switching projects while background operations are running.
- Canceling an active AI request.
- Closing the application during a scan or download.
- Loading a sample while a plugin editor is open.
- Saving projects while automation is active.
- Repeatedly switching between the AI, File Explorer, and Web Browser tabs.

Verify that Vortex remains responsive.

Measure startup, shutdown, idle resource usage, and playback performance against the existing baseline.

Treat unexpected deadlocks, crashes, corrupted projects, severe audio dropouts, and data loss as release blockers.

Document legitimate third-party exceptions separately with supporting evidence.

## 62. Release completion criteria

Vortex v1.1.0 should not be considered complete until:

- The v1.0.0 backup has been verified.
- Existing projects remain compatible.
- Requested editing functionality is implemented.
- Track and panel resizing work.
- Automation visibility functions independently of automation processing.
- Recording count-in works across time signatures.
- MIDI performances, chords, and arpeggios record correctly.
- Track numbering reflects actual hierarchy.
- Folder FX processing works.
- Master track restrictions work.
- Plugin discovery operates asynchronously.
- Plugin scan progress persists across browser reopening.
- Compatible clip movement works.
- Incompatible drops are rejected safely.
- Universal clipboard operations work.
- Empty MIDI clips can be created.
- The project and user library structure is functional.
- Audio and MIDI can be saved to the library.
- File Explorer improvements work.
- Antigravity and Codex integrations are implemented through supported mechanisms.
- Reasoning controls reflect actual model capabilities.
- AI conversations preserve turns.
- MCP integration is functional.
- Lyria generates real audio when properly authenticated and authorized.
- Generated audio can be imported and saved.
- The embedded browser supports ordinary browsing and persistent profile data.
- Existing regression tests continue passing.
- New automated tests pass.
- Interactive behavior has been verified wherever possible.
- Known limitations are accurately documented.

If a feature requires credentials, billing authorization, unavailable hardware, unsupported provider functionality, or manual user interaction, document it precisely rather than fabricating completion.

## 63. Final deliverables

At the conclusion of the release, provide:

### Versioned software

- Verified v1.0.0 backup.
- Updated v1.1.0 application.
- Debug build.
- Release build.
- Updated MCP executable.
- Updated plugin scanner.
- Updated test executables.
- Updated installer configuration.
- Installer where the necessary packaging tools are available.

### Development report

Provide a detailed final report containing:

- Implemented features.
- Modified files and subsystems.
- Important architectural decisions.
- Bugs discovered and resolved.
- Automated test results.
- GUI test results.
- Live MCP verification results.
- Provider integration verification results.
- Known limitations.
- Remaining manual testing.
- Build instructions.
- Launch instructions.
- Backup location.
- Release commit and Git tag where appropriate.

### User documentation

Provide instructions explaining:

- New keyboard shortcuts.
- Track resizing.
- Folder organization.
- Recording.
- Plugin scanning.
- Library management.
- Connecting Antigravity.
- Connecting Codex.
- Configuring Lyria.
- Using the integrated browser.
