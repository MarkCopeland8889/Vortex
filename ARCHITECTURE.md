# What runs on each thread

> The song is the source of truth. The audio callback consumes a prepared snapshot. The user can keep playing while a sample or AI response loads.

## The document owns intent

Version a project with stable IDs for tracks, regions, notes, processors, ports, routes, parameters and assets. Use 64-bit sample positions and high-resolution musical positions. Integrate a positive tempo map to convert between quarter notes and samples. Meter changes adjust bar layout and accents. Absolute recordings and video keep time independently. Round once at a scheduled boundary.

**Edit service.** The UI, menu, keyboard, drag or permitted agent creates a typed command. Validate expected revision, target type, destination, ranges, cycles and permissions. Apply to a candidate document. Return the visible diff, reversible record and affected resources. On failure leave the published revision unchanged.

## The renderer owns sound

Compile a directed graph of sources, inserts, sends, returns, keyed inputs, buses and outputs. Resolve topology, channel counts, latency and maximum buffer sizes on a worker. Reuse unchanged processors. Activate the prepared state on a block boundary. Acknowledge it before reclaiming retired state on the owning thread.

**Callback.** Drain bounded input queues. Divide blocks at exact events. Process notes, control changes, gain ramps, routing, metering and output. Preallocate storage. No blocking locks, file access, AI, allocation, window lifetime changes or object destruction here. Reserve emergency note-off capacity and surface overflow.

## Shutdown order

Stop new commands, invalidate the project revision, cancel jobs, finalize armed capture, detach publishing, close native editors on their owning thread, drain callbacks, release processors and join workers. Avoid a worker waiting for the message thread that is joining it.

**Acceptance**  
Stress a graph swap while holding a chord. Confirm no freed instance is accessed. Moving a separator must publish zero audio graph revisions. Compare a deterministic real-time stream with the offline path.

Further reading   [Windows audio](https://learn.microsoft.com/en-us/windows-hardware/drivers/audio/low-latency-audio) · [JUCE hosting](https://docs.juce.com/master/classjuce_1_1AudioPluginFormatManager.html) · [MIDI specifications](https://midi.org/specs)

[Plan index](README.md) · [Requirements](docs/Coverage.md)
