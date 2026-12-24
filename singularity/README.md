# Vortex Singularity listening study

This is a private instrument experiment for Windows. The working Vortex 0.4 installation, earlier instruments and projects remain separate. Start the study with build/Singularity/Vortex.exe. Keep listening volume low at first. The default output opens on launch. Files saved here use the study's own format.

[Listen to the ten sounds](../build/Singularity/Listening/Ten%20sounds.wav) or [hear the role comparison phrase](../build/Singularity/Listening/Felt.wav). The [study ledger](../docs/SingularityStudy.md) includes timestamps and coverage.

## The first minute

1. Play the **Felt and Glass** sound. Hold **Z** for C major and add **X** for G major over B. Both chords have the same top G4 at the same velocity. The first G4 has a bell on it. The second G4 has a warm fundamental.
2. Release Z first. Try the reverse order. Turn **Roles off** and repeat. **Shift** holds the notes. **Panic** silences the engine.
3. Press **Record**, play the phrase, then press **Finish**. **Space** plays or stops the take. **Sequencer** shows the written pitches. Select either G4, then choose **Play selected note**. Use Previous and Next for covered notes. You can change the pitch, role, velocity and length. Right-click a value to type the exact number. Press Enter to accept or Escape to dismiss.
4. Change **Transpose** to +4. The written G4s should sound as B4s. Save the study to a new .vsg file. Reopen it and listen again. **Export written MIDI** in Sequencer writes a standard MIDI file with the original notes at 960 ticks per quarter. Overlapping equal notes use separate channels. Preserve the .vsg file for role tags, transposition, sound design and expression. Bounce WAV writes the whole take at 48 kHz, stereo, 24 bit with three seconds for tails.
5. Compare files in the Listening directory. Felt.wav and Reopen.wav are the reference and recalled versions. Running automated tests replaces those fixtures. Save your own sessions under Sessions or another folder you choose.

## Playing

Use A W S E D F T G Y H U J K O L P for chromatic notes. Octave buttons shift the typing keyboard. Z, X, C and V are four fixed chord triggers. They remember independent press numbers through T16. Reset Times in Effects returns them to T1. Try **Glass Elevator** and play the same trigger four times. MIDI input lists available controllers. A connected keyboard plays ordinary notes. The engine accepts per-channel bend, pressure, sustain, sostenuto, wheel and CC74. The recorder captures pitches, velocity, start and held duration including pedals. A recorded take stores its 16 starting macro values and subsequent macro changes, wheel, channel pressure, slide and bend. Clear automation in Sequencer to let the current settings take over. Other knob changes remain live. The take can hold 4,096 control events.

The example is preloaded so you can hear a patch without a controller. A new take replaces the editable take on Finish. Undo restores it. Capture is limited to 2,048 notes and stops after 590 seconds. Back up your own sessions explicitly before closing. The current study has no automatic recovery.

## Building a sound

- **Synth** selects four sources. Use the letter or wave display to select its controls. Select Edit to open that source. Tune is in semitones and Fine is in cents. A slot can feed a filter or go directly to the protected output. Each slot selects a shared envelope. Slots assigned to a specific role respond to tagged chord triggers. All notes responds to a plain keyboard as well.
- **Source editor** opens the selected method. The wavetable has eight frames shared within a patch. Drag across the harmonic bars, change phase, copy a frame, or derive the frame spectra from a recording. Table tools offers five generators, reversal and WAV interchange. Import a mono WAV of 2,048 samples or eight consecutive cycles of that size. This reconstructs the first 32 harmonics of each frame. Export writes eight mono cycles using 24-bit PCM. The additive method has independent partial levels per slot. Switch between frequency and phase modulation. An operator can feed an earlier operator or the output. Each slot also has three sequential waveshapers.
- **Recordings** can be dropped onto a source card or selected with Load audio. Use short mono or stereo files up to 576,000 frames. The importer mixes stereo to mono. Set the root for a pitched sample. For spectral resynthesis, set root on Synth and use Reanalyse at root. Each multisample zone uses one of the four shared recordings and the first matching zone wins. Gaps are silent.
- **Modulation** holds 48 routes in six groups. Choose a source, target and depth. Each LFO can follow tempo or run in Hz. Step holds values, Curve interpolates them. Both start on note attack. The macro strip switches between the first and second eight knobs. Macros need an assigned route to change the sound. Try M1 on Understory.
- **Routing** holds four post-voice filters and effects sends, two centered direct subs and two noises. **Effects** controls a shared spatial rack, master processing and voice limits. Direct sources bypass the rack. Output and sample-peak protection still apply. Watch the per-slot unison limit on costly patches.
- **Morph** in Effects blends four versions of a sound. Fill all four with the current patch, change the filters or levels on Synth or Routing, then store the new version in one corner. Lock sources, filters or effects individually before moving across the pad. Discrete engine choices, pitch and sample identities stay fixed.
- **Arpeggio** in Sequencer makes a C, G/B, Am, F pattern. Choose direction, repeats, swing, gate, rate and step velocity. Print and play replaces the take in one undoable step. It stores ordinary playable notes with Times and role tags, so editing the pattern afterwards never runs it twice.
- **Presets** searches the original studies. Save a .vsg file in Sessions to make it available under My sounds. Choose a file there to apply just the sound to your take. Choose Open to restore the entire file.
- **Build from words** uses a small, local vocabulary. Try "warm wide pad" or "bright short bell". Use "sample" to resynthesize the selected recording. Leave out the instrument to adjust the current patch. Preview the change against your own take before keeping it in one undoable step. This is a rule-based instrument builder. It has no AI provider connection.
- **Copy** stores this sound in the opposite A/B slot. Press A/B to exchange sounds without replacing the take. Undo and Redo keep up to 30 prior edits. Save and Open carry the samples, table, settings and take together. The synthetic examples use no third-party recordings.

## Scope

This is an internal study. It is separate from the DAW and its project files. No plug-in install, model, web service or account is needed. The sound names describe listening targets. None has earned a human acceptance score yet. Paper Choir, Orchestra in Rain and Last Train use synthesized source material. They still need suitable original recordings. Measure device latency separately. The buffer display reports device frames only.

## Rebuild

From the independent project root run `pwsh -NoProfile -File singularity/build.ps1 -Test`. Use the local JUCE checkout and Visual Studio C++ tools already required by Vortex. The tests write their own files to build/Singularity/Listening and do not start an audio device.
