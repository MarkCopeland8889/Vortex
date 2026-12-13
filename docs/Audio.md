# Turn recorded sound into material

> Reuse one recording on a timeline, a sampler and a drum pad. Each use should have independent settings and the same recoverable source.

## Waveform editor

Build peak pyramids on a worker for overview, then switch to samples at close zoom. Import by drag or file chooser. Trim, slice at transients, split, reverse, loop, nudge and normalize through edit parameters. Draw gain, fade curves and crossfades. Keep destructive file replacement outside the default workflow.

Distinguish resampling, which links pitch and speed, from keeping the original duration during pitch shifts and preserving pitch during stretching. Give users warp anchors, transient protection and a comparison with the dry source. Cache offline renders by asset hash, algorithm version and edit settings.

## Sampler

MIDI 60 plays the original pitch by default. Offer root, cents, start and end, loop boundaries, crossfade, speed, pitch independence, reverse, ADSR, gain, pan, filter and polyphony. One-shot ignores key release, Gate releases on note-off and Loop sustains the selected range through its configured release. Prevent a zero-length loop.

## Drum rack

Support 16, 24 and 32 independent pads. Map the first bank to 1234, QWER, ASDF and ZXCV. Use bank switching for larger layouts with an editable map. Store a unique MIDI note per pad, sample, velocity response, trim, tuning, envelope, choke group, overlap rule, filter and routing. Show the hit in the editor and record it as a note.

**Acceptance**  
Load a 44.1 kHz sample in a 48 kHz song. Verify pitch at the root and octave, verify trim and reverse, choke an open hat, reopen the project and compare the resulting sequence.

Further reading   [Signalsmith Stretch](https://signalsmith-audio.co.uk/code/stretch/) · [sfizz](https://github.com/sfztools/sfizz) · [FluidSynth](https://github.com/FluidSynth/fluidsynth)

[Plan index](../README.md) · [Requirements](../docs/Coverage.md)
