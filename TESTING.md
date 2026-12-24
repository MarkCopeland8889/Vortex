# How to prove a release works

## 0.5.0 repeatable checks

Build and run the six Debug and Release CTest groups using [the handoff](HANDOFF.md). The release05 group also runs directly using --release05 and a disposable output folder. It writes release05.txt, generated compatibility fixtures, Singularity05.vtxsong, Singularity05.wav and five offscreen previews. When the earlier portable example is present it compares the upgraded render with the shipped 0.4 WAV. A generated schema fixture covers project handling on a fresh checkout. A packaged run can count adjacent old metadata and clickable rows without opening personal sessions. Never point test output at StudioData.

Review [the current evidence](docs/Verification.md). Check the live editor, sound banks, VST3 catalog, library and embedded browser separately. Package, run the two-session rehearsal on an extracted copy and compare its reports. No hardware or performance certification follows from simulated callbacks.

## Retained 0.4.0 checks

Use the [build instructions](HANDOFF.md). Keep output paths in a fresh, disposable directory under build. Never aim the test runner at personal songs or a real StudioData directory. Keep the full package together when verifying an extracted copy. Use separate hidden processes with absolute paths, check exit codes and read the final line in each report.

1. Run Debug and Release CTest. The fifth suite, --release-test, exercises the 0.4 regressions in tests/Release04.hpp. Check overlap in both release orders, 1/256 timing, Shift, independent Times, Arp timelines, grouped quantization, resize and playback modes, rendering, clipboard ownership, routing, presets and editor gestures.
2. Run --live-editor, --stock, --sounds, --library-test and --browser-test. Use --screens to refresh the views. Run --vital-test and --vital-reopen separately with a disposable trusted test catalog for the installed instrument. Keep that catalog outside the package. Record failed loads as failures.
3. Run --rehearse then --reopen04 in a new process with the same report directory. This checks 16 bars of generated material before and after restarting, the mix and three decoded top-level stems, one-tick timing and identical MIDI output. In a clean extraction --reopen04 should also report all three examples. Inspect rehearsal.txt and reopened.txt.
4. Run --workload for stopped edit metrics, rate and buffer combinations, meter changes, loop timing and a short accelerated stress test. For the wall-clock run use ./scripts/endurance.ps1 -Run uniqueName. Use -StopOnBattery to stop the generated test if the power cable is disconnected. The default is 30 minutes with recurring edits followed by 8 hours without those edits. The process uses synthesized input, a hidden native editor and no device. session.txt records the executable and exit status, endurance.txt tracks overruns and quiet time, and memory.csv records resource use each minute. Check result.txt at the end. Require a zero exit and matching audio and wall-clock duration. Suspension invalidates a timed run. Review overruns separately even on exit zero.
5. Run --device-check for the silent default output check. Log device size and any late calls independently. Listen with actual headphones or speakers, try a real pedal and MIDI controller, test the trackpad, and record a disposable microphone take before signing off on physical behavior.

Archive with scripts/archive.ps1 only after the staging checks. Verify the ZIP in an empty folder, including the new song test, native editor, stock instruments, browser and previous regression suite. Retain [evidence and caveats](docs/Verification.md).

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
