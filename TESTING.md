# How to prove a release works

> Keep unit results, actual mouse and keyboard tests, live devices, plug-in compatibility, provider runs and human listening in separate columns.

The [current results](PROGRESS.md) and [build commands](HANDOFF.md) apply to 0.3.3. Run the offscreen editor, stock catalog, sounds, library and browser checks alongside CTest. The browser suite uses a local page with a second destination. The optional --splice-test goes online in an isolated profile. For a listening pass, click several samples during playback, stop the last one on blank space, record the mix and confirm the previews are absent. Pin a folder and bookmark a page, restart, then verify both shortcuts. For a human pass, drag notes across both clip edges while looping, undo and recover the tails with Fit. Play a hardware keyboard while browsing native presets, record from the plug-in strip and confirm note-offs after switching focus. The following release criteria extend beyond the preview.

The performance suite generates drag, pointer, keyboard, velocity, monitor and MIDI input events. Run --live-editor after a change to plug-in state. It tests a real Surge XT and LSP session, including immediate panel save and independent reload. Its timing loop excludes painting, audio callbacks and disk access. Use --device-check to run default stereo output silently. It lists supported sizes and uses 32-sample processing blocks without changing the hardware buffer. Human performance and round-trip latency require separate tests.

The optional Vital integration check uses the installed Vital class at its conventional Windows location. Run --vital-test with a fresh absolute test output folder and an absolute folder containing the trusted registration. Then run --vital-reopen in a separate process with the same arguments. Only the generated sustained.vtxsong is used. Inspect both reports for peaks through the monitor switch, return to full mix, pause, seek, processor reload and live key tests. The new --live-editor checks include incomplete chains, safe retry, audio export rejection, ambiguous class identities, explicit relinking and undo.

For a physical check, turn on Anchor and click a later bar. Space should stop and return to that bar. Turn it off and verify normal pause. Hold A in typing mode and move the dot while recording. Release the key and keep moving the dot. Check that no more notes appear. Test with Build enabled and disabled.

## Repeatable audio tests

Use deterministic offline fixtures for impulses, sines, silence, clipped input, key pulses, note boundaries, tempo ramps and meter changes. Exercise 44.1, 48 and 96 kHz, block sizes 64 through 1,024 and irregular tail blocks. Require zero dropped note-offs and finite output. Target a maximum one-sample error for conversions and compensated impulse alignment.

**Timing.** A 128-frame buffer at 48 kHz gives roughly 2.67 ms before the next callback. Start with a proposed p99.9 budget of 70% of that interval on a recorded reference configuration. Report maximum duration, missed deadlines and driver dropouts separately. No performance claim without a logged workload and device.

## Workload ladder

Begin with a quiet two-track fixture. Progress to 32 mixed tracks with 128 clips and eight active effects, then stress 100 tracks, hundreds of clips and multiple independent third-party instances. Record while dragging panels and scanning. Measure startup, shutdown, latency, processing, memory and disk use. Run 30-minute stress, then an eight-hour soak. Track each setting and hardware limit.

## End-to-end release run

In Debug and Release, create a song, instantiate a third-party instrument, perform, record, edit, add and automate a native effect, save, quit, reopen and render. Compare the decoded result. Exercise the same steps with real GUI input. Run the browser, libraries and both approved agent tests separately. Complete a clean-install and recovery drill.

**Stop conditions**  
Block release on a hang, crash, corrupted project, unaccounted lost take, unsafe routing or reproducible severe dropout. Keep a third-party issue separate only after a minimal reproduction identifies it.

Further reading   [ITU-R BS.1770-5](https://www.itu.int/dms_pubrec/itu-r/rec/bs/R-REC-BS.1770-5-202311-I%21%21PDF-E.pdf) · [Plug-in latency](https://support.apple.com/en-ng/guide/logicpro/lgcpe11997ba/mac) · [Windows audio](https://learn.microsoft.com/en-us/windows-hardware/drivers/audio/low-latency-audio)

[Plan index](README.md) · [Requirements](docs/Coverage.md)
