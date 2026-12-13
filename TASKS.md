# First actions after approval

> No source changes are authorized during this review. If approved, finish each line with reproducible evidence and a checkpoint before depending on it.

## D1 implementation queue

**01. Protect the boundary.** Archive this repository and test a restore in isolation. Set the app name to Vortex and the binary to Vortex.exe. Check the title bar, About panel and file metadata. Retire FL-specific probing, paths and tests. Verify the generic Airwindows host still works. Repair and retest Debug linking.

**02. Make the model independent.** Define immutable IDs, typed tracks and clips, musical and sample coordinates, rate and meter maps, media references, route ports and versioned state. Add a headless reader, writer and malformed fixture tests.

**03. Centralize editing.** Implement selection and command validation, grouped undo, a revision journal and atomic recovery. Test bad destinations, stale requests and crashes. Add a project screen and open the first saved fixture.

**04. Bring up audio.** Connect device enumeration, clock, scheduler, transport and click to a bounded renderer. Prove exact note onsets and timing across device buffers. Test clean stop, note panic and device recovery. Record the actual device and latency.

**05. Build a minimal song test.** Create two independent signal sources, gain, pan and master output. Compile and exchange graphs without holding the audio thread. Compare live capture against a decoded WAV. Close during playback and verify clean shutdown.

**06. Review with the musician.** Listen through a real interface. Try a different buffer and sample rate. Inspect the save folder, undo an edit after reopening where history is retained, and intentionally recover a test project. Document findings and adjust D2 estimates.

**End of the planning phase**  
The current deliverable is a plan for review. A future implementation session starts here only after approval. Nothing is scheduled to run in the background.

[Plan index](README.md) · [Requirements](docs/Coverage.md)
