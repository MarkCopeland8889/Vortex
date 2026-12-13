# Vortex 0.2.1 evidence

Local personal Windows x64 preview, December 12, 2026. Source checkpoint 490a195. The [executable](out/Vortex/Vortex.exe), [verified ZIP](out/Vortex-0.2.1-Windows-x64.zip), [operator guide](START-HERE.md) and [demo](out/Vortex/Examples/Violet%20Hours.wav) are ready. Files under out and build are local artifacts.

## Delivered workflow

The start screen opens a seven-track original arrangement or creates a session from three templates. Write, duplicate and edit regions, use the piano roll and typing keyboard, play 24 synth patches, program a sampled 16-pad kit, sketch chords and arpeggios, draw volume automation and change tempo or meter by bar. Capture MIDI, an enabled audio input, track audio or the master. The docked or floating mixer supports channel inserts, groups, sends, external detector routing and independent Granite master limiting.

Save to .vtxsong, recover a copy or reopen a song with plug-ins suspended. Render PCM or float WAV, 24-bit FLAC, multi-track MIDI and aligned pre-master stems. The example includes the WAV, MIDI and an editable project. Read [current limits](KNOWN_ISSUES.md) before using the preview for important work.

## Checks run

| Test | Measured result | Local evidence |
| --- | --- | --- |
| Debug and Release | Each passed all three CTest targets. Both ran 78 engine assertions, 39 simulated interface checks and 100 distinct effect probes. | [Debug log](build/Debug-now.log) and [Release log](build/Release-now.log) |
| Portable build | Repeated the three suites successfully using out/Vortex/Vortex.exe. Verified all 120 file hashes and 121 ZIP entries including the manifest. | [Files](out/Vortex/Files.csv), [engine](out/Vortex/Checks/results.txt), [effects](out/Vortex/Checks/bank.txt), [interface](out/Vortex/Checks/interface.txt) |
| Fresh extraction | Repeated all three suites and generated offscreen previews from a separate extraction with spaces in its path. Arrangement, mixer and demo WAV matched the packaged files byte for byte. This was on the same Windows machine. | [Extraction logs](build/Portable%20check%200.2.1/logs) |
| Song rendering | Violet Hours, eight bars at 104 BPM with a 1.25-second tail. Decoded 24-bit stereo output and an irregular 137-frame stream differed by at most 0.000000119 over the compared excerpt after 240 frames of alignment. | [Demo files](out/Vortex/Examples) |
| Granite | The external detector reduced the test signal from 0.2500 to 0.0186 and returned to 0.2500. The key was inaudible on its own. Alignment was 96 samples at 48 kHz. Master overload reached -3.112 dBFS at a -3 dB ceiling. | [Engine report](build/package-qa/results.txt). The ceiling check measured sample peaks. |
| Installed VST3s | Vital 1.5.5 through ValhallaFreqEcho 1.2.0. Child scans, deduplication, quarantine, cancellation, native editor creation and destruction, saved states and reopened stereo bounce passed. Render peak -28.761 dBFS. | [Integration report](build/Release/native-integration/native-session.txt) |
| Windows audio | Output only via Realtek, 48 kHz, 480-frame buffer, reported 480-frame output latency. 201 callbacks, 0 late, worst 0.4036 ms. Output muted inside the test. | [Device report](build/package-qa/device.txt) |
| Interaction | Simulated component input includes starting the demo, drawing, moving, undo, chord capture, mixer, sampler, pads and safe-copy workflows. Snapshot sizes include 1024, 1366 and 1920 pixels wide. | [UI checks](build/package-qa/interface.txt) and [rendered views](out/Vortex/Previews) |

## Scope

The three original briefs were read in full during planning. The [register](docs/Coverage.md) maps 135 numbered sections and 11 owner decisions. The local preview covers a working subset of D1 through D5. The review PDF preserves the earlier design checkpoint. [Next tasks](TASKS.md) lists outstanding engineering and verification, including physical inputs, workstation review, agents, browser, generated music, Singularity and later production milestones. No remote services were activated or public release made.
