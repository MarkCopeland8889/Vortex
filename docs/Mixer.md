# The mixer is a working surface

> Open the mixer with X. Keep the selected channel visible. A separate mixer window can stay on a second display.

## Channel strip

Show source and input, trim, polarity, input meter, ordered inserts, sends, pan or stereo balance, fader, output meter, mute, solo, arm and output assignment. Each strip shows its name, number, color and icon. Double-click a value for numeric entry. Support fine adjustment, reset and keyboard control. Show peaks and reduction beside the fader.

## Routing rules

> Source + trim → Inserts → Fader + pan → Bus or folder → Master

**Folders.** A processing folder sums its children once. Nesting sends its post-fader result into its parent. A visual-only group changes organization without rewiring the mix. Number siblings by position. Routing and automation always target immutable IDs.

**Buses and sends.** Choose pre- or post-fader sends with independent gain and pan. Offer cue mixes and solo-safe returns. Reject any route that creates an unbounded audio or key-input cycle. Preserve a channel's existing explicit output when moving it unless the user confirms a reroute.

**Solo and mute.** Multiple solos form a union. Keep necessary ancestors, returns and sidechain dependencies active. A muted source is silent at its audible output. A dedicated silent trigger can separately feed the detector. Mute a folder to mute its audible subtree.

**Master.** Fixed final output. No clip lane, parent, instrument, duplicate, delete or reorder. Keep its automation, FX, limiting and meter. Route headphone audition and the metronome outside the bounce.

**Acceptance**  
Send a snare to a plate, solo the kit, then mute its folder. Test a second solo, silent kick trigger and return isolation. Reopen with matching meters, routing and output.

Further reading   [Track stacks](https://support.apple.com/en-my/guide/logicpro/lgcp9bc4b63d/mac) · [Plug-in latency](https://support.apple.com/en-ng/guide/logicpro/lgcpe11997ba/mac) · [REAPER](https://www.reaper.fm/about.php)

[Plan index](../README.md) · [Requirements](../docs/Coverage.md)
