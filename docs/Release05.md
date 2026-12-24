# Vortex 0.5.0

This personal Windows preview adds Singularity to the workstation, introduces two VORTEX inserts, revises Arp and adds two Legato modes. Read [Start here](../START-HERE.md) for the controls and [Verification](Verification.md) for the test record.

## Open a song from 0.4

Keep the two directories side by side. The default pairing is out/Vortex-0.4.0 and out/Vortex-0.5.0. Refresh on the home screen combines the current list with the earlier Projects and Recovery folders and the paths in the earlier Recent.txt. The list shows a 0.4 label, newest files first. Search and page controls cover the combined list. Both project roots and one level of song folders are checked. Open song handles other locations. Reopening a manually selected format-3 file uses the same upgrade path.

Opening an earlier session creates an unsaved copy with a new ID. Use Ctrl+S to give it a 0.5 destination. Keep the original folder available until you have saved, closed and checked the new copy. The previous program cannot read a format-4 file. The application refuses to save a song over the protected source, earlier data directory, earlier Recent entries or an existing file with an incompatible version. Recovery and autosave paths use the new identity. The program can read the previous build's registered plug-in descriptions and performance presets. It does not install or move any VST3. Repair plug-ins handles missing instruments. Safe mode and bypass remain available.

Existing Granite key assignments, tap, trim and release continue to sound through the earlier detector. To adjust one, use the receiving track's Inserts panel and look for 0.4 Duck. To replace it, turn it off, insert VORTEX Dynamics and select a key. The main Granite limiter remains independent.

## Playing and arranging

In a MIDI region, Legato changes selected notes or all notes when nothing is selected. Same pitch finds the next later onset in each row. Any pitch ends all notes of a chord on the next later attack in any row. Simultaneous starts never shorten each other. A note without a later destination keeps its length. Unselected notes can act as destinations. Undo restores the edit.

With Chords off, press any pitches with Arp on. A 20 ms collection interval precedes the first hit. Further notes from that input join the running pattern without restarting the beat. Ascending and descending modes continue from the last pitch. The order editor addresses sorted positions. Missing positions are skipped and held notes absent from a manual order follow it. Up to 128 different manual pitches fit in one run. Explicit order editing and generated chord definitions keep their 16-position design. Individual chord triggers retain their own Times and can play independent lines.

## VORTEX Singularity

Choose the first entry in Add track. Click the instrument button to design the sound. The two macro banks cover M1 through M16. To automate them, choose the Singularity section in the track's automation picker. Map a macro to a destination in the synth before drawing a lane. A read-enabled lane takes precedence over the corresponding panel knob. Live previews, recorded MIDI and WAV renders use the workstation engine. The editor follows the project transpose and tempo. Space controls transport. Shift sustains the notes. Apply to track commits a patch as one project edit.

The song contains the current patch and its sound data. The project stores note roles and chord positions separately from pitch, so a shared pitch can play a different layer depending on its chord. An ordinary MIDI file cannot carry all the Vortex-specific roles. A .vsg file in the sound editor belongs to the standalone study. Save the whole song via Ctrl+S in the workstation.

The instrument is integrated at the owner's request. The standalone study remains available for isolated tests. Its own sequencer, macro performance recorder and MIDI controller coverage have separate test results. This preview makes no claim of broad hardware certification or final factory-bank acceptance.

## EQ and Dynamics

Use Inserts > + Insert effect. Both VORTEX effects appear before Airwindows and third-party VST3 entries. Each insert has a Wet mix automation lane and independent bypass. The editor previews changes during playback. Original compares with the settings at opening. Undo and Redo inside the window stay local until Apply. Cancel and the window close button discard changes.

### VORTEX EQ

Click on the logarithmic frequency graph to add a point. Drag left or right for center frequency and vertically for gain. Scroll over the graph for the selected point's width. Right-click to bypass a point. The shape control cycles through bell, shelves and pass filters. Independent shapes add in dB. A join replaces the interval up to the next enabled point to the right. Choose a straight line, an exponential bend or its reverse. Bend sets the curvature. Visualizer shows the incoming signal before this insert, so use it on Master to see the whole mix.

### VORTEX Dynamics

For a kick and bass, put Dynamics on the bass. Choose the kick under Key / Self in the Inserts panel. The kick drives the detector. It never mixes into the bass through that connection. Leave the kick routed normally or use Routing > Use as silent key only. A key tap reads after input trim and polarity, before the source's inserts and fader. You can select another audio or instrument track. Groups can receive the insert. They cannot act as external keys.

| Intent | Starting point |
| --- | --- |
| Make a little space for the kick | Volume on, Compressor, Peak. Start at 4 dB Max duck, 4 to 1, 5 ms attack, 120 ms release. Lower Threshold until the meter moves. |
| Keep the high end of the bass intact | Turn Volume off and Overlap EQ on. Set All bands Max duck to zero. Draw a range around the shared low end. Select that section and raise its Max duck to taste. |
| Compress sustained material | Choose RMS for the wide detector. Try a longer release. Key trim changes sensitivity without changing the audible source level. |
| Cap output peaks | Enable Volume and Limiter. Set Ceiling to the desired sample peak and adjust Output. The ceiling follows wet/dry blending while processing is active. For true-peak control use the main Granite limiter. |

Pencil range creates up to 16 frequency sections. Click a section or cycle the section button. Resize by dragging either edge. All bands supplies full-band dynamics and the default for uncovered bins. Each drawn range has its own threshold, maximum reduction, ratio in compressor mode, attack, release, gain, filter and enable switch. The most recently drawn matching range controls local ducking. A disabled range protects its frequencies from the spectral detector. Wide volume reduction still applies when enabled. Range gain applies within the selected interval. Shelves and cuts extend past their edge in the chosen direction. Static filtering and output trim remain audible with the two detectors off. Bypass the insert for a dry comparison.

## Timing and limitations

Both effects use a 2,048-sample window with a 512-sample hop. Each active instance adds 2,048 samples of delay, approximately 42.7 ms at 48 kHz. Inserts in series add their delays. The workstation aligns tracks, group inputs, sends and the output, then trims the delay on export. Direct monitoring skips the inserts. Track FX includes their delay and does not render another track as a key. Use the full mix to judge sidechaining. The spectrum has about 23.4 Hz bin spacing at 48 kHz. Very narrow sub-bass cuts and fast spectral attacks are limited by this resolution. The per-section attack and release are evaluated once per spectral hop.

The examples and offscreen previews use generated sessions. Tests and their limits are recorded separately. Keep all bundled dependencies and notices together for local use.
