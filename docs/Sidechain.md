# A kick that makes room for the bass

## Current workflow

Insert VORTEX Dynamics on the receiving track. Select the source using Key / Self. Use Max duck to set the maximum reduction in dB. Draw spectral ranges with Pencil range. The [0.5 guide](Release05.md) covers detector taps, overlap, envelope timing and the ceiling.

## Retained 0.4 design

The following describes the original Granite detector path. Older sessions can still adjust it under 0.4 Duck. The mixer uses the insert workflow for new sidechains.

> Add Granite to the bass. Pick Kick in the sidechain menu. Every kick hit should lower the bass briefly without mixing kick audio into the bass channel.

> Kick -> adjustable key trim -> Granite detector only
>
> Bass -> Granite program input -> limited bass -> mix

## Keep the key signal separate

Route a read-only stereo copy of the selected source to Granite's external detector. Start with a post-insert, pre-fader tap and make it explicit. Also offer post-fader behavior. Expose a separate key trim, listen button, reduction meter and source label. A dedicated key-only mode retains the trigger with no kick in the main mix.

**Make it usable.** A typical kick may never reach a limiter's ceiling at unity. Provide positive detector gain independently of the program level. Start with an adjustable 2 ms lookahead and 120 ms release as audition settings. Show actual reduction. Do not change the bass drive merely to make the detector respond.

**Protect the master.** Use Granite's internal detector at the final output with a proposed -1 dBTP ceiling, true-peak mode and adjustable gain. Keep a separate sample peak meter. Confirm true-peak behavior against independent test vectors before labeling it compliant. Keyed limiting is a creative insert.

## Align paths

Measure the plug-in's reported latency after every quality change. Align program and key at the detector, then compensate shorter parallel returns. Use bypass delay, offline preroll and tail flushing. Disable a missing key route visibly with an option to reassign it.

**Acceptance**  
Use steady bass and isolated pulses. Check silence on the bass output for key alone, measurable reduction during overlap, recovery after release, sample alignment, changed render after bypass and restored settings after reopening.

Further reading   [Granite DSP](https://github.com/epsilon-records/granite) · [Limiter manual](https://github.com/epsilon-records/granite/blob/main/docs/MANUAL.md) · [Plug-in latency](https://support.apple.com/en-ng/guide/logicpro/lgcpe11997ba/mac)

[Plan index](../README.md) · [Requirements](../docs/Coverage.md)
