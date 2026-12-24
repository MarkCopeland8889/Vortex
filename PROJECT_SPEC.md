# Vortex

## Vortex 0.5.0

The [0.5 release guide](docs/Release05.md) defines current behavior. Singularity ships inside the standard workstation. The first native effects are VORTEX EQ and VORTEX Dynamics, with independent wet lanes, interactive spectrum editors and external detection on Dynamics. Manual Arp follows held pitches. Legato joins note rows or ends a chord at the next onset. Preserve 0.4 project identity and source data by opening earlier songs as unsaved copies. Maintain separate launches and data folders for each release. The remaining flagship goals and musician review are still open.

## Singularity study scope

The independent [listening study](singularity/README.md) explores the flagship instrument before native integration. The two G4 voices must remain independently releasable and editable with their chord assignments, sustain and written pitch intact. Resolved takes must reopen and bounce deterministically. The 0.4 workstation remains unchanged. [Coverage and limits](docs/SingularityStudy.md) distinguish this work from the final scope.

## Vortex 0.4.0 for new songs

The [guide](START-HERE.md) describes the implemented gestures. The earlier 0.4 song format is independent of 0.3.3. Leave the earlier executable and songs alone. The target is a local Windows x64 preview.

- The keyboard starts active. F2 switches note tools. Shift and MIDI sustain share release behavior. A sustained strum finishes, and releasing the trigger stops further arpeggio attacks.
- Assigned keys keep independent chord variations and note orders. Manual chords use their exact pitch sets for Arp and Strum. Only Chord Times pause with Chords off. Arp can advance per run, press or timeline. Each sequence wraps after up to 16 passes. Reset covers every key of each selected generator.
- Record each played attack, release and velocity before dynamic transposition. Record quantization moves an entire pattern by the first attack's offset. The song pitch offset applies once to pitched instruments, including keyboard samples, in monitoring, playback and export. Audio, kits and Sampler Pad stay fixed.
- The blank Sampler Pad supports 4, 5 and 6 squares per side. Keep hidden slots silent with their settings intact. Store per-pad source bounds, playback mode, tuning, reverse, envelope curves and overall gain and pan. Program hits in MIDI. Support edited and original audio transfers.
- Support folder membership and member order, parameter-aware insert transfers, selection and shaping in automation and sample envelopes, independent piano scrolling, one playhead and a reusable main-ruler cycle.
- Save recallable performance and pad presets both locally to the project and in the portable global library. The running Times counters remain live state.

The rest of the document records the broader workstation target. See [verification](docs/Verification.md) for measured scope.

The application is **Vortex**. Use `Vortex.exe` for the Windows release. `Vortex-Astra` is the development folder name only. Do not reuse another application’s settings or project identifiers.

A personal, Windows-first production instrument for writing, tracking, arranging, editing, mixing and finishing music in one undoable session. The goal is fast, reversible musical work with pro-level audio integrity. Logic Pro is a workflow reference. This product has its own interface and project format.

## Current interaction requirements

Library opens on Files with Sounds selected. Pins reopen folders with one click. Users can browse drives, open folders or paste paths. Click a supported sound to preview through the monitor. Selecting another replaces it. Empty space stops playback of the preview. Import and replacement are explicit. AI displays Coming soon. Browser embeds Chromium with address entry, site bookmarks, Splice and a profile separate from the song and the user's regular browsers.

Preview MIDI and audio regions during motion, constrain time to zero or later and preserve audio duration when crossing tempo changes. Track order follows pointer movement. Clamp to the first and last valid slots. Commit once on release. Piano roll Select handles selection and moves. Edit handles creation, edge trims and velocity. Both tools delete notes. Zoom out to sixteen times the fitted view.

Allow click-to-follow and drag-to-set on the voicing grid and Vortex sliders. Preserve the raw keyboard layout while shifting live output by up to six semitones either way. Keep generated chords anchored to the played note unless inversions are on. Optional fixed velocity affects live and recorded MIDI. New gains start at unity. Use the same nonlinear taper and typed dB control on the sidebar and both mixers.

The voicing pad stays silent until a key is played. Held typing keys follow the pad across cell boundaries. Optional Build mode grows from 1 3 5 through 1 3 5 1, 1 3 5 7 1 and 1 3 5 7 1 9, retaining the octave through higher rows. An optional ruler anchor makes Space return to the chosen position. Isolating a channel and resuming a song should preserve or restore active sustained score notes.

An unavailable processor leaves the working channels playable. Keep a protected copy and offer retry and trusted VST3 rescan without dropping stored state. Require explicit repair, bypass or removal before audio export. An explicit safe open still suspends all external processors.

Experimental low latency monitors the selected channel through Direct or Track FX. Distinguish actual supported buffers from internal processing blocks. Defer fresh timelines while stopped and update only affected timelines during live edits.

A dragged note follows its original grab point in real time. The piano magnet moves its onset to the closest selected grid line, including a Bar option. Moving a selection preserves relative timing. The first and last edges remain editable beyond the region. The saved event keeps its full length. Playback and MIDI export intersect it with the current region. Fit reveals the silent portions. One gesture produces one undo step.

Native plug-in windows leave the transport and selected MIDI instrument active. Play keys enables typing from the native window. The master appears first with a tempo lane, regular mix controls and insert automation. Use [the operator guide](START-HERE.md) and [the limits](KNOWN_ISSUES.md) for the controls included in 0.3.3.

## Source of truth
The three supplied briefs were read in full. The functional requirements below are retained for traceability. Older assumptions about repository locations, legacy code, preserving an installed release, test counts, licensing and implementing Singularity immediately do not apply. For this independent line use only new tests, fresh code and primary upstream libraries. No legacy migration without a separate, user-supplied interchange specification. New priority requirements include an independent mixer, an open-source limiter with external key selection, approximately 100 individual open-source plugins and original native tools for instant sound selection and in-mixer recording. Dedicated FL integration has been dropped. No FL license, bridge or content will be used.

* [DAW vision and required capabilities](docs/briefs/Workstation.md)
* [Editing, recording, plugins and providers](docs/briefs/Workflow.md)
* [Later dedicated hybrid instrument](docs/briefs/Singularity.md)
* [Additional professional production workflows](docs/Production.md)
* [Delivery sequence](ROADMAP.md) and [current evidence](PROGRESS.md)

The pasted clipboard example is data, not a request to load code. Its opaque legacy payload does not describe any EQ bands. Do not invent them. A compatibility reader must safely reject unsupported state. A producer should be able to recover the original of any generated, bounced, or processed part.

The editor and an authorized assistant eventually call identical validated operations. The owner can work entirely offline, inspect a proposed change and undo a whole action. Never require a paid model for core DAW functions.

Read the [complete plan](README.md) and [requirements crosswalk](docs/Coverage.md). Each acceptance row includes all subrequirements in the supplied section. The owner approved implementation. The current preview and measured results are listed in [Progress](PROGRESS.md).
