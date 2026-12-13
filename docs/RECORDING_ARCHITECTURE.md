# Recording should feel immediate

> Press Record on the selected compatible track. Hear one local measure of clicks. Start the take at the exact musical position you chose.

> Stop → Arm → Count in → Record → Finalize → Stop

## Clock and count-in

Schedule from the audio sample clock. At 120 quarter notes per minute and 48 kHz, 4/4 takes 96,000 frames. A 7/8 measure takes 84,000 frames with seven eighth-note clicks. Default grouping is 2+2+3, user adjustable. Offer six subdivisions or two main accents in 6/8. Use the tempo and meter at the punch point.

Hold the timeline cursor during count-in. Show remaining beats, the armed target and an immediate cancel action. Stop or Record during count-in leaves no empty clip. While playing, Record punches from the current sample with no rewind.

## What gets recorded

Lock one selected target for the initial workflow. Preserve the previous metronome preference unless edited. Grow the take visually from captured events. Space ends recording, closes held notes and commits a single undo. Write a new take by default. Overdub only into an explicitly chosen clip.

Map controller timestamps to samples, retain original offsets and handle pedal state. Capture audio through a bounded memory queue drained by a disk writer. On disk failure preserve the completed portion and mark discontinuities. Keep input monitoring separate from recording and protect the user from feedback.

**Acceptance**  
Exercise every meter example, count cancellation, looping, controller disconnect, window focus loss, held chords and transport stop. A take must reopen at its original position.

Further reading   [Input monitoring](https://support.apple.com/en-au/105040) · [MIDI specifications](https://midi.org/specs) · [Smart Tempo](https://support.apple.com/en-sg/102165)

[Plan index](../README.md) · [Requirements](../docs/Coverage.md)
