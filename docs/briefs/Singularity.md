# Singularity requirements

> Historical product requirements only. For all decisions and scope follow the current project specification. Legacy implementation references, backup and version claims do not apply.

## 2. Integration with Vortex

Singularity must be developed as a native Vortex instrument.

It must integrate with:

- Vortex's audio processing graph.
- MIDI sequencing engine.
- Virtual keyboard.
- Chord generator.
- Arpeggiator.
- Piano roll.
- Automation engine.
- Track effects chains.
- Mixer and routing system.
- Project serialization.
- Undo and redo.
- Audio rendering.
- MCP server.
- Integrated AI assistant.
- Sound library manager.

Design the synthesis engine independently of the graphical interface and DAW-specific integration layer.

This separation should allow Singularity to eventually be distributed as:

- A native Vortex instrument.
- A standalone synthesizer application.
- A VST3 instrument.
- A CLAP instrument.
- Additional plugin formats where appropriate.

Do not compromise native Vortex integration merely to accommodate future standalone releases.

Preserve compatibility with existing Vortex projects, external VST instruments, and bundled sound libraries.

## 3. Overall synthesizer architecture

Implement the following primary systems:

- Four independent hybrid oscillators.
- Two dedicated sub-oscillators.
- Two noise generators.
- Four primary multimode filters.
- Individual oscillator filtering and processing.
- Eight ADSR/AHDSR envelope generators.
- Eight flexible LFOs.
- Four multistage envelope generators.
- Four modulation step sequencers.
- Four random modulation generators.
- Sixteen assignable macro controls.
- A dynamic modulation matrix.
- Modular audio routing.
- Three primary stereo effects buses plus master processing.
- An internal arpeggiator.
- A polyphonic pattern sequencer.
- A professional wavetable editor.
- A sample and multisample editor.
- An intelligent preset browser.
- A natural-language sound-design system.

Support up to 128 simultaneous MIDI voices as a configurable architectural target, subject to practical CPU and memory limitations.

Provide performance settings that scale the instrument from low-resource operation to high-quality offline rendering.

All major parameters must be accessible to automation and authorized MCP tools.

## 4. Hybrid oscillator architecture

Create four independent primary oscillators:

- Oscillator A.
- Oscillator B.
- Oscillator C.
- Oscillator D.

Each oscillator must independently support switching between the following synthesis engines:

1. Wavetable synthesis.
2. Virtual analog synthesis.
3. Sample synthesis.
4. Multisample synthesis.
5. Granular synthesis.
6. Spectral synthesis.
7. Additive synthesis.
8. Frequency and phase modulation synthesis.

Each engine must have its own appropriate controls and DSP implementation.

Do not simply reuse an identical oscillator algorithm under different labels.

Each oscillator must support appropriate combinations of:

- Enable and disable.
- Level.
- Pan.
- Stereo width.
- Octave tuning.
- Semitone tuning.
- Fine tuning.
- Continuous pitch adjustment.
- Initial phase.
- Phase randomization.
- Phase reset.
- Key tracking.
- Velocity sensitivity.
- Unison.
- Detune.
- Voice blend.
- Stereo spread.
- Oscillator routing.
- Cross-modulation.
- Oscillator synchronization.
- Per-oscillator filtering.
- Modulation assignment.

Make controls contextual. For example, wavetable frame position should not appear as an irrelevant control in basic sample playback mode.

## 5. Wavetable synthesis engine

Implement a high-quality wavetable synthesis engine capable of smoothly morphing between waveform frames.

Support:

- Configurable frame sizes.
- Up to 512 frames per wavetable as an initial target.
- A standard internal frame resolution such as 2,048 samples.
- Band-limited wavetable playback.
- Harmonic mipmaps or equivalent anti-aliasing techniques.
- Smooth interpolation between waveform frames.
- High-quality interpolation between waveform samples.
- Phase-coherent transitions.
- Phase alignment.
- Dynamic wavetable scanning.
- Stereo wavetable handling where practical.
- External wavetable imports.
- Custom wavetable creation.

Research compatibility with common WAV-based wavetable formats and their metadata conventions.

Support interpolation modes such as:

- Discrete frame selection.
- Linear interpolation.
- Smooth interpolation.
- Spectral interpolation.
- Phase-aware interpolation.

Allow wavetable position to be modulated continuously by envelopes, LFOs, velocity, macros, MIDI expression, sequencers, and other modulation sources.

Provide real-time waveform visualization without burdening the audio processing thread.

### Oscillator warp system

Provide three configurable warp stages per main oscillator.

Each stage should have:

- Warp algorithm.
- Warp amount.
- Modulation assignment.
- Enable and disable.
- Appropriate source selection for cross-oscillator processing.

Implement technically meaningful algorithms including:

- Bend positive.
- Bend negative.
- Bidirectional bend.
- Asymmetry.
- Pulse-width modulation.
- Hard synchronization.
- Soft synchronization.
- Phase distortion.
- Phase modulation.
- Frequency modulation.
- Ring modulation.
- Amplitude modulation.
- Wavefolding.
- Waveshaping.
- Rectification.
- Quantization.
- Sample-rate reduction.
- Harmonic emphasis.
- Harmonic attenuation.
- Formant shifting.
- Spectral stretching.
- Spectral compression.
- Oscillator feedback.
- Low-pass processing.
- High-pass processing.

Differentiate true frequency modulation from phase modulation where technically appropriate.

Account for aliasing caused by nonlinear processing and high modulation indices. Use oversampling, band-limiting, or other appropriate techniques.

Do not allow invalid modulation routes to create uncontrolled feedback, numerical instability, or excessive output levels.

## 6. Professional wavetable editor

Create a comprehensive wavetable construction and editing environment.

Support both two-dimensional waveform editing and three-dimensional wavetable visualization.

Users should be able to:

- Draw waveforms manually.
- Edit waveform control points.
- Create frames.
- Duplicate frames.
- Delete frames.
- Reorder frames.
- Morph between frames.
- Generate intermediate frames.
- Edit individual harmonic amplitudes.
- Edit individual harmonic phases.
- Normalize waveforms.
- Remove DC offset.
- Smooth discontinuities.
- Reverse waveforms.
- Apply fades.
- Apply phase alignment.
- Apply waveform transformations.
- Import audio recordings.
- Extract periodic waveforms from audio.
- Convert audio recordings into wavetables.
- Resynthesize audio spectrally.
- Export wavetables.
- Save custom wavetable libraries.

Provide a harmonic spectrum editor with draggable harmonic amplitude and phase values.

Provide a mathematical waveform generator that allows users to generate waveforms using safe, bounded mathematical expressions.

Do not implement unrestricted code execution through mathematical formulas.

### Procedural wavetable generation

Include deterministic generators for:

- Basic analog waveforms.
- Analog drift variations.
- Digital waveforms.
- Harmonic stacks.
- Metallic spectra.
- Vocal formants.
- Organ harmonics.
- Bell-like spectra.
- Evolving harmonic structures.
- Noise-derived waveforms.
- Fractal-inspired textures.
- Inharmonic timbres.
- Percussive shapes.
- Complex morph sequences.

Allow each generator to produce either a single waveform or an entire evolving wavetable.

Include random seeds so results can be reproduced.

### AI-generated wavetables

The AI assistant must be capable of creating original wavetables through structured DSP tools.

For example:

“Generate a wavetable that begins with a warm triangle-like waveform, gradually develops hollow vocal formants, and ends with a bright metallic harmonic spectrum.”

The AI should translate this description into actual harmonic structures, waveform frames, interpolation settings, and transformations.

Do not generate only a textual description or a static waveform image.

## 7. Virtual analog synthesis

Implement dedicated virtual analog oscillators with:

- Sine.
- Triangle.
- Sawtooth.
- Reverse sawtooth.
- Square.
- Adjustable pulse.
- Variable-shape oscillators.
- Analog-style oscillator synchronization.

Provide configurable oscillator drift, pitch instability, phase behavior, and subtle voice-to-voice variations.

Analog imperfections must be controllable rather than permanently applied.

Use high-quality oscillator generation techniques that minimize digital aliasing, such as PolyBLEP, minBLEP, band-limited tables, or other appropriate methods.

Include classic subtractive synthesis workflows capable of producing analog basses, leads, pads, brass, strings, organs, and retro electronic sounds.

## 8. Sample synthesis engine

Implement a powerful sample oscillator.

Support common audio formats appropriate to Vortex's existing audio infrastructure.

Include:

- Sample import.
- Drag-and-drop.
- Waveform visualization.
- Sample start and end.
- Loop start and end.
- Automatic loop-point suggestions.
- Loop crossfading.
- Forward playback.
- Reverse playback.
- Ping-pong playback.
- One-shot playback.
- Gate playback.
- Loop playback.
- Root-note detection where reliable.
- Manual root-note selection.
- Fine tuning.
- Playback speed.
- Independent time stretching and pitch shifting.
- Tempo synchronization.
- Sample slicing.
- Transient detection.
- Slice triggering.
- Sample-offset modulation.
- Stereo processing.
- Sample resampling.

Support loading rendered output from other Singularity oscillators or complete presets as a new sample.

This should enable iterative sound design and resynthesis.

## 9. Multisample synthesis engine

Implement a genuine multisample instrument engine.

Support:

- SFZ import, with documented opcode compatibility.
- Multiple sample zones.
- Keyboard ranges.
- Velocity layers.
- Round-robin sample selection.
- Release samples.
- Key switching.
- Sample crossfades.
- Voice groups.
- Choke groups.
- Loop points.
- Articulations.
- Per-zone tuning.
- Per-zone gain and pan.
- Sample streaming where appropriate.

Build an interactive keyboard mapping editor where users can assign samples across notes and velocity ranges.

Integrate with Vortex's existing sample libraries and orchestral instruments.

Allow musicians to combine realistic sampled instruments with synthesized layers.

Example:

Oscillator A plays a sampled piano, Oscillator B adds a granular atmosphere, Oscillator C contributes a soft wavetable pad, and Oscillator D introduces subtle FM harmonics.

## 10. Granular synthesis engine

Implement a full polyphonic granular synthesis engine.

Allow an audio recording or rendered waveform to be divided into individual grains that can be rearranged and layered in real time.

Include:

- Grain size.
- Grain density.
- Grain position.
- Position randomization.
- Scan speed.
- Grain pitch.
- Pitch randomization.
- Grain direction.
- Reverse probability.
- Grain pan.
- Stereo spread.
- Grain amplitude.
- Grain overlap.
- Grain window selection.
- Freeze.
- Grain synchronization.
- Tempo synchronization.
- Grain spray.
- Grain sequencing.
- Per-grain modulation.

Provide window functions such as Hann, triangle, Gaussian, and other appropriate shapes.

Implement bounded grain scheduling and predictable resource management.

Provide a graphical display showing active grains across the sample waveform.

Support atmospheric textures, cinematic soundscapes, vocal manipulation, rhythmic textures, stretched samples, and evolving pads.

## 11. Spectral synthesis engine

Implement spectral resynthesis using appropriate time-frequency analysis techniques.

Research FFT-based processing, short-time Fourier transforms, phase vocoders, sinusoidal modeling, and overlap-add reconstruction.

Support:

- Spectral analysis of imported audio.
- Independent pitch and time manipulation.
- Spectral freezing.
- Spectral morphing.
- Frequency-bin manipulation.
- Harmonic isolation.
- Spectral blur.
- Spectral sharpening.
- Harmonic stretching.
- Formant manipulation.
- Spectral filtering.
- Spectral randomization.
- Spectral decay.
- Spectral feedback.
- Frequency shifting.
- Spectral compression and expansion.

Provide interactive spectrogram visualization.

Allow users to transform recorded sounds into sustained tonal and atmospheric instruments.

Account for analysis latency, transient handling, phase coherence, and reconstruction artifacts.

Expensive analysis operations must occur outside the real-time audio thread.

## 12. Additive synthesis engine

Implement an additive synthesis engine capable of constructing sounds from individually controlled partials.

Support up to 256 partials per generator as an initial high-quality target, with adaptive processing limits.

Provide controls for:

- Harmonic amplitude.
- Harmonic phase.
- Harmonic frequency.
- Inharmonicity.
- Spectral tilt.
- Harmonic decay.
- Odd harmonics.
- Even harmonics.
- Harmonic groups.
- Frequency-dependent modulation.
- Harmonic randomization.
- Spectral envelopes.
- Harmonic morphing.
- Partial detuning.
- Stereo positioning.

Provide an interactive harmonic editor and procedural harmonic generators.

Use appropriate optimized synthesis or resynthesis techniques to avoid excessive CPU consumption.

Support organs, bells, metallic textures, experimental timbres, evolving harmonics, and acoustic-inspired sounds.

## 13. FM and phase modulation synthesis

Implement a dedicated multi-operator synthesis engine.

Support up to six operators within each oscillator configured for FM/PM mode, subject to CPU limits.

Each operator should provide:

- Frequency ratio.
- Fixed-frequency mode.
- Fine tuning.
- Output level.
- Waveform selection.
- Phase.
- Envelope.
- Feedback amount.
- Modulation routing.

Include standard FM algorithms and a customizable operator routing graph.

Support carrier operators, modulator operators, parallel carriers, feedback, and multi-stage modulation.

Allow advanced users to design custom algorithms.

Provide a simplified interface for users who are unfamiliar with FM synthesis.

Support electric pianos, bells, mallets, metallic leads, digital basses, complex percussion, and aggressive electronic timbres.

Implement appropriate handling of feedback stability, anti-aliasing, and modulation ranges.

## 14. Sub-oscillators

Implement two independent sub-oscillators.

Support:

- Sine.
- Triangle.
- Square.
- Sawtooth.
- Adjustable pulse.
- Octave offset.
- Semitone tuning.
- Level.
- Phase.
- Phase reset.
- Mono processing.
- Stereo routing.
- Direct output.
- Filter routing.
- Effects routing.

Allow sub-oscillators to bypass distortion, stereo widening, and other effects when desired.

Enable users to create a stable mono low-frequency foundation while heavily processing the primary oscillators.

## 15. Noise generators

Implement two independent noise generators.

Provide built-in noise types:

- White noise.
- Pink noise.
- Brown noise.
- Blue noise.
- Violet noise.
- Filtered noise.
- Digital noise.
- Impulse noise.

Also support sample-based noise sources, including atmospheric recordings, mechanical textures, breath sounds, vinyl textures, and environmental sounds where legally distributable.

Include controls for:

- Level.
- Pan.
- Stereo width.
- Pitch where applicable.
- Sample start.
- One-shot mode.
- Loop mode.
- Key tracking.
- Filtering.
- Randomization.
- Envelope assignment.

## 16. Voice engine and unison

Develop a sophisticated polyphonic voice manager.

Support:

- Polyphonic mode.
- Monophonic mode.
- Legato.
- Retrigger modes.
- Note-priority selection.
- Portamento.
- Constant-time glide.
- Constant-rate glide.
- Voice stealing.
- Sustain pedal.
- Sostenuto where practical.
- Pitch bend.
- Mod wheel.
- Channel aftertouch.
- Polyphonic aftertouch.
- MIDI Polyphonic Expression.
- Microtuning.
- Per-note expression.

Support up to 16 unison voices per primary oscillator, subject to resource limits.

Include:

- Unison detune.
- Unison blend.
- Stereo spread.
- Phase spread.
- Pitch distribution.
- Voice stacking.
- Chord-based unison.
- Octave stacking.
- Per-unison-voice variation.
- Wavetable position variation.
- Warp amount variation.

Do not naively allocate the maximum possible number of oscillators and grains for every MIDI note.

Implement efficient voice allocation, adaptive quality modes, configurable resource budgets, and graceful voice stealing.

Preserve musical behavior under high CPU load.

## 17. Multimode filter system

Implement four independently routable primary filters.

Each filter should support appropriate combinations of:

- Cutoff frequency.
- Resonance.
- Drive.
- Input gain.
- Output gain.
- Key tracking.
- Filter mix.
- Stereo spread.
- Envelope amount.
- Modulation assignment.

Include filter models such as:

### Traditional filters

- 6 dB/octave low-pass.
- 12 dB/octave low-pass.
- 24 dB/octave low-pass.
- 48 dB/octave low-pass.
- High-pass variants.
- Band-pass.
- Band-stop.
- Notch.
- All-pass.

### Analog-inspired filters

- Transistor ladder.
- Diode ladder.
- State-variable.
- OTA-inspired.
- Sallen-Key-inspired.
- Multimode resonant filters.

### Creative filters

- Comb positive.
- Comb negative.
- Formant.
- Vowel.
- Resonator.
- Phaser-style filter.
- Diffusion filter.
- Morphing filter.
- Parallel frequency-band filters.

Support self-oscillation where appropriate, with stable nonlinear processing and safe output limits.

Provide a graphical frequency-response display that accurately reflects the selected filter model and parameter values where a static response is meaningful.

Support serial, parallel, split, and blended filter routing.

## 18. Envelope generators

Implement eight standard envelope generators.

Envelope 1 should control overall voice amplitude by default.

Other envelopes should be freely assignable.

Support:

- Delay.
- Attack.
- Hold.
- Decay.
- Sustain.
- Release.
- Adjustable attack curves.
- Adjustable decay curves.
- Adjustable release curves.
- Velocity modulation.
- Retrigger behavior.
- Looping.
- Tempo synchronization.
- Bipolar modulation where applicable.

Provide a graphical editor with draggable control points.

Support both precise numeric entry and visual editing.

Envelope times should cover very short percussive sounds through extended cinematic textures.

Do not introduce clicks or discontinuities when envelopes are retriggered or modified during playback.

## 19. Low-frequency oscillators

Implement eight highly configurable LFOs.

Each LFO should support:

- Sine.
- Triangle.
- Sawtooth.
- Reverse sawtooth.
- Square.
- Pulse.
- Random.
- Sample and hold.
- Smooth random.
- Custom user-drawn curves.

Include:

- Rate.
- Phase.
- Depth.
- Delay.
- Fade-in.
- Smoothing.
- Unipolar mode.
- Bipolar mode.
- Tempo synchronization.
- Free-running mode.
- Note retrigger.
- Global synchronization.
- One-shot envelope mode.
- Loop mode.

Allow rates from extremely slow modulation through audio-rate modulation where the destination and engine support it.

Provide a graphical curve editor with:

- Draggable points.
- Bezier or equivalent curves.
- Grid snapping.
- Curve tension.
- Copy and paste.
- Shape presets.
- Transformations.
- Horizontal and vertical reversal.
- Randomization.
- Segment duplication.

Allow LFOs to modulate other LFOs and modulation depths using well-defined dependency rules.

## 20. Multistage envelopes and modulation sequencers

Implement four multistage envelope generators.

Allow users to construct complex modulation curves containing multiple points and stages.

Support:

- Variable point count.
- Per-segment duration.
- Per-segment curves.
- Sustain points.
- Loop regions.
- Release regions.
- Tempo synchronization.
- Note retrigger.
- Free-running operation.

Implement four modulation step sequencers.

Each sequencer should support:

- Up to 64 steps.
- Per-step values.
- Variable step lengths.
- Probability.
- Randomization.
- Ratcheting.
- Swing.
- Direction.
- Interpolation.
- Looping.
- Tempo synchronization.

Use these sequencers to modulate any compatible synthesizer parameter, not merely pitch.

## 21. Random modulation generators

Implement four random modulation generators.

Include:

- Sample and hold.
- Smooth random.
- Random walk.
- Per-note random values.
- Per-voice random values.
- Triggered randomness.
- Tempo-synchronized randomness.
- Seeded deterministic randomness.

Provide range, distribution, rate, smoothing, and probability controls where appropriate.

Ensure users can reproduce randomized presets and renders when deterministic mode is enabled.

## 22. Universal modulation matrix

Develop a powerful modulation architecture that supports routing any compatible modulation source to any exposed destination.

Modulation sources should include:

- Envelopes.
- LFOs.
- Multistage envelopes.
- Step sequencers.
- Random generators.
- Velocity.
- Note pitch.
- Note age.
- Key tracking.
- Pitch bend.
- Mod wheel.
- Aftertouch.
- MPE expression.
- Macros.
- External MIDI CC.
- Audio envelope followers.
- Host automation.
- Other approved internal control signals.

Each modulation route should provide:

- Source.
- Destination.
- Amount.
- Polarity.
- Curve.
- Smoothing.
- Enable and disable.
- Optional secondary source.
- Modulation depth scaling.
- Per-voice or global scope.

Allow multiple sources to modulate the same destination.

Support modulation of modulation amounts.

Provide drag-and-drop modulation assignment directly onto knobs, sliders, and compatible graphical controls.

Display modulation ranges around destination controls.

Allow the user to inspect all sources affecting a parameter.

Implement a searchable modulation matrix.

Use stable parameter identifiers and clear unit definitions.

Define how base values, automation, macros, and modulation are combined.

Prevent accidental graph cycles. Any intentionally supported feedback must have explicitly defined delay and stability behavior.

Support audio-rate modulation only where the DSP architecture can process it correctly.

## 23. Macro controls

Provide sixteen user-assignable macros.

Display the first eight macros prominently in the main synthesizer interface, with access to the remaining macros through an expanded panel.

Each macro may control multiple parameters.

Allow independent range and response curves for every assigned destination.

Support renaming, color assignment, automation, MIDI learning, and MCP control.

Factory presets should use descriptive macro names, such as:

- Brightness.
- Warmth.
- Movement.
- Texture.
- Space.
- Width.
- Impact.
- Aggression.
- Darkness.
- Air.
- Evolution.
- Character.
- Rhythm.
- Distortion.
- Depth.
- Intensity.

Macros should produce meaningful, musically useful changes throughout their ranges.

Avoid macro assignments that cause sudden clipping or unexpectedly silence a preset.

## 24. Modular audio routing

Create a graphical audio routing environment.

Allow routing of oscillators, sub-oscillators, noise generators, filters, and effects buses.

Support:

- Serial routing.
- Parallel routing.
- Split routing.
- Frequency-band splitting.
- Mid/side splitting.
- Left/right splitting.
- Dry/wet blending.
- Direct output routing.
- Pre-filter effects where compatible.
- Post-filter effects.
- Per-voice processing.
- Global processing.
- Effects sends and returns.

Provide four primary filters, three stereo effects buses, and a master output processing chain.

Include clear distinction between per-voice and post-mix processing.

Example signal configurations:

- Oscillator A and B through Filter 1, then saturation.
- Oscillator C through Filter 2, then granular delay and reverb.
- Oscillator D through Filter 3, then compression.
- Sub-oscillator directly to the master output.
- Combined signal through Filter 4 and master effects.

Provide gain controls at appropriate routing stages.

Implement latency compensation where required.

Compile and validate routing graphs outside the audio callback.

## 25. Professional internal effects rack

Build an extensive reorderable internal effects system.

Users should be able to add multiple instances of appropriate effects and arrange them across the available effects buses.

### Distortion and saturation

- Tube saturation.
- Tape saturation.
- Soft clipping.
- Hard clipping.
- Diode-inspired distortion.
- Wavefolding.
- Bitcrushing.
- Sample-rate reduction.
- Asymmetric distortion.
- Custom waveshaping.
- Multiband distortion.

### Dynamics

- Compressor.
- Multiband compressor.
- Limiter.
- Expander.
- Noise gate.
- Transient shaper.
- Upward and downward compression.

### Equalization and filtering

- Parametric EQ.
- Graphic EQ.
- Dynamic EQ.
- Tilt EQ.
- High-pass and low-pass filters.
- Resonant filters.
- Comb filtering.

### Spatial processing

- Algorithmic reverb.
- Hall reverb.
- Plate reverb.
- Room reverb.
- Spring-inspired reverb.
- Shimmer reverb.
- Convolution reverb.
- Freeze reverb.
- Reverse-inspired reverb effects.

### Delay

- Stereo delay.
- Ping-pong delay.
- Tape delay.
- Multitap delay.
- Diffusion delay.
- Modulated delay.
- Reverse delay.
- Granular delay.

### Modulation

- Chorus.
- Ensemble.
- Flanger.
- Phaser.
- Tremolo.
- Vibrato.
- Rotary speaker simulation.
- Auto-pan.

### Creative processing

- Frequency shifter.
- Pitch shifter.
- Ring modulator.
- Resonator.
- Spectral freeze.
- Granular processor.
- Vocoder where appropriate.

### Utility

- Gain.
- Stereo width.
- Mid/side processing.
- Mono bass.
- Stereo balance.
- Phase inversion.
- DC filtering.

All effects must expose appropriate parameters to the modulation matrix, host automation, preset system, and MCP server.

Implement dry/wet controls, bypass, and smooth transitions.

Do not implement duplicate effect names backed by identical placeholder algorithms.

## 26. Arpeggiator

Implement a dedicated synthesizer arpeggiator that can operate independently or synchronize with Vortex.

Support:

- Up.
- Down.
- Up/down.
- Down/up.
- Random.
- As played.
- Chord.
- Custom patterns.
- Octave range.
- Gate.
- Swing.
- Ratcheting.
- Probability.
- Accent.
- Velocity.
- Latch.
- Retrigger.
- Pattern rotation.

Support note subdivisions from whole notes through 1/128 notes, including appropriate dotted and triplet divisions.

Expose generated MIDI events to Vortex when requested.

Prevent accidental double arpeggiation when Vortex's global instrument arpeggiator is also enabled.

## 27. Polyphonic pattern sequencer

Create an internal pattern sequencing environment.

Support:

- Multiple pattern slots.
- Up to 64 steps per pattern.
- Variable pattern length.
- Polyphonic notes.
- Chords.
- Velocity.
- Note duration.
- Probability.
- Pitch offsets.
- Per-step modulation.
- Ratcheting.
- Swing.
- Pattern chaining.
- Transposition.
- Scale-aware note entry.
- MIDI import and export.

Allow patterns to be dragged directly into Vortex's arrangement timeline as editable MIDI clips.

Ensure standalone patterns can synchronize accurately with host tempo and transport.

## 28. User interface architecture

Build a visually sophisticated, original, professional interface.

Use seven main pages:

1. Synth.
2. Wavetable Editor.
3. Modulation.
4. Routing.
5. Effects.
6. Sequencer.
7. Presets.

### Main synthesizer page

The header should contain:

- Instrument name.
- Preset selection.
- Previous and next preset.
- Save preset.
- Undo and redo.
- Compare variations.
- AI Sound Design button.
- CPU usage.
- Master output meter.

The primary oscillator area should contain four equally important oscillator modules.

Each oscillator module should display:

- Synthesis engine selector.
- Active source name.
- Engine-specific graphical visualization.
- Pitch controls.
- Unison controls.
- Warp controls where applicable.
- Level.
- Pan.
- Modulation assignments.

Provide expandable advanced controls without overwhelming the primary page.

Below the oscillator area, provide the sub-oscillators, noise generators, filters, macro controls, envelopes, LFOs, and keyboard.

Support scalable and resizable interfaces.

### Interaction requirements

- Smooth knob movement.
- Precise numerical entry.
- Double-click to reset parameters.
- Right-click context menus.
- MIDI learn.
- Create Vortex automation.
- Assign modulation.
- Remove modulation.
- Copy and paste modules.
- Initialize modules.
- Randomize selected modules.
- Lock selected parameters.
- Helpful tooltips.
- Keyboard accessibility.
- High-DPI support.

Keep audio processing independent of graphical rendering.

Do not update large graphical representations directly from the audio callback.

## 29. Preset system

Develop a versioned, structured, portable preset format.

A preset must contain all information needed to reconstruct the sound, including:

- Preset identifier.
- Preset name.
- Author.
- Category.
- Subcategory.
- Tags.
- Description.
- Creation date.
- Engine version.
- Preset schema version.
- Active oscillators.
- Synthesis engine settings.
- Referenced wavetables.
- Referenced samples.
- Filter settings.
- Envelopes.
- LFOs.
- Modulation routes.
- Effects.
- Audio routing.
- Macros.
- Voice settings.
- Arpeggiator settings.
- Sequencer settings.
- Random seeds.
- Optional AI generation prompt.
- Asset provenance and licensing metadata.

Use a structured serialization format with schema validation.

Store large assets separately or inside a portable preset package where appropriate.

Support:

- Save.
- Save as.
- Rename.
- Duplicate.
- Import.
- Export.
- Favorites.
- Ratings.
- Search.
- Tags.
- Collections.
- Recently used presets.
- Factory presets.
- User presets.
- AI-generated presets.
- Preset variations.
- Preset comparison.
- Undo and redo.

Allow users to lock selected parameters or modules when switching presets or generating variations.

Do not allow malformed preset files to trigger crashes, excessive memory allocation, arbitrary code execution, or unsafe asset loading.

Implement forward-compatible migration for older preset versions.

## 30. Factory preset library

Create a target of at least 1,000 original, professionally designed factory presets.

The target distribution is:

- 140 bass presets.
- 120 lead presets.
- 120 pad presets.
- 100 pluck presets.
- 80 keyboard presets.
- 60 brass and string presets.
- 80 cinematic presets.
- 80 atmospheric and ambient presets.
- 60 arpeggio presets.
- 60 rhythmic and sequenced presets.
- 40 percussion presets.
- 60 sound effect presets.

These presets must represent genuinely distinct sounds.

Do not create hundreds of presets that are merely renamed duplicates or trivial parameter variations.

Include genre classifications such as:

- Cinematic.
- Orchestral hybrid.
- Ambient.
- Worship.
- EDM.
- Trance.
- House.
- Techno.
- Dubstep.
- Drum and bass.
- Trap.
- Hip-hop.
- Pop.
- R&B.
- Synthwave.
- Industrial.
- Experimental.
- Lo-fi.
- Jazz fusion.

Every factory preset should have:

- An original name.
- A meaningful sound-design description.
- Appropriate category and tags.
- Useful assigned macros.
- Balanced gain staging.
- A playable note range.
- A reasonable performance cost.
- A preview recording.
- A reproducible parameter configuration.

Create an initial professionally curated library of 100 presets before expanding toward the full 1,000-preset target.

Prioritize quality over quantity.

## 31. AI sound-design engine

Implement a native AI-powered sound designer accessible from within Singularity.

The AI must be able to generate real synthesizer presets from natural-language descriptions.

Example request:

“Create an enormous cinematic pad that sounds like an orchestra ascending into heaven, with warm analog harmonics, shimmering high frequencies, slowly evolving movement, and a massive but controlled reverb.”

The AI must translate that request into an actual playable synthesizer configuration.

It should determine:

- Appropriate synthesis methods.
- Oscillator waveforms and sources.
- Harmonic content.
- Pitch relationships.
- Unison settings.
- Filter models and settings.
- Envelope timing.
- LFO shapes and rates.
- Modulation routes.
- Effects processing.
- Audio routing.
- Macro assignments.
- Appropriate voice settings.

Provide a conversational sound-design workflow.

Example:

User: “Make this sound darker.”

AI: Adjusts the existing filter, oscillator spectrum, modulation, and effects while preserving the primary character.

User: “Make the attack slower and add more movement.”

AI: Changes appropriate envelope and modulation settings.

User: “Keep the bass mono, but make everything above it much wider.”

AI: Separates the sub-frequency signal from upper-frequency processing and adjusts stereo routing.

The AI should modify only the necessary parameters unless the user requests a complete redesign.

## 32. AI preset-generation system prompt

Use the following as the foundation for the AI sound designer's operating instructions:

You are an expert synthesizer programmer, sound designer, audio engineer, and musician operating Vortex Singularity.

Your task is to translate natural-language descriptions into musically useful, technically valid, fully editable synthesizer presets.

You have access to the actual synthesis engines, parameter schemas, available assets, audio routing tools, modulation tools, and rendering tools.

Before generating a preset:

1. Determine the intended instrument category.
2. Interpret the desired timbre, harmonic structure, emotional character, movement, articulation, stereo image, and musical context.
3. Choose the most appropriate synthesis engines.
4. Inspect available wavetables, samples, filters, and effects.
5. Determine oscillator tuning, phase behavior, and voicing.
6. Construct the amplitude and filter envelopes.
7. Add appropriate modulation.
8. Design the effects chain.
9. Assign useful performance macros.
10. Validate all settings against the actual engine schema.
11. Render representative audio previews.
12. Analyze output levels, clipping, frequency balance, dynamics, and audible artifacts.
13. Revise the preset where necessary.

Do not invent parameter identifiers, unsupported oscillator modes, nonexistent assets, or effects that are not available.

Do not produce descriptive text instead of an actual preset.

Do not enable unnecessary oscillators or effects merely to make a preset appear sophisticated.

Respect the user's requested CPU constraints.

When modifying an existing preset, preserve all unrelated settings and respect locked parameters.

Produce original sounds. Do not copy proprietary preset files or claim exact replication of sounds that have not been verified.

Save the resulting preset with meaningful metadata and an original name.

Provide a concise explanation of the synthesis techniques used, available macro controls, and intended musical application.

## 33. AI preset generation pipeline

Implement the following pipeline:

Natural-language request → Intent analysis → Sound-design plan → Parameter generation → Schema validation → DSP rendering → Audio analysis → Iterative refinement → Preset creation → User audition.

The AI should not write arbitrary executable code into the synthesizer.

Instead, the AI should use structured, validated operations.

Develop a typed representation for sound-design intent, including:

- Instrument type.
- Desired brightness.
- Desired warmth.
- Harmonic complexity.
- Attack character.
- Sustain behavior.
- Release behavior.
- Motion.
- Stereo width.
- Texture.
- Distortion.
- Spatial depth.
- Rhythmic characteristics.
- Genre.
- Musical use.
- Performance constraints.

Provide deterministic preset generation when a seed is supplied.

Support:

- Generate from prompt.
- Modify existing preset.
- Generate variations.
- Morph between compatible presets.
- Generate complementary sounds.
- Generate a complete preset collection.
- Randomize within musical constraints.
- Generate wavetables.
- Generate modulation curves.
- Generate effects chains.
- Match the general character of a reference audio recording.

Reference-audio analysis should estimate properties such as harmonic content, attack, decay, spectral movement, stereo characteristics, pitch stability, and spatial processing.

Do not claim perfect reconstruction of arbitrary recordings.

## 34. AI integration with the active Vortex project

When authorized by the user, the sound designer should be able to inspect:

- Project key.
- Project tempo.
- Time signature.
- Existing instruments.
- MIDI arrangement.
- Track roles.
- Existing synth presets.
- Relevant audio analysis.
- Mix levels.
- Available sound libraries.

This information should influence preset generation when appropriate.

Example:

“Create a warm bass sound that fits underneath the piano and strings in this project without competing with the kick.”

The AI should inspect the relevant arrangement and audio characteristics before selecting appropriate synthesis parameters.

It should not unnecessarily hard-code a preset to a single project key.

Provide the ability to generate context-independent presets as well.

Support requests such as:

- Design a complementary lead for this pad.
- Make a bass that fits this drum groove.
- Create an atmosphere matching the emotional character of this arrangement.
- Generate a cohesive collection of instruments for this project.
- Make this preset easier to mix.
- Automate the movement macro over the next eight bars.

## 35. MCP synthesizer tools

Extend the Vortex MCP server with comprehensive Singularity-specific tools.

### Discovery and inspection

- get_synth_capabilities
- get_parameter_schema
- get_synth_state
- list_synthesis_engines
- list_available_wavetables
- list_available_samples
- list_filter_models
- list_effect_models
- search_presets
- get_preset_details

### Oscillator tools

- configure_oscillator
- set_oscillator_engine
- load_wavetable
- load_sample
- configure_unison
- configure_warp
- configure_granular_engine
- configure_spectral_engine
- configure_additive_engine
- configure_fm_algorithm

### Modulation tools

- configure_envelope
- configure_lfo
- create_modulation_route
- update_modulation_route
- remove_modulation_route
- create_modulation_curve
- configure_macro
- assign_macro_destination
- configure_step_sequencer

### Processing tools

- configure_filter
- add_synth_effect
- configure_synth_effect
- reorder_synth_effects
- configure_audio_routing
- set_synth_parameter
- set_multiple_parameters

### Wavetable tools

- create_wavetable
- generate_harmonic_frames
- import_wavetable
- transform_wavetable
- morph_wavetables
- convert_sample_to_wavetable

### Preset tools

- create_preset
- validate_preset
- load_preset
- save_preset
- duplicate_preset
- generate_preset_variation
- compare_presets
- export_preset

### Audio evaluation tools

- render_note_preview
- render_chord_preview
- render_midi_preview
- analyze_rendered_audio
- measure_peak_level
- measure_spectral_balance
- detect_clipping
- estimate_cpu_cost

These are conceptual tool names. Establish the final tool contracts based on the actual synthesizer architecture.

Support batch operations and transactional modifications.

Validate all requests before they reach the audio engine.

The AI should be able to make complex sound-design changes without issuing hundreds of individual tool calls.

Integrate undo, permission controls, action logging, and safe resource limits.

## 36. AI preset quality evaluation

Develop an automated preset-rendering and validation system.

For each generated preset, render representative:

- Low notes.
- Middle-register notes.
- High notes.
- Short notes.
- Sustained notes.
- Chords where musically appropriate.
- Velocity variations.
- Macro extremes.
- Pitch bend and modulation wheel behavior where assigned.

Analyze:

- Peak amplitude.
- RMS level.
- Frequency distribution.
- DC offset.
- Silence.
- Clipping.
- Non-finite samples.
- Unexpected discontinuities.
- Excessive aliasing.
- Excessive low-frequency energy.
- Stereo balance.
- Phase cancellation.
- Mono compatibility.
- Release behavior.
- CPU cost.

Use measurable audio features to identify problems and assist iterative refinement.

Do not assume that an audio analysis score alone determines artistic quality.

Where the AI provider supports actual audio understanding, investigate sending appropriately sized preview recordings with user authorization.

Otherwise, rely on DSP analysis, structured observations, and human audition rather than claiming the model has listened to audio that it cannot actually hear.

## 37. Real-time performance requirements

Use professional real-time audio engineering practices.

The audio processing callback must avoid:

- Disk access.
- Network access.
- Blocking locks.
- Unbounded computation.
- Uncontrolled memory allocation.
- Graph reconstruction.
- Large asset decoding.
- Expensive graphical processing.

Perform asset loading, spectral analysis, wavetable generation, and graph compilation on appropriate worker threads.

Use safe state transfer between threads.

Implement:

- SIMD optimization where appropriate.
- Voice pooling.
- Grain pooling.
- Shared immutable assets.
- Efficient interpolation.
- Sample caching.
- Adaptive processing quality.
- Denormal prevention.
- Parameter smoothing.
- Efficient modulation evaluation.
- Safe buffer management.
- Sample-accurate event processing where applicable.

Provide multiple quality modes:

- Eco.
- Standard.
- High.
- Ultra.
- Offline rendering.

Support appropriate oversampling options, such as 2x, 4x, and 8x, for processing stages that benefit from them.

Avoid oversampling the entire synthesizer unnecessarily.

Benchmark CPU usage against defined reference hardware, buffer sizes, sample rates, preset types, and voice counts.

Never report unsupported performance claims.

## 38. Stability and regression prevention

Singularity must never freeze the Vortex user interface while loading an instrument, wavetable, or sample.

Specifically investigate and prevent:

- Audio-thread deadlocks.
- UI-thread deadlocks.
- Unsafe asynchronous callbacks.
- Use-after-free errors.
- Invalid plugin or instrument lifetimes.
- Recursive graph updates.
- Asset-loading races.
- Voice allocation failures.
- Invalid audio buffers.
- Sample import crashes.
- Memory leaks.
- Stuck notes.
- Infinite modulation feedback.
- Unbounded grain generation.
- Corrupted preset files.

Create automated tests for repeatedly creating and deleting instruments, loading samples, changing synthesis modes, switching presets, and opening or closing editor windows during playback.

Use sanitizers, profilers, crash dumps, and diagnostic logging where supported.

Treat hangs, crashes, corrupted projects, and severe audio instability as release blockers.

## 39. Implementation roadmap

### Phase 1 — Foundation

Establish DSP architecture, parameter registry, voice manager, preset schema, and integration with Vortex.

Implement a basic oscillator, amplitude envelope, MIDI input, audio output, and a complete end-to-end rendering test.

### Phase 2 — Core wavetable synthesizer

Implement wavetable playback, four oscillator slots, virtual analog modes, unison, basic warp algorithms, filters, and envelopes.

Produce an initial usable synthesizer.

### Phase 3 — Modulation and routing

Implement LFOs, multistage envelopes, modulation matrix, macros, and flexible signal routing.

### Phase 4 — Wavetable construction

Implement the complete wavetable editor, harmonic editor, procedural generation, audio import, and wavetable resynthesis.

### Phase 5 — Additional synthesis engines

Implement sample, multisample, granular, additive, FM/PM, and spectral synthesis.

Develop and verify each engine independently before integrating it into the hybrid oscillator framework.

### Phase 6 — Effects and sequencing

Implement the internal effects library, effects buses, arpeggiator, and pattern sequencer.

### Phase 7 — AI sound design

Implement the typed parameter interface, MCP tools, preset-generation pipeline, audio evaluation, and conversational refinement.

### Phase 8 — Factory content

Generate original wavetables, legally distributable sample content, and the factory preset library.

### Phase 9 — Optimization and release

Perform extensive audio-quality testing, CPU optimization, stability testing, usability improvements, preset verification, and Vortex integration testing.

Investigate standalone and VST3 distribution after the native instrument is stable.
