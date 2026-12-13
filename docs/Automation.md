# Automation follows the music

> Hide every lane and the bounce should still sound identical. Visibility, writing and playback enablement are independent controls.

## Stable targets

Address each lane by project object, processor instance, parameter ID and unit. The same target is reachable by right-clicking a fader, knob or plug-in parameter, through a track dropdown, or by an authorized command. Show the active value and a route back to its lane. Missing targets keep their original data.

## Edit on the timeline

Put inline lanes under their source tracks, folders or master. Allow independent collapse and height. Draw, select, move, stretch, split, copy and reuse automation clips. Protect a pasted destination with type and unit checks. Preserve the value and slope across a curve split. Show separate region-relative and absolute timeline envelopes.

**Rules.** Continuous values use linear or curved interpolation and bounded smoothing where needed. Mutes, modes and switches use held steps. Tempo uses the time map. Meter and key changes are discrete events. Combining automation and synth modulation should never rewrite the base patch.

## Record and override

D4 starts with Read, Off, touch recording and explicit temporary override. Restore the lane smoothly on release. D5 adds Latch, Write, relative trim, return times, thinning with an error bound, punch ranges and takeover indicators. Require a clear write warning before overwriting a long pass. Preserve the prior version for undo.

**Acceptance**  
Ride a bus fader and a VST cutoff during a loop. Save, hide all lanes and compare offline output. Undo one pass. Move a clip with and without its region automation. Confirm that a meter event never interpolates.

Further reading   [Writing automation](https://support.apple.com/guide/logicpro/choose-automation-modes-lgcpb1a6ab26/12.3/mac/15.6) · [Plug-in latency](https://support.apple.com/en-ng/guide/logicpro/lgcpe11997ba/mac) · [MIDI specifications](https://midi.org/specs)

[Plan index](../README.md) · [Requirements](../docs/Coverage.md)
