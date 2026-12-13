# Technology choices and tradeoffs

> Use proven device and plug-in infrastructure. Let Vortex own the song model, edit commands, file format and synth engine.

**Windows x64 and C++20.** The experimental host used Visual Studio 2022 Build Tools, CMake, Ninja and JUCE 9.0.7. Retain that choice provisionally for MIDI, device I/O, audio formats, native editors and VST3. Keep platform dependencies in adapters. Make the renderer callable without opening a DAW window.

**Alternatives.** Evaluate Tracktion Engine against a reference edit, folder routing and plugin life-cycle test before committing to a larger engine dependency. Qt offers native desktop tools but would introduce a second GUI and editor ownership model. Rust with CPAL is viable for workers or devices but would still need a native hosting boundary here. Keep one primary GUI and one clock.

**Windows audio.** Start with WASAPI shared. Offer exclusive where validated. Review ASIO SDK terms and hardware support before enabling an optional low-latency driver. Evaluate DirectSound as a compatibility fallback only. Surface the actual rate, buffer and input/output latency. Reopen safely after device loss.

**Notes and playback.** An event keeps its complete timing when it crosses a clip boundary. The renderer and MIDI export share one windowing rule. Pointer updates publish a track event list for playback. A single command enters undo history upon release. The live VST3 editor and the audio engine share the same instance until it becomes incompatible. Offline jobs use their own.

**Signal processing.** TinySoundFont handles SF2 and sfizz handles SFZ in 0.3.0. Evaluate Signalsmith Stretch against transient and vocal material and compare FluidSynth if necessary. Keep file decoding behind a media service. Benchmark latency and memory before selecting or shipping any optional dependency.

**Personal-use boundary.** Maintain pinned sources and license files. JUCE is offered under AGPLv3 or its commercial terms. FST has GPL terms. Granite and the Airwindows source include MIT notices. Preserve notices and check individual binaries. No distribution or license purchase is part of this plan.

**First decision after review**  
Archive the current checkpoint. Retire the dedicated FL probe before building features. Keep the generic legacy adapter only for individually verified, permitted effects. The product must pass on a machine with no FL installation.

Further reading   [JUCE 9.0.7](https://github.com/juce-framework/JUCE/blob/9.0.7/LICENSE.md) · [Tracktion Engine](https://github.com/Tracktion/tracktion_engine) · [CPAL](https://github.com/RustAudio/cpal) · [Windows audio](https://learn.microsoft.com/en-us/windows-hardware/drivers/audio/low-latency-audio) · [ASIO license FAQ](https://forums.steinberg.net/t/asio-sdk-proprietary-licensing-faq/1044024)

[Plan index](README.md) · [Requirements](docs/Coverage.md)
