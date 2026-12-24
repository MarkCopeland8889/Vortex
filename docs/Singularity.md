# Singularity starts with a playable voice

The [isolated listening study](../singularity/README.md) and [its evidence](SingularityStudy.md) cover the first instrument experiments. The owner authorized the [native 0.5 preview](Release05.md). Full D7 acceptance remains open.

> Keep the early analog instrument playable when Singularity arrives. A patch should describe exactly which version of which engine produced the sound.

## Native first

The 0.5 preview connects the shared instrument core to the track, transport, keyboard, chord and Arp pipeline, piano roll, mixer, macro automation, project history and offline renderer. Continue independent DSP testing and review remaining tool boundaries before authorizing wider distribution. Explore standalone, VST3 and CLAP packaging after native stability. Keep one patch schema for all targets.

## Voice design

**Per voice.** Four equal oscillators A-D with individual pitch, level, phase, tracking, unison, processing and filter routing. Two dedicated subs with a direct mono route, two noise generators and four multimode filters. Expose only controls that make sense for the selected synthesis method.

**Performance.** Poly, mono, legato, retrigger, note priority, constant-time or constant-rate glide, sustain, sostenuto, bend, mod wheel, aftertouch, MPE, microtuning and per-note expression. Choose the quietest released voice before a held voice. Fade voice steals. Preserve note identity when overlapping pitches arrive from separate channels.

**Budget.** Design limits of 128 notes and 16 unison voices per oscillator are independent targets. Use shared immutable tables, reusable voice and grain pools and per-patch cost estimates. Reserve resources at load time. Keep the requested patch unchanged when quality is reduced. Show exactly what changed.

## Seven working pages

Synth, Wavetable Editor, Modulation, Routing, Effects, Sequencer and Presets. Persist zoom and expanded modules. Provide numeric entry, default reset, A/B, copy module, locks, contextual MIDI learn, keyboard access and meaningful tooltips.

**S1 proof**  
Start from silence, make an oscillator audible with a real envelope, automate a parameter, sustain overlapping notes, render, reopen and compare. A prototype does not count as the finished instrument.

Further reading   [Oscillator research](https://research.aalto.fi/en/publications/filter-based-oscillator-algorithms-for-virtual-analog-synthesis/) · [Bitwig modulation](https://www.bitwig.com/userguide/latest/modulator/) · [MIDI specifications](https://midi.org/specs)

[Plan index](../README.md) · [Requirements](../docs/Coverage.md)
