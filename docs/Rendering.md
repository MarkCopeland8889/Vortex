# From playback to a deliverable

> The first stereo bounce must sound like the song the musician just approved. Keep every export setting inspectable.

## One rendering contract

Compile a snapshot of the selected revision. Use the same graph, tempo map, sidechain dependencies, parameter events and deterministic seeds as playback. Instantiate separate offline processors where safe. Offer a measured real-time bounce for incompatible processors or external gear. Do not silently drop an unavailable insert.

**Output.** Choose full song, cycle, selection or explicit time range, include or trim tails, export stereo mix, pre-master stems, dry tracks or selected buses. Show rate, bit depth, mono compatibility, destination, collision behavior and verification results. Write to a temporary file. Rename only after decoding and checking the result.

**Formats.** Deliver PCM WAV and lossless FLAC, 16/24-bit integers and 32-bit float WAV, plus Standard MIDI with meter and tempo. Use conversion appropriate to each format. Dither once at final integer reduction. Offer optional compressed delivery after codec review.

## Mastering checks

Measure peak, intersample peak, short-term and integrated loudness, range, DC, stereo phase and non-finite samples. Display selected delivery targets. Use gain-matched references and a dedicated monitor path. Do not apply normalization automatically or imply one loudness rule fits every destination.

## Honest stems

A nonlinear master can make the sum of separate stems differ from the approved mix. Identify the processing point in filenames. Keep a key source alive during isolated rendering. Print effect returns separately when requested. Provide the full reference mix and document why summing processed solo exports may differ.

**Acceptance**  
Use an impulse for timing, seeded music for repeatability and a long reverb decay for tails. Verify sample count, channel count, peak, labels and alignment after decoding the written files.

Further reading   [EBU R128](https://tech.ebu.ch/publications/r128) · [ITU-R BS.1770-5](https://www.itu.int/dms_pubrec/itu-r/rec/bs/R-REC-BS.1770-5-202311-I%21%21PDF-E.pdf) · [Studio One mastering](https://support.presonus.com/hc/en-us/articles/210044103-Studio-One-Do-I-have-to-mix-down-my-song-before-I-add-it-to-a-Project)

[Plan index](../README.md) · [Requirements](../docs/Coverage.md)
