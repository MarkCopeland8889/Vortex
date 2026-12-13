# Vortex

[Launch Vortex](out/Vortex/Vortex.exe) · [Portable ZIP](out/Vortex-0.2.1-Windows-x64.zip) · [Quick start](START-HERE.md) · [Hear the example](out/Vortex/Examples/Violet%20Hours.wav) · [See the mixer](out/Vortex/Previews/Mixer.png)

**Vortex 0.2.1** is a playable personal Windows x64 preview. Open Violet Hours and press Space. Press X to mix or Shift+X for a second mixer window. The portable folder includes the application, 100 verified effects, an example project, its WAV and MIDI exports, notices and repeatable test results. The folder and local data are excluded from source control.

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
