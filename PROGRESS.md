# Vortex 0.5.0

[Launch](out/Vortex-0.5.0/Vortex.exe) / [Quick start](START-HERE.md) / [Release guide](docs/Release05.md) / [Test evidence](docs/Verification.md) / [Remaining limits](KNOWN_ISSUES.md)

This release hosts the Singularity instrument with 16 macro lanes. It adds two modes of Legato, one held-set Arp sequence per manual input, VORTEX EQ and VORTEX Dynamics. It keeps the earlier route for legacy ducking and opens format-3 songs as protected copies. Application source 624d0c4. Guide and package inputs 18c19bc.

All six Debug and Release test groups passed. The [private ZIP](out/Vortex-0.5.0-Windows-x64.zip) passed verification on 7,353 entries. A fresh extraction passed 13 test commands. The packaged executable found the earlier project and recovery metadata. The 0.4 demo matched its original stereo WAV after a save and reopen. Two fresh processes reproduced the generated mix, MIDI and stems. Hardware latency, long-session reliability and final flagship acceptance are open.

## Vortex 0.4.0 history

Personal Windows x64 preview, December 23, 2026. [Launch](out/Vortex-0.4.0/Vortex.exe) / [ZIP](out/Vortex-0.4.0-Windows-x64.zip) / [Quick guide](START-HERE.md) / [Verification](docs/Verification.md) / [Limits](KNOWN_ISSUES.md)

Use this build for new songs. Keep 0.3.3 for earlier material. The new version starts with its own data directory and plug-in registrations. Application source is 44a1e8e. There are no changes to the earlier portable build.

- Record performed chord, strum and Arp notes directly. Hold Shift for sustain. Use the Rec Q grid to move the start of a performance without straightening its internal timing. F2 toggles the note tool with typing active.
- Open the Advanced Chords, Arp Order and Strum Order windows. Use per-key passes, custom chord notes, three Arp modes, project and global preset storage, and targeted resets. Dynamic transpose acts once on pitched instruments throughout the project and exports.
- Add a blank Sampler Pad, edit its sample range and envelopes, resize the grid without losing sounds, and drag edited or original audio to the arrangement.
- Drop tracks onto folders or the group Instrument panel, edit curves per segment, move or copy inserts with their own automation, drag a cycle over bar numbers and seek from either ruler.

Both build configurations passed. All 15 checks ran successfully from a fresh extraction, including a 16-bar save and reopen rehearsal and two separate Vital processes. A prior Debug timeout during loss of power passed on repeat. The first minute of the 32-track offline endurance run logged 102 blocks over 10 ms out of 6,000 with zero silent blocks. The measurement includes processing and owner cleanup. The [0.4 endurance result](build/endurance04k/result.txt) subsequently recorded a stop after 41 minutes when AC power disconnected. Hardware playing and listening still need musician review.

## Earlier releases

## Vortex 0.3.3

Personal Windows x64 preview, December 21, 2026. Application source f9fb23a. [Launch Vortex](out/Vortex-0.3.3/Vortex.exe) · [Portable ZIP](out/Vortex-0.3.3-Windows-x64.zip) · [Guide](START-HERE.md) · [Evidence](docs/Verification.md) · [Limits](KNOWN_ISSUES.md)

## Playback and chord controls

- Select [Anchor](out/Vortex-0.3.3/Previews/Edit.png) beside Import and choose a ruler position. Stopping with Space returns to that spot. Cycle turns off for a position outside its range.
- Use K to enable typing in [Instrument](out/Vortex-0.3.3/Previews/Voicing.png). The dot stays silent by itself. Moving it under a held key changes only the tones that differ. Build keeps the upper root when adding seventh, ninth and higher extensions.
- During a change of monitor mode, the selected instrument keeps playing. On a seek, resume or return from isolation, eligible notes in progress restart. Retriggering can repeat the attack of the sound.
- The project menu can reload the audio engine and restore the full mix. A plug-in load failure opens a protected repair copy. Working channels continue to play. Use Repair plug-ins to review failures or retry, and Scan plug-ins to import or rescan registrations. Audio export blocks incomplete mixes. Manually opening a safe copy still disables external instruments and insert chains.

## Reproduction and verification

A generated song with Vital 1.5.5 in the previous engine produced zero peak twice when switching to Direct during a long note, returning to the full mix and resuming that note. After the fix the registered Vital patch played through those same transitions and after a fresh process reopened the song. Starting with an empty registration directory also reproduced the reported unavailable ID on a test song saved without descriptive identity. Scanning the original Vital module reconnected it with the stored patch intact. The user's specific project and the trigger for its missing registration remain unverified.

Both Debug and Release passed all four CTest suites. The portable app passed the four suites, the real editor and catalog checks, the local browser and Library checks, the silent device test and the two-process Vital fixture. The local folder includes the 29 verified VST3 registrations copied from the previous personal preview. The ZIP excludes StudioData. No personal sessions, recordings or browser profiles were migrated.

[7,340 verified files](out/Vortex-0.3.3/Files.csv) plus the manifest. The ZIP contains 7,341 verified entries and occupies 1,750,781,524 bytes. ZIP SHA-256 `BC63B7AF9A9ED4391DEB5F60688D302946D52EBD57B28B5CB0BF08284747C134`.

# Vortex 0.3.2

Personal Windows x64 preview, December 20, 2026. Application source 62a4743. [Launch Vortex](out/Vortex-0.3.2/Vortex.exe) · [Portable ZIP](out/Vortex-0.3.2-Windows-x64.zip) · [Guide](START-HERE.md) · [Limits](KNOWN_ISSUES.md)

## What changed

- Drag an arrangement region to the project edge or a track header to the first or last row. Playback follows moved MIDI and audio. Esc cancels a gesture and one undo restores a drop. Stopped edits defer timeline preparation to Play or Record.
- In [Piano roll](out/Vortex-0.3.2/Previews/Edit.png) choose Select with 1 or Edit with 2 when typing mode is off. Both delete on right-click. Zoom out to sixteen times the fitted span. Low latency isolates the selected channel. Track FX keeps its inserts. Both modes bypass the master limiter.
- In [Instrument](out/Vortex-0.3.2/Previews/Voicing.png) click once to follow the chord dot, click again to release or drag and let go. Fixed velocity and Key shift affect the notes you play and record. High voicings keep the bass on the key you played when inversions are off.
- The sidebar and [mixer](out/Vortex-0.3.2/Previews/Mixer.png) share a nonlinear fader. Click a gain value to type dB. New tracks and masters start at 0 dB. Existing song gains remain unchanged.
- Live insert controls update the current instance. An LSP test exposed a stale parameter on immediate save. The project now stores VST3 panel changes by parameter ID and reapplies them after restoring the preset. Use Save As when editing an older song.

## Verification

- [Debug](build/Debug-032.log) and [Release](build/Release-032.log) passed all four suites. [The packaged run](build/portable032-final/status.txt) covers 100 engine assertions, 81 simulated interface checks, [51 performance checks](build/portable032-final/performance.txt), 100 Airwindows probes, [23 native editor checks](build/portable032-final/live-editor.txt), 31 Library checks and 13 local browser checks. [Stock and sounds](build/portable032-final/catalog/status.txt) cover 200 VST3 classes and the 938-entry catalog.
- [Repeated timing runs](docs/Verification.md#editing-time-on-this-pc) with 64 MIDI tracks and 65,536 notes measured 2.57 ms per stopped note edit, 2.66 ms per audio move and 2.76 ms per insert change after tuning validation. These are medians in generated projects. Drawing, physical input and audio output are measured separately or remain untested.
- [Silent device run](build/portable032-final/device.txt) used the Windows Audio Realtek output. The device offered only 480 samples at 48 kHz. A Direct run divided callbacks into 32-sample processing blocks. No late callbacks were logged across 201 normal and 100 Direct callbacks. Physical round-trip latency and a human performance session remain unverified.
- The [packaging check](build/Release/package-032.log) matched 7,340 files to the build inputs. The [ZIP check](build/Release/archive-032.log) verified 7,341 entries including the manifest. The ZIP is 1,750,739,156 bytes. SHA-256 is `877F06269ABB1A5B5578E60680CC5A495EB0A957D6A0B3AA13E6A864C0F2C0F7`.
- The [fresh extraction](build/Portable%20check%200.3.2%20final/integrity.txt) matched the application, manifest, quick guide, sound catalog and two updated previews. [Testing the extracted executable](build/Portable%20check%200.3.2%20final/checks/status.txt) repeated the 51 performance checks and 23 live editor checks from a separate path.

## Previous preview 0.3.1

Personal Windows x64 preview, December 17, 2026. Application source 3038a2b. [Launch Vortex](out/Vortex-0.3.1/Vortex.exe) · [Portable ZIP](out/Vortex-0.3.1-Windows-x64.zip) · [Guide](START-HERE.md) · [Limits](KNOWN_ISSUES.md)

Press B in a song to open [Files](out/Vortex-0.3.1/Previews/Library.png) on Sounds. Browse folders and drives, enter a path or use pins. One click auditions a sound and a blank click stops it. Select Import, Add track or Replace sound to edit the song. [AI](out/Vortex-0.3.1/Previews/AI.png) shows Coming soon. Browser opens Splice using a separate WebView2 profile with bookmarks and an expandable page.

## Release checks

- Debug and Release passed all three CTest suites. [Portable runs](build/portable031/status.txt) passed the engine's 94 assertions, 81 simulated interface checks, 100 Airwindows probes and 17 live editor checks. The [content runs](build/portable031/catalog/status.txt) processed all 200 stock classes and checked the 938-entry catalog, including two GM banks and 462 SFZ mappings.
- [31 Library checks](build/portable031/library.txt) include auditions during playback and recording, silent captured mix during isolated preview, stale-request cancellation, invalid audio, folder history, pin persistence and AI tab behavior.
- [13 embedded browser checks](build/portable031/browser.txt) passed on loopback. [7 online checks](build/portable031/splice.txt) passed with the actual Splice page title and advancing transport in a hidden panel. No account, paid downloads, physical devices or hands-on desktop interaction were tested for this update.
- [Package](build/Release/package-031.log) compared 7,338 files with the build inputs. [ZIP verification](build/Release/archive-031.log) checked all 7,339 entries including the manifest by SHA-256. The archive is 1,750,501,408 bytes. SHA-256 is 09BCB92819817568F40D082781EFE398714EA3BD2FE16F7DE9E86D5D2A3894FD.
- [Fresh extraction](build/Portable%20check%200.3.1/checks/status.txt) on this PC passed all 31 Library and 13 browser checks from a separate folder with spaces in its path. The executable, manifest, catalog, Files and AI preview images matched the packaged files.

## Previous preview 0.3.0

Personal Windows x64 preview, December 13, 2026. Application source checkpoint e961872. The previous release is preserved. [Launch Vortex](out/Vortex-0.3/Vortex.exe) · [Portable ZIP](out/Vortex-0.3.0-Windows-x64.zip) · [Start here](START-HERE.md) · [Limits](KNOWN_ISSUES.md)

## What changed

- [Piano roll](out/Vortex-0.3/Previews/Piano.png) moves notes during playback and changes pitch as you drag. With the magnet on, the grabbed note's start lands on the closest project grid line. Choose Bar to follow the meter. Other selected notes keep their relative timing. Esc cancels and a completed drag takes one undo step. Fit shows dimmed portions outside the clip. Sessions retain the full note. Playback and exported MIDI use the portion inside the clip. Synth releases and effect tails are allowed to decay.
- The roll has independent snap, straight, triplet and dotted grids through 1/128, two resize edges, horizontal zoom, octave controls, selection or region transposition and adjustable quantization. Drag over track numbers for ranges or in empty arrangement space for a marquee.
- [Automation](out/Vortex-0.3/Previews/Automation.png) puts Master first. A shows the target menu under each track. Choose volume, pan, channel controls, synth settings or exposed insert parameters. Tempo changes by bar. The [mixer](out/Vortex-0.3/Previews/Mixer.png) offers three widths. Shift-drag a fader for fine changes or type a value using right-click. Sidebar gain is editable.
- [Voicing](out/Vortex-0.3/Previews/Voicing.png) starts with Triad, 1-3-5-1, Seventh, Ninth, Eleventh and Thirteenth. The second row doubles the played root an octave up. Grids up to 12 by 12 preserve access to all 13 voices. The horizontal axis can retain the bass or invert the chord. Arp steps follow the song clock.
- One native editor can stay open while playing, recording, adjusting a sound or controlling the transport. Its lower strip includes a clickable keyboard, Play keys, octave, Play, Rec and Panic. The active processor is shared with playback. Offline jobs have separate instances.
- [938 selectable sounds](out/Vortex-0.3/Sound%20catalog.csv) include FluidR3 GM, GeneralUser GS, Virtual Playing Orchestra and Salamander drums. The [200 VST3 classes](docs/NativeCatalog.csv) include nine instruments and 191 effects from LSP and Surge Synth Team. The [100 Airwindows effects](scripts/bank.csv) remain available. [Source inventory](docs/SoundLibrary.md) distinguishes the installed content from the [additional references](docs/SourceIndex.csv).
- Use Save As for older songs. This preview reads schema 1 and writes schema 2. User data lives in StudioData beside each executable.

## Voicing update

The [Release checks](out/Vortex-0.3/Checks) passed 94 engine assertions, 81 interface checks, 100 Airwindows probes and 17 live editor checks. The [portable interface check](build/chord03/portable/interface.txt) also passed all 81. The original demo ID is preserved. All 7,333 ZIP entries matched SHA-256. The refreshed ZIP is 1,749,054,310 bytes with SHA-256 1E998C4205E797F6CE8ACA30638F0C7683F140953CB2E65A3C9947FD52A977CD.

## Original 0.3.0 evidence at dd15f8f

| Run | Outcome |
| --- | --- |
| [Debug](build/Debug-now.log) and [Release](build/Release-now.log) | All three CTest targets passed in each build. 92 engine assertions, 77 simulated interface checks and 100 independent Airwindows effect probes. |
| [Portable verification](build/portable03/status.txt) | Eight command-line checks passed using the packaged executable. [Engine](build/portable03/results.txt) · [Controls](build/portable03/interface.txt) · [Effects](build/portable03/bank.txt) |
| [Live editor](build/portable03/live-editor.txt) | 17 checks passed with real Surge XT and LSP Compressor Stereo processors and offscreen editors. Input gain changed the measured peak from 0.0655162 to zero. Restoring gain restored output before close. Simulated typing, incoming MIDI, modal focus, recording, moving events, bypass, master editing, save and recall passed. |
| [Stock VST3](build/portable03/stock.txt) | Re-scanned all 198 LSP classes in the shipped bundle. 200 classes instantiated and processed short buffers. Two stock editors created. Compressor threshold automation read back at 0.4 and 0.8. [Hear the bundled render](out/Vortex-0.3/Examples/Surge.wav). |
| [Library](build/portable03/sounds.txt) | Both GM banks produced audio for 128 melodic programs and 47 percussion keys apiece. 462 SFZ mappings parsed. Violin, trumpet and full drum kit produced audio. [Hear the render](out/Vortex-0.3/Examples/Library.wav). |
| [External VST3 integration](build/portable03/native-session.txt) | Vital 1.5.5 and ValhallaFreqEcho 1.2.0 passed editor lifecycle, project recall, quarantine, cancellation and bounce checks. Peak −28.761 dBFS. These two plug-ins remain external. |
| [Device](build/portable03/device.txt) | Realtek Windows output only. 48 kHz, 480-frame buffer, 200 callbacks, zero reported late, 0.6560 ms worst measured processing time. Speaker samples were cleared before output. |
| [Demo](out/Vortex-0.3/Examples/Violet%20Hours.wav) | Eight bars plus tail. Compared a 24-bit decoded stereo bounce with a 137-frame stream after 240 frames of alignment. Maximum excerpt difference 0.000000119. |
| [Manifest](build/Release/manifest.txt) and [archive](build/Release/archive.log) | Verified 7,332 files against build sources. All 7,333 ZIP entries including Files.csv were checked by SHA-256. The ZIP is 1,750,181,994 bytes. |
| [Fresh extraction](build/Portable%20check%200.3.0/check%20results/status.txt) | On this same PC, extracted into a new path containing spaces. Host, engine, interface, live editor, stock plug-ins, library and snapshot checks passed. Piano, Mixer, Arrange, Violet Hours WAV and Sound catalog.csv matched the package byte for byte. |

The checks use generated events and offscreen UI. Physical keyboard and microphone recording, real touchpad gestures, vendor-specific preset search focus, sustained load and a second machine still need evaluation. See the [evidence matrix](docs/Verification.md), [full target](docs/Coverage.md) and [remaining tasks](TASKS.md). The three supplied briefs were read in full. This preview covers part of the full workstation and synth plan.
