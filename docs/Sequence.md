# When each milestone is ready

> A milestone earns its name by passing the exit test. No calendar date turns a prototype into a release.

| Gate | Focus | Requires | Pass criterion | Engineer-weeks |
| --- | --- | --- | --- | --- |
| P0 | Review the plan | Now | No application changes pending review. Decide scope and processing rules before resuming. | Review |
| D1 | Audio and project foundation | P0 | Open, edit, hear, save, recover and null-test a generated two-track session. Prove stable device lifecycle and command history. | 4-7 |
| D2 | Songwriting and arrangement | D1 | Create a multi-section song with an analog synth, native preset instrument, chords, patterns, piano roll, arrangement and automation. Edit and reopen it. | 6-11 |
| D3 | Performance and recording | D2 | Capture keyboard, controller and audio takes with meter-aware lead-in. End on Space, edit the take and undo it once. | 5-9 |
| D4 | Mixer and plug-in workflow | D3 | Complete the first playable song. Host real inserts, duck a bass, capture a mixer slot, mix through Granite, reopen and bounce accurately. | 7-13 |
| D5 | Daily editing and content | D4 | Close remaining editing, library, native plugin, SF2, SFZ, sampler and pad requirements. Repeat with missing media and failed scans. | 9-16 |
| D6 | Assistant and MCP | D5 | Both supported agent adapters can take authorized, reversible actions on the intended song and resume a conversation. | 6-12 |
| D7 | Generated audio, browser and workstation review | D6 | Verify consented generation and import, protected browsing, recovery, stress tests, documentation and local packaging. | 5-10 |

## How to use the effort ranges

These are planning estimates in focused engineer-weeks, assuming experienced C++ audio development, accessible test gear and ongoing review by a musician. They estimate labor. Calendar time will depend on staffing and testing. They exclude approval delays, bespoke content licensing and open-ended listening work.

The first playable target totals roughly 22-40 engineer-weeks. D1-D7 total 42-78. Re-estimate after D1 using measured throughput on the actual workstation. Do not add features to a phase to hide failed acceptance tests.

**Dependency rule**  
D4 requires the earlier song and recording workflows. D7 is the review boundary before the advanced synth. Plan scope remains intact when a provider or hardware test is blocked. Mark that test pending.

[Plan index](../README.md) · [Requirements](../docs/Coverage.md)
