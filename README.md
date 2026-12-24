# Vortex

[Launch Vortex](out/Vortex-0.5.0/Vortex.exe) · [Portable ZIP](out/Vortex-0.5.0-Windows-x64.zip) · [Quick start](START-HERE.md) · [Hear the example](out/Vortex-0.5.0/Examples/Violet%20Hours.wav) · [See the mixer](out/Vortex-0.5.0/Previews/Mixer.png)

**Vortex 0.5.0** is a personal Windows x64 workstation. Keep the full portable folder together. Placing it beside [0.4.0](out/Vortex-0.4.0/Vortex.exe) makes those songs appear under Recent projects. Open a song to work on a new copy. Save it under a different name. Use [0.3.3](out/Vortex-0.3.3/Vortex.exe) for pre-0.4 material.

[What's new](docs/Release05.md) covers the [Singularity instrument](out/Vortex-0.5.0/Previews/Singularity.png), [20-point EQ](out/Vortex-0.5.0/Previews/EQ.png), [Dynamics](out/Vortex-0.5.0/Previews/Dynamics.png), held-note Arp, and Legato by pitch or next onset. [Listen to the sound check](out/Vortex-0.5.0/Examples/Singularity05.wav) or [open the editable example](out/Vortex-0.5.0/Examples/Singularity05.vtxsong).

Try Keys & voice. Hold A, then hold Shift and release A. Release Shift to lift the pedal. Press F2 to switch between Select and Edit while the keyboard is active. Esc exits typing for single-letter commands. K turns typing back on.

Open [Advanced Chords](out/Vortex-0.5.0/Previews/Pattern1.png) and give a key a second voicing with +. Try separate [Arp](out/Vortex-0.5.0/Previews/Pattern2.png) and [Strum](out/Vortex-0.5.0/Previews/Pattern3.png) orders. The recorded notes stay editable when you switch presets. Dynamic transpose changes pitched playback and exports across the song. Audio tracks, pads and drums keep their pitch and assignments.

Add a [Sampler Pad](out/Vortex-0.5.0/Previews/Pads.png), drop a sound onto a square and drag the waveform edges to trim it. Drag it back to an audio lane to keep the edits, or Alt+drag for the original. [The guide](START-HERE.md) covers envelopes, groups, automation, insert copying and the rulers.

Open Violet Hours and press **B** for the [Library](out/Vortex-0.5.0/Previews/Library.png). Files opens on the sound catalog. Click a sound to preview it, click blank space to stop and pin any accessible folder with +. Browser opens Splice with a bookmark bar in a separate WebView2 profile. AI shows Coming soon.

Enable **Anchor** next to Import and click the ruler. Space now returns to that beat when stopping. With typing on in Instrument, hold **A** and move the dot. The dot stays silent on its own. Toggle **Build** to retain the octave root as you add sevenths and higher tones.

A missing plug-in opens a protected repair copy with healthy channels available. Use **Repair plug-ins** in the project menu. A fresh ZIP can import registrations by rescanning a trusted earlier StudioData/Plug-ins folder. The [guide](START-HERE.md) covers recovery and restarting the full mix.

Press Space to play. Drag a note in the [piano roll](out/Vortex-0.5.0/Previews/Piano.png) while it plays. Use Fit to see muted parts outside the clip. Exit typing with Esc, then press A for automation, X for the mixer or Shift+X for a second mixer window. Open a native editor and use its Play keys strip to audition sounds.

[Browse 938 sounds](out/Vortex-0.5.0/Sound%20catalog.csv) · [200 stock VST3 classes](docs/NativeCatalog.csv) · [100 Airwindows effects](scripts/bank.csv) · [Source inventory and limits](docs/SoundLibrary.md) · [Hear the orchestra and drums](out/Vortex-0.5.0/Examples/Library.wav) · [Hear Surge with LSP](out/Vortex-0.5.0/Examples/Surge.wav)

Keep the complete folder together. The portable files and personal data stay outside source control.

The application is **Vortex**. The development folder is Vortex-Astra. This project has independent code, storage and tests.

[What works](PROGRESS.md) · [Current limits](KNOWN_ISSUES.md) · [Next implementation tasks](TASKS.md) · [Build and test](HANDOFF.md)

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
