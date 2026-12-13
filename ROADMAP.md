# What belongs in each release

> Keep the first song small enough to test by ear. Keep the engineering choices broad enough for larger productions.

## First playable workstation, D1 through D4

A songwriter gets the project screen, analog synth, preset instrument, mixer recorder, keyboard, chord and arpeggio tools, song arrangement, piano roll, audio and MIDI capture, inline automation, track and folder processing, mixer and final bounce. A real installed instrument and effect must survive a round trip. The chosen Airwindows pack belongs inside the insert picker.

**A useful first session.** Choose 96 BPM, record a four-bar verse and make an independent chorus variation. Place a vocal over both. Use the kick as a detector for bass gain reduction and keep the master limiter on its own detector. Export, reopen and edit one note.

## Complete workstation, D5 through D7

Close the deeper editor, content, plug-in discovery, provider, library and browser requirements. Exercise them together without interrupting a recording. No unsupported model, device, or format will show a working badge.

## Flagship instrument and professional extensions

The native analog synth makes sound design available early. The v1.1 brief explicitly places Singularity later. Its full forty-section plan starts after the workstation review. The X milestones expand the product beyond the briefs and can be scheduled alongside synthesis if people are available.

**Scope boundary**  
The Windows app is for personal use. The new repository has its own identity, file type, tests and release history. No old source, binary, settings, backup or compatibility probe is required.

Further reading   [Logic Pro for Mac](https://www.apple.com/logic-pro/) · [Track stacks](https://support.apple.com/en-my/guide/logicpro/lgcp9bc4b63d/mac)

[Plan index](README.md) · [Requirements](docs/Coverage.md)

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

# The synth and professional expansion

> Start the flagship instrument after workstation acceptance. Give the extra production features their own milestones so they do not quietly replace anything in the original briefs.

| Gate | Focus | Requires | Pass criterion | Engineer-weeks |
| --- | --- | --- | --- | --- |
| S1 | Synth voice and oscillator core | D7 | A native voice, four source slots, band-limited wavetable and analog playback respond to notes, automation and recall. | 6-12 |
| S2 | Modulation and routing | S1 | Validate the modulation graph, filters, macros, buses and their editors under parameter changes and voice stealing. | 6-12 |
| S3 | Sound construction | S2 | Edit wavetables and independently test sample, multisample, granular, spectral, additive and FM/PM engines. | 14-26 |
| S4 | Synth performance and sound design | S3, D6 | Play patterns through real effects. Convert an authorized description into a validated patch, hear it and refine it. | 10-20 |
| S5 | Sound library and release | S4 | Approve the first 100 distinct patches by ear. Expand to 1,000 with comparable checks and publish the compatibility record locally. | Ongoing |
| X1 | Songwriting depth | D4 | Improvise a scene performance, commit it to the arrangement and regenerate one accompaniment part without changing the others. | Estimate later |
| X2 | Recording and studio editing | D5 | Record a band, comp linked multi-mic takes, align a vocal and recover the untouched session. | Estimate later |
| X3 | Mastering and exchange | D5 | Approve linked mixes and revisions with matched reference levels, deliver interoperable stems and verify an album sequence. | Estimate later |
| X4 | Scoring, live performance and space | X2, X3 | Sync cues to picture, print score parts, test fail-safe playback and validate optional spatial deliverables independently. | Estimate later |

## The nine synth phases

S1 covers foundation and core wavetable synthesis. S2 owns modulation and routing. S3 delivers the wavetable editor and additional methods. S4 handles effects, sequencing and authorized sound design. S5 curates content, profiles performance and verifies release readiness.

S1-S4 represent roughly 36-70 focused engineer-weeks before the full preset library. Estimate S5 using the time needed to design, audition and revise the first ten patches. At that point compare throughput against the 100-patch review and the full 1,000-patch goal.

**Staffing**  
One engineer should preserve the order D1-D7, then S1-S5, then the X extensions. On a team, a second engineer can prototype X1 after D4 and later extensions after their stated dependencies. All work shares release tests.
