# Vortex (Digital Audio Workstation for Windows)

Record audio and MIDI, build a sound in the **Singularity** synthesizer and mix a song with built-in instruments, VST3 plug-ins and spectral sidechain compression. Vortex keeps the notes you played editable, even after you change the chord, strum or arpeggiator preset.

**0.5.0** · Windows x64 · [Quick start](START-HERE.md) · [What's new](docs/Release05.md) · [All editions](CHANGELOG.md) · [Private archive](docs/ARCHIVE.md)

![Violet Hours in the Vortex arranger, with the chords open in the piano roll](docs/images/Piano.png)

## From a chord to a mix

**Play a part.** Use a MIDI controller or the computer keyboard. Give a key a different voicing on each press, set a strum order or arpeggiate a held chord. Quantize the first note while preserving the timing between notes. In the piano roll, **F2** switches between Select and Edit. **Shift** holds the sustain pedal.

**Shape the instrument.** In Singularity, assign one layer to the root and another to the fifth. Change the chord and listen to how each layer follows its role. Automate up to 16 macros and save the patch with the song.

![Singularity showing the four layers of Felt and Glass and their chord roles](docs/images/Singularity.png)

**Build a kit or play a sample.** Open the Library with **B**. Audition a sound, drop it onto a Sampler Pad, trim the range and draw an envelope. Drag the result into the arrangement to keep the edits or use **Alt+drag** for the original. Project transpose follows pitched instruments while audio clips, drums and pads keep their original pitch.

**Make room for the kick.** Insert VORTEX Dynamics on the bass and select the kick as the key. Use Overlap EQ to duck shared frequencies, then set Max duck to limit the reduction. VORTEX EQ gives you up to 20 points with adjustable width and a live spectrum.

| VORTEX EQ | VORTEX Dynamics |
| --- | --- |
| ![EQ spectrum and five control points](docs/images/EQ.png) | ![Kick controlling two frequency ranges in Dynamics](docs/images/Dynamics.png) |

## Open a session

1. [Restore the Windows package](docs/ARCHIVE.md) and extract the complete folder into a writable location. Start `Vortex.exe` and open **Violet Hours**. The **Singularity05** example includes a sound design session and a reference render.
2. Press **Space** to play. Enable **Anchor** and click a beat on the ruler to choose where playback returns on stop. Exit typing with **Esc**, then press **A** for automation or **X** for the mixer.
3. To revisit 0.4 songs, keep the earlier folder beside 0.5. Open a project in 0.5 and save the upgraded copy under a new name. Keep earlier editions for older formats. See [compatibility and monitoring](docs/Release05.md).

[938 sound choices](docs/SoundLibrary.md) · [200 stock VST3 classes](docs/NativeCatalog.csv) · [100 Airwindows effects](scripts/bank.csv) · [Standalone Singularity study](docs/SingularityStudy.md)

## Development

[What works](PROGRESS.md) · [Current limits](KNOWN_ISSUES.md) · [Next tasks](TASKS.md) · [Build and test](HANDOFF.md) · [Repository description and topics](docs/GitHub-research.md)

This is a private development archive. No public license is granted for original Vortex work. Bundled components retain their [own terms and notices](LICENSES.md). The Git history contains source, documentation and tests. Portable packages live in owner-only drafts. Personal songs, recordings and local profiles stay on the workstation.

## Approved design and requirements

The [review PDF](Vortex-Plan.pdf) captures the original plan at the review checkpoint. The owner subsequently authorized implementation. The 146 items in [the requirements register](docs/Coverage.md) describe the full target. See [current verification](docs/Verification.md) for delivered capabilities. The design chapters below include future features.

## Read in order

1. [Vortex](REVIEW.md)
2. [What belongs in each release](ROADMAP.md)
3. [How a song moves through the app](docs/Workspace.md)
4. [What happens when you press a key](docs/KEYBOARD_SHORTCUTS.md)
5. [Write harmony you can still edit](docs/Songwriting.md)
6. [The synth in the first song](docs/FirstSynth.md)
7. [Edit without losing a performance](docs/Editing.md)
8. [Recording should feel immediate](docs/RECORDING_ARCHITECTURE.md)
9. [Turn recorded sound into material](docs/Audio.md)
10. [Instant sounds and in-mixer capture](docs/NativeTools.md)
11. [The mixer is a working surface](docs/Mixer.md)
12. [A kick that makes room for the bass](docs/Sidechain.md)
13. [Plug-ins that survive a session](docs/PLUGIN_DISCOVERY.md)
14. [One hundred individual effects](docs/Effects.md)
15. [Automation follows the music](docs/Automation.md)
16. [From playback to a deliverable](docs/Rendering.md)
17. [The project owns its recordings](docs/USER_LIBRARY.md)
18. [Build a playable sound library](docs/Content.md)
19. [The assistant edits a real project](docs/MCP_API.md)
20. [Two agents, one conversation model](docs/AI_PROVIDERS.md)
21. [Generate recordings with consent](docs/MusicGeneration.md)
22. [A browser inside the right panel](docs/BROWSER_ARCHITECTURE.md)
23. [Singularity starts with a playable voice](docs/Singularity.md)
24. [Eight distinct sound engines](docs/SynthesisMethods.md)
25. [Make sound design controllable](docs/Modulation.md)
26. [From a description to an instrument](docs/SoundDesign.md)
27. [Writing beyond the first song](docs/Production.md)
28. [A recording studio that remembers takes](docs/Studio.md)
29. [From the mix room to the stage](docs/Delivery.md)
30. [What runs on each thread](ARCHITECTURE.md)
31. [Failure should cost seconds of work](docs/Recovery.md)
32. [Technology choices and tradeoffs](DECISIONS.md)
33. [What the evidence actually shows](PROGRESS.md)
34. [When each milestone is ready](docs/Sequence.md)
35. [The synth and professional expansion](docs/SequenceLater.md)
36. [How to prove a release works](TESTING.md)
37. [Remaining implementation tasks](TASKS.md)

## Source and project controls

[Scope](PROJECT_SPEC.md) · [Engineering instructions](AGENTS.md) · [Intake](docs/Source-record.md) · [Dependencies](DEPENDENCIES.md) · [Rights](LICENSES.md) · [Open risks](KNOWN_ISSUES.md) · [Handoff](HANDOFF.md) · [Detailed checks](docs/Verification.md)

The plan supersedes the prior FL idea. Keep the native preset instrument and audio recorder. No dedicated FL support is planned. No old project material was used.
