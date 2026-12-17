# Vortex 0.3.1 for Windows x64

Run Vortex.exe from the writable out/Vortex-0.3.1 folder. Keep the entire folder together, including Sounds, Processors, Airwindows, the two DLLs and Notices. This is a personal preview. No installer or account is needed.

## Explore the Library

Open a song and press B or click Library. Drag the left edge of the panel to resize it.

- Files opens on Sounds. Click a preset to hear it, then choose Add track or Replace sound if you want to use it. Search by name or filter by instrument family.
- Click the folder icon, paste a path and press Enter, or use the up arrow to reach This PC. Click a folder to enter it. Use + to pin the open folder for next time. Click a pin to jump back. Right-click a custom pin to remove it. The menu beside the pins lists all locations and Refresh.
- Click a WAV, AIFF, FLAC, MP3 or Ogg Vorbis file to listen. Clicking another sound switches the preview. Click empty space in Files to stop. The small slider changes preview volume independently of the song. Preview audio stays out of the recorded mix and export. Choose Import to add a file or Sampler to play a sample on keys. MIDI, SF2 and SFZ files also support preview.
- AI shows Coming soon.
- Browser opens Splice in a separate Microsoft Edge WebView2 profile. Enter a web address or search terms. Click a bookmark to open it or use the star to save or remove the current page. Expand gives the page more room. The menu also has zoom controls and Open in default browser for sites that require a separate browser. Switching tabs or closing the Library mutes the embedded page.
- The Browser tab needs the WebView2 Runtime. Your usual browser bookmarks and logins stay separate. Vortex keeps pins and bookmarks in StudioData/Library.xml and browser data in StudioData/WebProfile. Keep this folder private.

## Move notes and hear the result

- Drag the middle of a note. The hand keeps the spot you grabbed under the pointer. With the piano magnet on, the start moves in steps to the nearest project grid line. Choose Grid > Bar to land on measure starts, including meter changes. Turn the magnet off for free movement. A selection follows the grabbed note and keeps its internal timing.
- During playback you hear the new timing as the playhead reaches it, even before you release. When stopped, dragging between rows auditions pitch. Let go to place the note. Esc cancels a drag. Ctrl+Z undoes the whole move.
- Pull either real end with the horizontal resize cursor. Notes can extend beyond either edge of a MIDI clip. Only the part inside plays or exports as MIDI. A synth release or effect tail can still ring. Click Fit to see the dimmed parts, including fully hidden notes. Grab them again or extend the right edge of the region to restore the tail. Trimming a MIDI region keeps its hidden notes.

## Play through an open plug-in

- Select an instrument and open its native editor. The lower strip has two octaves you can click, octave controls, Play keys, Play, Rec and Panic. A connected MIDI keyboard uses the input selected in Audio & MIDI. You can play while adjusting the selected sound or an insert. Drag the window aside to work in the main view.
- Use Play keys to switch on computer keyboard notes. A W S E D F T G starts the row. Turn it off when typing in a preset search field. Some plug-ins claim keystrokes in their own dialogs. The footer keys and MIDI input are independent of the plug-in's shortcuts.
- Opening or closing a window leaves the transport running. Changes in the active native editor affect playback directly. Saving captures the plug-in state. One native editor can be open at a time. Replacing or bypassing the current processor closes its window.

## Find the new controls

- Press A or click Automation beside Tracks. The colored button under each track opens its parameter list. Choose Volume, Pan, a synth control, a channel parameter or an insert. Use Find a parameter for a long list. Shift + right-click an automatable insert slider to jump to its lane.
- Click the lane to add a point. Drag to move it. Right-click a point to delete it. Read enables playback. Click the curve name to choose Linear, Step or Smooth, or to clear the current lane. All active curves play when hidden. Read automation controls the automated value during playback.
- Master is the first row. Click FX for its inserts and Granite limiter. Master automation starts on Tempo. Changes apply at bar boundaries. Drag vertically to change a tempo or click the BPM value to type it. Choose Master volume, pan or an insert from the same picker.
- Drag over the track numbers to select a range. Shift-click a header for a range or Ctrl-click to add or remove tracks. Drag the name of a selected track to reorder a group. Drag in empty arrangement space to select regions across tracks. Ctrl+D duplicates the selected regions. Delete removes the selected regions.
- The arrangement and piano roll have independent magnets. A lit magnet snaps your next edit. Pick a resolution down to 1/128, including dotted and triplet choices. Existing notes and regions stay put until edited.
- In the piano roll, wheel or pinch over the notes to zoom horizontally at the pointer. Shift-wheel pans. Scroll over the keys to move up and down. The Oct buttons position the view and change the playable keyboard. Transpose accepts signed semitone amounts for the whole region or selected notes.
- Set quantization with the resolution beside Quantize. The percentage menu controls strength, swing, starts, ends and scope. Press Q to apply. This works with either magnet setting. Ctrl+Z reverses it.
- In Instrument, move up the voicing pad from Triad to 1-3-5-1 (the root repeated one octave higher), Seventh, Ninth, Eleventh, Thirteenth and larger chords. The chord menu follows the same order. Move right to open the upper voices over a fixed bass, or switch on Inversions to rotate voices. Pick a grid up to 12 x 12 and drag the panel divider up for more room. Arp off opens the song-synced rate, gate, order, octave and swing options. Single note is the default when playing a keyboard.
- Drag a track's sidebar level or its mixer fader. Hold Shift before dragging for 0.01 dB per pixel. Right-click to type a level and double-click for unity. The mixer width menu offers Slim, Narrow and Wide.
- Choose Library > Files > Sounds or Add track > Sound library to search the 938 entries. The current sound button in Instrument can replace a patch on the current track. Bass and percussion often use lower keys. Try C2 for drums. See Sound catalog.csv for available patches.
- Choose Add track > VST3 instrument for Surge XT. In Inserts, use + Insert effect > Linux Studio Plugins (LSP) or Surge Synth Team. Scroll the parameter list, or choose Open native editor. The first plug-in or library load can pause the interface.

Examples/Library.vtxsong plays the two SoundFonts, strings, brass and drums. Examples/Surge.vtxsong plays Surge XT through a compressor with a changing threshold. Each has a rendered WAV for comparison.

Use Save As on older projects to keep a copy in their original format. Vortex 0.3 reads format 1 and saves format 2. The 0.2.1 version cannot open these new saves.

## Hear the demo

1. Choose Open demo song on the Violet Hours screen, or press Enter.
2. Press Space. The eight bars repeat while Cycle is on. Press Home to return to the beginning. If you hear nothing, use the gear to select an output under Audio & MIDI.
3. Press X for the mixer. On Sub bass, click Key Kick and turn the sidechain off. Listen for the difference at each kick. Ctrl+Z restores the setting. Shift+X opens the mixer in a separate window.
4. Double-click a colored region, drag a note and press Space to audition the change. Press Ctrl+Shift+S to keep your version in its own folder.

Examples contains a rendered stereo WAV, a Vortex song and a MIDI score. The built-in demo opens a new copy. You can also open the song from disk with Ctrl+O.

## Make something new

Use the menu beside the Vortex icon to return to Projects. Try Keys & voice, Beat sketch or Blank session.

- Select a pitched track, open Instrument and choose a sound. The preset menu includes 24 patches, a search and options to save and load your own .vtxsound files. Use the Shape menu for oscillator, filter and envelope pages.
- Press K to play from the computer keyboard. Start with A W S E D F T G. Try a chord type or an arpeggio rate. Esc releases notes and exits typing mode. Shortcuts which double as notes are unavailable while typing.
- In Beat sketch, select Drum kit and open Instrument. Click Kick, then steps 1, 5, 9 and 13. Click Snare and add 5 and 13. Shift-click an empty step to accent it. Right-click a pad to assign an audio sample. Edit the same notes in Piano roll.
- Double-click an empty instrument lane to add a region. In Piano roll, drag in empty space to draw, drag a note to move it or pull either edge to resize. Shift-drag selects several notes. Right-click a note for velocity.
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
- On the receiving channel, choose Sidechain and pick a source. Adjust Key trim in Inserts. Use the source channel's silent-key option if it should drive the detector without reaching the mix. The Master strip has independent Granite limiter controls for drive and ceiling.
- Click + Insert to choose one of 100 included Airwindows effects. Right-click an existing insert for order, copy, duplication and removal.
- For another installed instrument or effect, choose Scan plug-ins and select a trusted VST3 file or bundle. Then use Add track for instruments or Inserts for effects. Scanning uses a child process. Playback loads trusted processors in the app. Native editor changes are audible as you make them. Leave installed plug-ins available when reopening a song.

## Keep your work

Ctrl+S saves. Ctrl+Shift+S saves a new copy. Back up the whole project folder, including Audio. Previous saves go into Backups as .vtxbackup files. Use Open song for a backup and save the restored song under a new name. Check Recent projects for recovery copies after an interruption.

To diagnose a faulty plug-in, choose Open safe copy on the home screen or use Ctrl+Shift+O. All insert chains are suspended and external instruments are silent. You can still edit notes and export MIDI. Vortex also opens a copy automatically if a required VST3 is unregistered or its file is missing. Restore the installed file at its registered path, scan it, then choose Enable plug-ins from the project menu. Keep the original until you have heard and saved the recovered mix.

If the app detects a changed WAV, restore the matching original recording from a backup. New saves store a SHA-256 checksum for each recording.

The StudioData folder beside Vortex.exe holds local projects, recovery files, presets, library clips, plug-in registrations and exports. Preserve this folder when changing versions. Recovery is a convenience. Save frequently and keep separate copies of important recordings.

Ctrl+E exports the song or the cycle. Choose 16-bit, 24-bit or floating-point WAV, 24-bit FLAC, multitrack MIDI, or aligned floating-point WAV stems before the master chain. Choose a longer tail for lingering effects. MIDI carries notes and timing. Use audio for the sound of the mix.

## Preview limits

This build has one recording destination at a time, up to 72 tracks and 12 inserts per chain. Audio files load into memory. Missing media can prevent recall. The limit is 48 million frames per input file and 96 million unique frames per song. Save before trying unfamiliar processors. Some edits rebuild processing and can interrupt effect tails. Long sessions, physical microphone and MIDI performance, full take comping and provider workflows still need work or testing. This build runs offline and includes the first synth. Singularity is planned separately.
