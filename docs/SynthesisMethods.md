# Eight distinct sound engines

> Each of the four oscillator slots can choose any engine. A change of method must produce a genuine change in the signal path.

**Wavetable.** Start at 2,048 samples per frame with up to 512 frames. Prepare band-limited mip levels, phase alignment and sample interpolation off-thread. Test discrete, linear, smooth, spectral and phase-aware movement on sustained notes.

**Virtual analog.** Build sine, triangle, ramp in both directions, square, variable pulse and shape families. Compare discontinuity correction and tables. Measure high-note aliasing with sync, controllable drift and changing pulse width.

**Sample.** Use the workstation's source editor for slicing, root detection, reverse, ping-pong, independent stretch and pitch, crossfaded loops and resampling a second oscillator.

**Multisample.** Add keyboard and velocity mapping, overlapping zones, release samples, round robin, articulation switches and disk streaming. Keep all unrecognized import opcodes in a report.

**Granular.** Bound grain count and density. Let users freeze the cursor and vary scan, pitch, spray, direction, timing, pan and window. Show grain activity from snapshots. Validate seeded playback under overload.

**Spectral.** Analyze on workers. Use windowed transforms, phase-aware reconstruction and overlap-add. Verify unity reconstruction before freeze, bin edits, blur, formant, stretching or feedback. Report transient smear and delay.

**Additive.** Up to 256 active partials per generator where affordable. Expose frequency, amplitude, phase, group envelopes, stereo and inharmonicity. Exclude out-of-band partials and benchmark dense chords.

**FM and phase modulation.** Up to six operators per slot. Implement true frequency deviation and phase offset separately. Support fixed or ratio tuning, per-operator envelopes, multiple carriers, modulation graphs and bounded delayed feedback.

**S3 proof**  
Render the same note through each method, test pathological settings and inspect the expected spectra. Save a layered instrument using four different methods and reopen sample-exactly in deterministic mode.

Further reading   [Oscillator research](https://research.aalto.fi/en/publications/filter-based-oscillator-algorithms-for-virtual-analog-synthesis/) · [sfizz](https://github.com/sfztools/sfizz) · [Signalsmith Stretch](https://signalsmith-audio.co.uk/code/stretch/)

[Plan index](../README.md) · [Requirements](../docs/Coverage.md)
