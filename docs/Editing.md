# Edit without losing a performance

> The same edit must have the same result whether it starts with a drag, menu item, shortcut or authorized tool call.

## Arrangement and piano roll

Use musical positions for MIDI. Give audio a musical start and an original source duration in samples by default. Offer absolute positioning for picture work and explicit stretch for tempo following. Snap to bars, beats, subdivisions, triplets, grooves or individual samples. Let a modifier temporarily bypass snap.

Right-click blank musical space to create an editable bar. Trim either edge without stretching notes. A separate loop handle extends repetitions. Double-click to edit notes, their ends, velocity and expression. Support scale highlights, audition, chord selection, quantize strength, transpose, controller lanes and MIDI file exchange.

## Select, move and paste

Single, Ctrl, Shift, marquee, Escape and focused Select All use stable object IDs. Group drags show a preview. Accept MIDI across instrument, sampler and pad tracks. Require audio destinations for audio. Reject the entire move if any destination fails. Commit once on release.

Typed clipboard data preserves time relationships, expression, media references, offsets, fades, pitch, interpolation, plug-in state and routing. Duplicate IDs, remap internal links and preserve original files. Validate a cut destination before removing the source. Paste at the playhead. If a pasted key source is missing, ask for a replacement or disable that route.

## Split rules

An audio split advances the source offset through its current warp map and keeps the outer fades. A crossing note becomes two tied fragments with one sounding attack until separated. A curve gains an evaluated boundary with matching slopes. Each split undoes in one step.

**The attached EQ example**  
Treat VORTEX_CLIPBOARD_V1 and its opaque state as an interoperability example. No decoder is known for the supplied state. Reject it safely and preserve the source. Never guess EQ settings or load a binary from a clipboard.

Further reading   [Logic track shortcuts](https://support.apple.com/guide/logicpro/main-window-tracks-lgcpb99be9c5/mac) · [FL piano roll](https://www.image-line.com/fl-studio-learning/fl-studio-online-manual/html/pianoroll.htm)

[Plan index](../README.md) · [Requirements](../docs/Coverage.md)
