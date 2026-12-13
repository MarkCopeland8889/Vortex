# Make sound design controllable

> Draw a sound, hear the result, and see exactly which sources change it. Controls must reveal their unit, range, modulation depth and effective value.

## Wavetable construction

Draw curves or points. Create, reorder, duplicate and interpolate frames in 2D and 3D. Edit harmonic amplitude and phase. Extract cycles, align phase, resynthesize, remove DC, smooth seams and export tagged WAV plus metadata. Use a bounded expression grammar with operation and memory ceilings. Seed procedural stacks, vowels, bells, fractal textures and evolving spectra.

Support three independent warp stages per slot. Stage bend, PWM, sync, PM, FM, AM, ring modulation, folding, distortion, quantization, reduction, filtering, formants, spectral transforms and feedback by actual algorithm. Apply oversampling only where the measured improvement justifies it.

## Modulation

Allocate eight AHDSR envelopes, eight LFOs, four multistage envelopes, four 64-step modulation sequences, four random sources and sixteen macros. Default envelope one controls amplitude. Include drawn curves, tempo-sync, one-shot, loop, probability, ratchets, smoothing, seeded randomness and performance inputs. Keep eight macros visible.

Resolve the base or active automation value, relative trim, macro offsets, then signed modulation within a declared domain. Clamp, smooth and convert to DSP units. Show depth, curve, polarity, secondary amount source and voice or global scope. Compile valid dependency order before publication. Reject cycles unless an explicit stable delayed route is supported.

## Routing and processing

Offer serial, parallel, mid/side, stereo, band splits and direct sub. Prototype state-variable, ladder, comb, formant and resonator models before filling the specified filter list. Three stereo effect buses feed the master. Share verified effect algorithms with the workstation. Account for path latency and allow reordered dry/wet chains.

**S2 proof**  
One gesture controls multiple destinations. Move a macro, automate it and compare a reopened render. A cycle reports its path. Extreme resonance remains finite.

Further reading   [Bitwig modulation](https://www.bitwig.com/userguide/latest/modulator/) · [Oscillator research](https://research.aalto.fi/en/publications/filter-based-oscillator-algorithms-for-virtual-analog-synthesis/)

[Plan index](../README.md) · [Requirements](../docs/Coverage.md)
