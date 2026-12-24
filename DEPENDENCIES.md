# Personal development dependencies

Vortex 0.5.0 reuses the bundled sound libraries, processor bank, JUCE and current Windows tools. The new inserts use the C++ standard library and the in-tree processor interface. The native instrument shares the in-tree Singularity code with the standalone listening build. No new package or global installation is required.

The separate singularity/CMakeLists.txt uses the same installed Windows C++20 build tools and checked-out JUCE modules for GUI, audio devices, file formats and DSP. It does not fetch or install dependencies.

Vortex 0.4.0 uses the existing Windows toolchain, processors, WebView2 loader, sample libraries and notice set. The performance scheduler, sample editor and curve tools add no external runtime. Vital is an optional local test instrument and remains outside the portable output.

Check the locked artifact digests in scripts/build.ps1, scripts/setup.ps1, scripts/webview.ps1, scripts/bank.csv and [the pinned instrument artifacts](scripts/instruments.lock.json). Pin approved source tags, SHA-256, local use rights, retrieval date, tested architecture, supported channels and upgrade notes before changing any dependency. Re-run save/restore, native-editor and render tests on an update.

| Component | Evidence | Work still needed |
| --- | --- | --- |
| Windows x64, MSVC 14.44, CMake 3.31.6, Ninja, C++20 | Debug and Release built and passed the four suites | Recheck on a clean machine |
| [JUCE 9.0.7](https://github.com/juce-framework/JUCE/releases/tag/9.0.7) | Commit ae9ad0d7bc5f7a96d11c69b23c1560132aadb99a | Long sessions, disk streaming, device changes and broad plug-in coverage |
| [FST](https://github.com/pierreguillot/FTS) | b16f9b7ce8ab9675747e413f2d1b51df8df142df for selected legacy x64 effects | Keep isolated from general plug-in registration. Review pointer layout, process lifetime and the pinned binary allowlist |
| [Granite](https://github.com/epsilon-records/granite) | bed64f02b7464289755a189dcc4b78bce0d1471b. Master and track sidechain integrated. External key, 96-frame alignment at 48 kHz, sample ceiling and bypass tested | Independent true-peak measurement and live performance testing |
| [Airwindows](https://www.airwindows.com/vsts/) | The personal build packages 100 effects from WinVST64s. SHA-256 4F30CA7586838058535B3E442322D52728104CF627036BB2A710908FE30570A3 | Local 100-entry [manifest](scripts/bank.csv) includes individual hashes and byte counts. Treat the upstream archive as mutable |
| [VST3](https://github.com/steinbergmedia/vst3sdk) | Vital 1.5.5 and ValhallaFreqEcho 1.2.0 ran together, including editor creation, state recall and bounce | User input in native editors, MIDI output, many instances and additional bus layouts |
| [CLAP](https://github.com/free-audio/clap) | Planned | Verify the SDK, multi-class factories, extension negotiation, event IDs, main-thread callbacks and editor teardown |
| [Instruments and players](docs/SoundLibrary.md) | TinySoundFont a3621a1, sfizz 1.2.3, FluidR3, GeneralUser GS, Virtual Playing Orchestra and Salamander | Full sample and articulation coverage, long streaming runs |
| [Bundled VST3s](docs/NativeCatalog.csv) | LSP 1.2.37 built locally for Windows x64 and portable Surge XT 1.3.4. 200 classes passed short runs. | Individual effect validation, performance and additional buses |
| [FluidSynth](https://github.com/FluidSynth/fluidsynth) and [Signalsmith Stretch](https://signalsmith-audio.co.uk/code/stretch/) | Candidates | Test footprint, latency, sound, licensing, supported opcodes, large files and shutdown |
| [WebView2](https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/overview-features-apis) | Microsoft.Web.WebView2 1.0.3405.78, pinned NuGet digest in scripts/webview.ps1. Static x64 loader, existing Windows WebView2 Runtime. Tested loopback and public Splice navigation. | Recheck missing runtime, authentication, focus and mixed DPI |
| Local agents and optional cloud | Research only | Recheck runtime, policy, account, quota and feature capability at point of use |

Toolchain detection was local. No legacy project build, old dependency cache or original workstation code is a dependency.
