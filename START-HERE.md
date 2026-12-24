# Vortex 0.5.0 for Windows x64

Run Vortex.exe from the writable out/Vortex-0.5.0 folder. Keep the entire folder together, including Sounds, Processors, Airwindows, the two DLLs and Notices. This is a personal preview. No installer or account is needed.

## Open a 0.4 song

Keep Vortex-0.4.0 beside Vortex-0.5.0. On the Projects screen, look for 0.4 beside the folder name. Use Refresh, Search songs or Next as needed. If your portable folder has a different name or location, use Open song and select the .vtxsong directly.

Opening a 0.4 song makes a new unsaved session. Ctrl+S saves a 0.5 project with its own identity. Keep the earlier folder intact. The new build also reads the adjacent 0.4 plug-in registrations and global performance presets. A 0.5 song needs 0.5 to reopen it. If a VST3 has moved, check Repair plug-ins before saving.

## Try the new instruments and effects

- Choose Add track > VORTEX Singularity. In Instrument, open VORTEX Singularity, try a patch in the sound browser and play A W S E D F. Space controls the song. Apply to track saves the sound in your song. Closing the editor discards the preview. The session carries the patch, including imported sound data. Map a macro in Modulation, then choose Macro 1 through Macro 16 under Synth / VORTEX Singularity in the track automation picker.
- Open Examples/Singularity05.vtxsong for a short two-track sound check. It has a silent trigger track feeding VORTEX Dynamics after VORTEX EQ. Play the WAV alongside the project for reference.
- Turn Chords off and Arp on. Hold C and G, then add E. They now share the same pulse. The default runs low to high. An advanced order such as 3, 1 starts with the highest note of that triad, moves to C and then plays the remaining E. Each assigned chord trigger keeps its own Times.
- In Piano roll, select notes or leave the selection empty for the entire region. Click Legato. Same pitch joins notes on each row. Any pitch ends each group at the next later start across the keyboard. A final note with no next start keeps its length. On a narrow panel look under Notes / zoom or Notes / Legato.
- Choose Inserts > + Insert effect > VORTEX EQ, then Open VORTEX EQ. Click to add up to 20 points. Drag a point to set frequency and gain, scroll for width or right-click to bypass. Join on the left point shapes the connection to the next active point. Click the filter name for shelves and pass filters. Visualizer shows the current insert input.
- Add VORTEX Dynamics to the track you want to turn down. In Inserts, click Key / Self and pick the trigger track. Open VORTEX Dynamics. Choose Volume for broad ducking, Overlap EQ for shared frequencies, or both. Start with Max duck at 4 dB. Lower Threshold until the reduction meter moves. Release sets how quickly the sound returns. Key trim changes detector sensitivity. Output adjusts the result.
- Use Pencil range and drag across the graph. Drag an edge to resize. Each section has its own controls. Click the filter name to cycle through range gain, pass filters and shelves. The newest section wins in overlapping ranges. All bands edits the full-band detector and uncovered frequencies. In Limiter mode with Volume on, Ceiling caps the sample peak.
- In either insert, use Space to play, Original to compare, Apply to commit or Cancel to discard. The main Inserts view also has an automatable Wet mix. Each active EQ or Dynamics adds 2,048 samples of processing delay, about 43 ms at 48 kHz. Use Direct while playing live if that feels slow. Exports compensate for the delay.

## Keyboard and performance controls

1. Choose Keys & voice. The typing keyboard starts on. Play A, S and D. Hold Shift to sustain. Esc releases the keys and switches typing off for commands. K brings it back. In Piano roll, F2 switches Select and Edit even while playing.
2. In Piano roll turn on Chords, then choose Advanced. Select C4 on the lower keyboard. Use the voicing menu at right, or clear the notes and click the upper keys to draw your own. A purple mark identifies the editable notes. Mint shows what is sounding. Right-click a trigger to work silently.
3. Click + beside Times to add T2. Choose a different voicing. Play C, D and C. The second C recalls T2. An assigned key remembers its own place, including when another key shares a note. Reset to T1 affects all keys in the chosen generator. All three resets every generator.
4. Turn on Strum. At 120 BPM try 1/16 for a 125 ms gap per note. Play a handful of keys with Chords off, or hold a single chord trigger. Hold Shift as you lift the keys to finish the sweep. For Arp, lifting the keys stops new attacks. Sustain keeps already sounding notes until you release Shift.
5. Click Edit next to Arp or Strum. Select note positions in the order you want to hear them. Click a step to remove it. Clear order restores automatic direction. T1 through T16 can have independent orders. Arp offers Per run, Per press, or Timelines. Timelines cycle passes during a hold. A new press starts the next timeline at T1. The last timeline wraps to the first.
6. In Advanced Chords, choose the performance style per assignment. The order editors control speed, swing and optional divisions. Arp also has octave range and gate. Strum has a focus note for an accent. Strum collects manual chords over 20 ms. Arp starts with the same interval and keeps accepting notes while keys are held. With both off, individual notes play immediately.
7. Save preset writes both to This project and Global. Presets > Search all presets searches the performance and pad presets, native sounds and included sound libraries. Selecting an instrument sound here adds a track. Clear resets the current pattern. The project browser retains its saved copies.
8. Before recording, use Rec Q and the adjacent division to snap each performed pattern by its first note. With Rec Q off the played starts are preserved. Playback uses the printed MIDI and ignores further changes to live order presets.

## Sampler Pad

Add track > Sampler Pad starts blank. Double-click a square, drop an audio file onto it or drag a region from an audio lane while the pad editor is visible. Use the grid button to resize. Hidden slots fall silent and retain their edits. The keyboard rows match these layouts from top to bottom.

- 4 x 4 uses 1234, QWER, ASDF, ZXCV.
- 5 x 5 uses 12345, QWERT, ASDFG, ZXCVB, 67890.
- 6 x 6 uses 123456, QWERTY, ASDFGH, ZXCVBN, 7890-=, UIOP[].

Select a pad and drag the waveform handles to trim. One Shot finishes the range. Gate follows the key until the range ends. Loop repeats while held. Envelope replaces Attack and Release. Select Volume, Low-pass, High-pass or Pan to draw a curve inside the trimmed range. Pad Volume and Pan still apply. Edited files remain independent even with a shared source.

Right-click a pad for clipboard actions. Drag a pad to an audio lane for a rendered pass at full velocity. Alt+drag uses the entire original file. Use the MIDI roll to sequence individual hits.

## Groups, automation and navigation

- To group tracks, drag their names onto the center of a group header, or open the group’s Instrument tab and drop into the large target. Use row edges for ordering. Numbers such as 3.1 and 3.2 follow the order. Drop outside the group at the level of a regular track to return to Master.
- Click the automation picker under a track, search for Pan and choose the channel Pan. Search uses the exact parameter key. Click empty space to create a point. Drag a box on empty space to select. Drag a point to move the selection. Ctrl+C copies and Ctrl+V pastes at the playhead. Backspace removes selected points. Drag a segment up or down to bend it and double-click it to straighten. Pad envelopes use the same gestures in sample time.
- Select a slot in Inserts. Ctrl+C and Ctrl+D ask whether to include automation each time. Ctrl+X keeps the source intact until Ctrl+V moves the insert and its automation together. Ctrl+Z restores the previous placement.
- Drag across the main bar numbers with Cycle on to set a range. Click Cycle to disable it and again to reuse it. A click on either ruler moves the playhead. The horizontal scrollbar follows the latest region end.

## Keyboard and anchor

- Turn on Anchor beside Import. Click the ruler at the bar you want. Space starts there, the next press returns there, and another Space plays from the same spot. Right-click the ruler for Anchor here. Turn Anchor off to pause in place. Choosing an anchor outside Cycle switches Cycle off. Home or rewind returns the anchor to the beginning. Opening another song clears it.
- In Instrument, hold A and move the dot. The dot selects the chord silently. A held key keeps common tones and changes the other notes as you move. Release the key to stop. To hear the exact chord steps, start in the left column with Inversions off.
- Turn on Build above the pad. Going up from the bottom gives 1 3 5, then 1 3 5 1, then 1 3 5 7 1, then 1 3 5 7 1 9. The second 1 is an octave above the root. Higher rows keep adding tones within MIDI range. Turn Build off for independent chord shapes.
- Press Ctrl+O to open an existing project. For a fresh extraction, choose Scan plug-ins > Import registrations from another Vortex build. Select the StudioData/Plug-ins folder beside your earlier personal preview. Only import a folder you trust. Installed modules are rescanned. You can also select individual VST3s.

## Arrange and play

- Drag a track name to reorder it. Drag a MIDI or audio region to hear it at its new time while playing. Drop past the left edge to land at beat zero. Hold near an edge to scroll. Drag a region edge to trim. Esc cancels the gesture and Ctrl+Z undoes a completed move.
- In Piano roll choose Select (1) to move notes or draw a selection box. Choose Edit (2) to create notes, resize either end, or drag a note vertically to adjust its velocity. Right-click a note to delete it in either tool. Shift + right-click opens the note menu. The minus button zooms out to 16 times the Fit span.
- In Instrument click the chord pad once. The pointer becomes the dot. Move freely, then click again to release. You can also drag and let go. With Inversions off, the played key stays at the bottom of the chord. Right-click the pad to return to single notes.
- Vel off beside the pad toggles fixed velocity. Drag its slider and release to set a value, or click once to follow the pointer and again to keep it. Right-click the slider for a number. Played notes, chords, arpeggios and MIDI input use the fixed velocity when enabled.
- Key shift changes the project by up to six semitones in either direction. Play C with +4 and you hear E. C stays in the editor. Synths and pitched samples play and export shifted. Audio clips, kits and individual pads keep their sound. For a percussion VST3, choose Fixed pitch from the track menu. Transpose notes changes the written notes.
- The chord dot and the Velocity, Arp and Strum bars follow a click. Click again to keep the setting, drag and release to set it directly, or press Esc to cancel. Ordinary sliders, pan and gain use a normal drag. Click a dB number to type a gain.

## Try low latency

Select the channel you want to hear and click Low latency in Piano roll or Instrument. Open the adjacent menu for Direct, Track FX and buffer size. In a narrow window the control reads LL.

- Direct plays the selected instrument or audio lane. Track FX adds its inserts. Both skip other channels, sends, external sidechains, delay compensation, master inserts and the master limiter. Track FX retains the latency of its own inserts. The master level still applies. Start with a comfortable monitoring volume. Click Low latency in the top toolbar to hear the full mix again. Offline export always uses the normal mix.
- If the selected channel is the only one playing, turn Low latency off. If a processor stops responding, use the project menu > Reload audio engine. This restores the full mix and reloads saved plug-in settings. It can interrupt tails. Seeking into held notes replays them from their attack. Drum hits and one-shot samples wait for the next hit.
- Buffer choices start at 32 samples. The driver decides which hardware sizes are available. A processing-only choice splits Vortex's work into smaller blocks inside the current device buffer. The status bar reports the actual device size. Changing device buffers may interrupt playback. Use a larger size if you hear crackles. Disable the mode before recording a mix or another track's output.

## Explore the Library

Open a song and press B or click Library. Drag the left edge of the panel to resize it.

- Files opens on Sounds. Click a preset to hear it, then choose Add track or Replace sound if you want to use it. Search by name or filter by instrument family.
- Click the folder icon, paste a path and press Enter, or use the up arrow to reach This PC. Click a folder to enter it. Use + to pin the open folder for next time. Click a pin to jump back. Right-click a custom pin to remove it. The menu beside the pins lists all locations and Refresh.
- Click a WAV, AIFF, FLAC, MP3 or Ogg Vorbis file to listen. Clicking another sound switches the preview. Click empty space in Files to stop. The small slider changes preview volume independently of the song. Preview audio stays out of the recorded mix and export. Choose Import to add a file or Sampler to play a sample on keys. MIDI, SF2 and SFZ files also support preview.
- AI shows Coming soon.
- Browser opens Splice in a separate Microsoft Edge WebView2 profile. Enter a web address or search terms. Click a bookmark to open it or use the star to save or remove the current page. Expand gives the page more room. The menu also has zoom controls and Open in default browser for sites that require a separate browser. Switching tabs or closing the Library mutes the embedded page.
- The Browser tab needs the WebView2 Runtime. Your usual browser bookmarks and logins stay separate. Vortex keeps pins and bookmarks in StudioData/Library.xml and browser data in StudioData/WebProfile. Keep this folder private.

## Move notes and hear the result

- In Select, drag the middle of a note. The hand keeps the spot you grabbed under the pointer. With the piano magnet on, the start moves in steps to the nearest project grid line. Choose Grid > Bar to land on measure starts, including meter changes. Turn the magnet off for free movement. A selection follows the grabbed note and keeps its internal timing.
- During playback you hear the new timing as the playhead reaches it, even before you release. When stopped, dragging between rows auditions pitch. Let go to place the note. Esc cancels a drag. Ctrl+Z undoes the whole move.
- In Edit, pull either real end with the horizontal resize cursor. Notes can extend beyond either edge of a MIDI clip. Only the part inside plays or exports as MIDI. A synth release or effect tail can still ring. Click Fit to see the dimmed parts, including fully hidden notes. Grab them again or extend the right edge of the region to restore the tail. Trimming a MIDI region keeps its hidden notes.

## Play through an open plug-in

- Select an instrument and open its native editor. The lower strip has two octaves you can click, octave controls, Play keys, Play, Rec and Panic. A connected MIDI keyboard uses the input selected in Audio & MIDI. You can play while adjusting the selected sound or an insert. Drag the window aside to work in the main view.
- Use Play keys to switch on computer keyboard notes. A W S E D F T G starts the row. Turn it off when typing in a preset search field. Some plug-ins claim keystrokes in their own dialogs. The footer keys and MIDI input are independent of the plug-in's shortcuts.
- Opening or closing a window leaves the transport running. Changes in the active native editor affect playback directly. Saving captures the plug-in state. One native editor can be open at a time. Replacing or bypassing the current processor closes its window.

## Find the new controls

- Click Automation beside Tracks. The colored button under each track opens its parameter list. Choose Volume, Pan, a synth control, a channel parameter or an insert. Use Find a parameter for a long list. Shift + right-click an automatable insert slider to jump to its lane.
- Click the lane to add a point. Drag to move it. Right-click a point to delete it. Read enables playback. Click the curve name to choose Linear, Step or Smooth, or to clear the current lane. All active curves play when hidden. Read automation controls the automated value during playback.
- Master is the first row. Click FX for its inserts and Granite limiter. Master automation starts on Tempo. Changes apply at bar boundaries. Drag vertically to change a tempo or click the BPM value to type it. Choose Master volume, pan or an insert from the same picker.
- Drag over the track numbers to select a range. Shift-click a header for a range or Ctrl-click to add or remove tracks. Drag the name of a selected track to reorder a group. Drag in empty arrangement space to select regions across tracks. Ctrl+D duplicates the selected regions. Delete removes the selected regions.
- The arrangement and piano roll have independent magnets. A lit magnet snaps your next edit. Pick a resolution down to 1/128, including dotted and triplet choices. Existing notes and regions stay put until edited.
- In the piano roll, scroll anywhere to move up and down in pitch. Pinch or Ctrl+wheel zooms horizontally at the pointer. Shift+wheel pans. The Oct buttons position the view and change the playable keyboard. Use Transpose notes to shift an entire region or the selected notes by a signed number of semitones.
- Set quantization with the resolution beside Quantize. The percentage menu controls strength, swing, starts, ends and scope. Press Q to apply. This works with either magnet setting. Ctrl+Z reverses it.
- In Instrument, move up the voicing pad from Triad to 1-3-5-1 (the root repeated one octave higher), Seventh, Ninth, Eleventh, Thirteenth and larger chords. The chord menu follows the same order. Move right to open the upper voices over a fixed bass, or switch on Inversions to rotate voices. Pick a grid up to 12 x 12 and drag the panel divider up for more room. Arp off opens the song-synced rate, gate, order, octave and swing options. Single note is the default when playing a keyboard.
- Drag a track's sidebar level or its mixer fader. Hold Shift before dragging for 0.01 dB per pixel. Right-click to type a level and double-click for unity. The mixer width menu offers Slim, Narrow and Wide.
- Choose Library > Files > Sounds or Add track > Sound library to search the 938 entries. The current sound button in Instrument can replace a patch on the current track. Bass and percussion often use lower keys. Try C2 for drums. See Sound catalog.csv for available patches.
- Choose Add track > VST3 instrument for Surge XT. In Inserts, use + Insert effect > Linux Studio Plugins (LSP) or Surge Synth Team. Scroll the parameter list, or choose Open native editor. The first plug-in or library load can pause the interface.

Examples/Library.vtxsong plays the two SoundFonts, strings, brass and drums. Examples/Surge.vtxsong plays Surge XT through a compressor with a changing threshold. Each has a rendered WAV for comparison.

Use 0.3.3 for older projects. This preview writes and reads version 3 songs. Keep a new project’s Audio directory beside the song.

## Hear the demo

1. Choose Open demo song on the Violet Hours screen, or press Enter.
2. Press Space. The eight bars repeat while Cycle is on. Press Home to return to the beginning. If you hear nothing, use the gear to select an output under Audio & MIDI.
3. On Sub bass, open Inserts, click 0.4 Duck and turn the original sidechain off. Listen for the difference at each kick. Ctrl+Z restores the setting. Shift+X opens the mixer in a separate window.
4. Double-click a colored region, drag a note and press Space to audition the change. Press Ctrl+Shift+S to keep your version in its own folder.

Examples contains a rendered stereo WAV, a Vortex song and a MIDI score. The built-in demo opens a new copy. You can also open the song from disk with Ctrl+O.

## Make something new

Use the menu beside the Vortex icon to return to Projects. Try Keys & voice, Beat sketch or Blank session.

- Select a pitched track, open Instrument and choose a sound. The preset menu includes 24 patches, a search and options to save and load your own .vtxsound files. Use the Shape menu for oscillator, filter and envelope pages.
- Computer keyboard playing starts enabled. Start with A W S E D F T G. Try a chord type or an arpeggio rate. Esc releases notes and exits typing mode. Shortcuts which double as notes are unavailable while typing.
- In Beat sketch, select Sampler Pad and open Instrument. Choose Presets > Original drum kit to edit the kit as audio. Double-click an empty instrument lane to create a MIDI region. The first four pad notes start at C2. Record the pads or use the piano roll.
- Double-click an empty instrument lane to add a region. In Piano roll, choose Edit to draw or resize. Choose Select to move notes or select several. Shift + right-click a note to type its velocity.
- Click the ruler to seek. Right-click it for tempo, meter or a one-bar cycle. Right-click the Cycle button to set a range in beats from zero. Ctrl+wheel zooms the arrangement. Shift+wheel scrolls across it.
- Right-click a track for naming, color, grouping and volume automation. Right-click a clip to rename it, transpose MIDI or save to the library. B opens the library. Ctrl+I imports audio or MIDI.
- S splits at the cursor. Q applies the chosen quantize settings. Ctrl+D duplicates. Ctrl+C, Ctrl+X and Ctrl+V work within the editor. Delete removes the selection. Ctrl+Z undoes and Ctrl+Y redoes.

## Record a part

Vortex starts with stereo output and no microphone. The gear opens Audio & MIDI, where you can select a device input or enable a MIDI keyboard. Input monitoring is off. Sustaining notes with a MIDI pedal (CC64) extends their recorded length. MIDI channels share one destination.

1. For MIDI, select an instrument. For sound, select an audio track or use Add recording track under Audio. Choose Device input, Master output or a track as the audio source.
2. Press R from stopped for one measure of lead-in. For a rolling punch, start playback and press R. Play your part. Recording runs linearly through cycle boundaries.
3. Press Space to finish. Inspect the new region and save it. The Audio tab also has clip tools including fades, reverse, normalize and Slice to sampler.

Capture uses RAM. Keep audio takes under four minutes or 32 million frames, whichever comes first. Test the input with a short disposable take before recording anything important.

## Mix and use plug-ins

- X opens the docked mixer. Adjust level and pan or use M and S on each channel. Choose Routing for trim, polarity and a pre- or post-fader send to a group.
- On the receiving channel, insert VORTEX Dynamics and choose a source with Key / Self. Adjust Key trim in its editor. Use the source channel's silent-key option if it should drive the detector without reaching the mix. The Master strip has independent Granite limiter controls for drive and ceiling.
- Click + Insert to choose one of 100 included Airwindows effects. Right-click an existing insert for order, copy, duplication and removal.
- For another installed instrument or effect, choose Scan plug-ins and select a trusted VST3 file or bundle. Then use Add track for instruments or Inserts for effects. Scanning uses a child process. Playback loads trusted processors in the app. Native editor changes are audible as you make them. Leave installed plug-ins available when reopening a song.

## Keep your work

Ctrl+S saves. Ctrl+Shift+S saves a new copy. Back up the whole project folder, including Audio. Previous saves go into Backups as .vtxbackup files. Use Open song for a backup and save the restored song under a new name. Check Recent projects for recovery copies after an interruption.

An unavailable plug-in opens a repair copy. Working channels remain playable. A missing instrument stays silent and a missing insert is skipped, so the mix can sound different. The original is protected. Choose Repair plug-ins in the project menu to see the track, the unavailable slot and its load error. Restore the file or rescan, then retry. Save the recovered mix under a new name after listening. Audio export waits for repair or an explicit bypass or removal. MIDI export is available.

Songs saved by 0.4.0 and 0.5.0 remember each plug-in's name, maker, class and role. Vortex can reconnect a moved class if exactly one installed registration matches. If a plug-in crashes on load, choose Open safe copy on the home screen or use Ctrl+Shift+O. This deliberately suspends all external instruments and inserts. Use Enable plug-ins after fixing the problem.

If the app detects a changed WAV, restore the matching original recording from a backup. New saves store a SHA-256 checksum for each recording.

The StudioData folder beside Vortex.exe holds local projects, recovery files, presets, library clips, plug-in registrations and exports. Preserve this folder when changing versions. Recovery is a convenience. Save frequently and keep separate copies of important recordings.

Ctrl+E exports the song or the cycle. Choose 16-bit, 24-bit or floating-point WAV, 24-bit FLAC, multitrack MIDI, or aligned floating-point WAV stems before the master chain. Choose a longer tail for lingering effects. MIDI carries notes and timing. Use audio for the sound of the mix.

## Preview limits

This build has one recording destination at a time, up to 72 tracks and 12 inserts per chain. Audio files load into memory. Missing media can prevent recall. The limit is 48 million frames per input file and 96 million unique frames per song. Save before trying unfamiliar processors. Some edits rebuild processing and can interrupt effect tails. Long sessions, physical microphone and MIDI performance, full take comping and provider workflows still need work or testing. This build runs offline and includes the first synth. Singularity is planned separately.
