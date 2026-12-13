# Vortex 0.3.0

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
