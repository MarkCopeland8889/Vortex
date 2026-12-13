# Vortex 0.2.1 limits

Use the preview for sketches and duplicate test projects. Keep separate backups of important audio. Physical performance, long sessions, recovery under interruption and clean-machine installation still need verification.

| Area | Current behavior | Follow-up |
| --- | --- | --- |
| Recording | One target at a time. Recording proceeds linearly. Live monitoring is off. Capture stays in RAM for at most 240 seconds or 32 million frames, bounded by remaining media space. | Disk-backed capture, latency calibration, take lanes, comping, loop takes and crash recovery |
| MIDI | Incoming keyboard channels share the selected part. Pedal sustain extends recorded note durations. Events from physical devices are consumed at callback boundaries. | Verify hardware, sample offsets, multi-channel CC, clock, expression and controller disconnects |
| Storage | Project XML under 64 MB, 48 million frames per mono or stereo file, 96 million unique frames per song. Missing or changed audio prevents recall. The latest recovery snapshot is written after editing pauses. | Asset relinking, versioned journals and temporary capture fragments. Undo is in memory for up to 64 edits |
| Editing | A focused region or a group of notes can be copied. Multi-region transfer and general cross-application clipboard import remain incomplete. Automation currently covers track volume. | Extend selection, fades, comping, clip tools and automation |
| Processing | Graph preparation, plug-in changes and media I/O can block the interface. Rebuilding can reset tails and some held voices. The audio engine retains compatible native voices. | Worker preparation, smoother live updates and extended real-time stress runs |
| Routing | Up to 72 tracks, 12 inserts per chain, one separate group send per nongroup source. Groups require zero-latency inserts. Key detection is provided by Granite. | More sends, per-slot taps, latency on groups, additional plug-in bus layouts and independent true-peak verification |
| Plug-ins | Discovery runs in a child. Playback and editors run in process. Native edits are applied on closing the editor. A scan cannot rule out a processor crash. | Save first. Use Open safe copy to skip external instruments and all insert chains. Rescan a restored VST3 at the same path. Relocation, sandboxed runtime and other formats remain open |
| Libraries and tools | Personal local library, 24 initial synth patches, sampled kits, and the 100-effect bank. | Full asset browser, SF2/SFZ, CLAP, AI agents, generation, browser and the separate Singularity instrument are pending |
| Validation | Simulated interface input, offline comparison and short silent Windows output checks. | Human listening through the actual device, hands-on GUI, physical inputs, extended load and clean-machine testing |

Neither VST3 used in the integration test is distributed in the portable folder. No dedicated FL integration or content is included. No external accounts are needed for this preview.
