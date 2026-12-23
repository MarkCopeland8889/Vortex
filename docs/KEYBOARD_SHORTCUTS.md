# What happens when you press a key

> The focused view owns the command. A musical note should never split a clip, and typing into a plug-in should never delete a track.

| Keys | Action |
| --- | --- |
| F2 | Switch Select and Edit while playing. 1 and 2 select a tool in the roll. |
| Shift held | Sustain live performance. A Shift drag retains fine adjustment and selection gestures. |
| Esc / K | Release typing keys and exit typing mode / enable typing again. |
| 1 through = and letter rows | Trigger the labeled Sampler Pad when its Instrument panel has focus. |
| Ctrl+C / D in Inserts | Ask about automation on each copy or duplicate. |
| Ctrl+X / V in Inserts | Mark the source and finish an undoable move on successful paste. |
| Space | Play or stop. Commit a current take on stop. |
| S / X | Split at playhead / show mixer in arrangement focus. |
| Backspace / Delete | Delete editable selection. Preserve media. |
| Ctrl+X / C / V | Cut, copy and paste by context. |
| Ctrl+Z / Y / Shift+Z | Undo / redo / alternate redo. |
| Ctrl+A / Escape | Select all in focused editor / cancel drag or clear. |
| Ctrl+N / O / S / Shift+S | New / open / save / save as. |
| Ctrl+D / plain R | Duplicate / record in arrangement focus. |

## Focus and menu rules

Text, the browser and a native editor keep their editing shortcuts. In performance focus the mapped S key plays D. A visible indicator identifies that mode. On focus loss, release exactly the notes the context owns. Ignore typing auto-repeat for note attacks. Allow remapping and flag conflicts before applying changes.

**Track menu.** Rename, color, icon, reorder, cut, copy, paste, duplicate, move into or out of folder, insert FX, show automation, expand or collapse. Deleting a parent must distinguish retaining children from deleting a subtree. Restrict the master to valid operations.

**Clip menu.** Open editor, name, cut, copy, paste, duplicate, split, loop, delete and save to library. Musical clips add quantize, transpose and MIDI export. Audio adds normalization, reverse, pitch, stretch and source reveal.

**Insert and lane menus.** Open the plug-in, copy or paste its state, duplicate, bypass, reorder, delete, automate and save a preset or chain. Lane menus offer interpolation, point operations, lane disable and clear with undo.

**Acceptance**  
Focus each region in turn. Type a track name containing S and X, then use Backspace. Play a chord, switch to a text field, stop, and check that no note, clip or track is lost.

Further reading   [Logic track shortcuts](https://support.apple.com/guide/logicpro/main-window-tracks-lgcpb99be9c5/mac) · [FL piano roll](https://www.image-line.com/fl-studio-learning/fl-studio-online-manual/html/pianoroll.htm)

[Plan index](../README.md) · [Requirements](../docs/Coverage.md)
