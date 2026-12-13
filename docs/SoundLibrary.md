# Vortex 0.3 sound and processor inventory

Personal Windows build, December 13, 2026. Keep the library and plug-in folders beside the executable. This build includes about 1.41 GB in Sounds and 431 MB in Processors. Files.csv identifies each installed asset by size and SHA-256. instruments.lock.json identifies each download by URL, bytes and SHA-256. This is a local evaluation package. Public redistribution and commercial clearance have not been established for the assembled package.

## Instruments in the build

Sound catalog.csv in the app folder lists bank paths, families, programs and SFZ files. The underlying instruments can contain multiple velocity layers or articulations. An entry counts a selectable patch or mapping. It does not imply a unique recording.

| Source | Material | Credit and conditions |
| --- | --- | --- |
| [FluidR3 GM](https://packages.debian.org/sid/fluid-soundfont-gm) | 189 SF2 presets, Debian 3.1-6 | Frank Wen and Toby Smithe. Retain the MIT notice in Sounds/FluidR3-LICENSE.txt. |
| [GeneralUser GS](https://github.com/mrbumpy409/GeneralUser-GS) | 287 SF2 presets, 2.0.3 | S. Christian Collins. See Sounds/GeneralUser-LICENSE.txt, including the qualifications about the individual samples. Retained for local use. |
| [Virtual Playing Orchestra](https://virtualplaying.com/virtual-playing-orchestra/) | 454 distinct SFZ paths with wave library 3.2 and both sets of 3.3 mappings. Standard has 299, Performance has 176 and 21 overlap byte for byte. | Paul Battersby and contributing sample creators. Mixed terms. Preserve Documentation/license.htm and the mapping credits. Review each component before any redistribution. |
| [Salamander Drumkit](https://sfzinstruments.github.io/drums/salamander/) | Full kit and seven section SFZ files, original archive | Alexander Holm. CC BY-SA 3.0. Original recordings and mappings retained, with attribution in Sounds/Salamander. |

The GM check rendered all 128 melodic programs once per bank and all 47 standard drum keys in each bank. It used C4 for melodic programs except contrabass, which uses C3. All 462 SFZ files parsed and reported regions. The audio test sampled the full drum kit, violin and trumpet. Individual articulation coverage, all velocity layers and long streaming sessions remain unverified. The SFZ player initializes expression and modulation to fixed values. SF2 programs use TinySoundFont's preset index. Preserve these bank versions when reopening songs.

## Tools in the build

- [Linux Studio Plugins](https://github.com/lsp-plugins/lsp-plugins/releases/tag/1.2.37) compiled from the 1.2.37 source archive with UI and VST3 for Windows x64. The scanner found 198 classes. See Processors/Linux Studio Plugins for COPYING, COPYING.LESSER and winpthreads notices. Source and local build tools are pinned in the lock file.
- [Surge XT](https://github.com/surge-synthesizer/releases-xt/releases/tag/1.3.4) 1.3.4 by the Surge Synth Team. The portable VST3 instrument and effect include their data folder and upstream license. CLAP and standalone binaries are excluded. The exact installed classes are listed in NativeCatalog.csv.
- Airwindows provides 100 effects listed in Effects.csv. The original 0.2 engine components JUCE, FST, Granite and their notices remain in use. The VST3 host processes main mono or stereo buses. Granite handles external sidechain ducking. Extra VST3 inputs and outputs are disabled.
- [TinySoundFont](https://github.com/schellingb/TinySoundFont) at a3621a1 by Bernhard Schelling and contributors handles SF2. See the MIT notice in tsf.h. [sfizz](https://github.com/sfztools/sfizz/releases/tag/1.2.3) 1.2.3 handles SFZ. See sfizz-license. These are internal playback engines.

## Sources assessed separately

SourceIndex.csv is a research index. Entries do not become installed assets just by appearing there.

- [Musical Artifacts](https://musical-artifacts.com/) returned 34 distinct results across two focused searches. Its catalog changes over time. Rights and quality vary by upload.
- [Awesome Soundfonts](https://github.com/ad-si/awesome-soundfonts) supplied 32 reference links covering software and libraries. GeneralUser GS was obtained from the maintainer. Arachno and Roland SC-55 banks remain outside this build.
- [Free Soundfonts 2019](https://archive.org/download/free-soundfonts-sf2-2019-04) listed 90 SF2 files totaling 6,833,244,640 bytes. Their archive SHA-1 values are distinct. Older versions and derivative banks may share samples. The listing supplies no collection-wide permission for the recordings. The files are inventoried individually, with alternate versions of FluidR3 and GeneralUser identified. No bulk copy was made.
- [Free Music Plugins](https://github.com/spnw/free-music-plugins) supplied 61 plugin links and one successor directory link. Its star marker records the upstream author's classification. Individual licenses still need review. Surge XT was acquired separately.

Additional SF2 files in Sounds are indexed when the sound menu opens. Only add trusted files that you have permission to use. Do not change or replace a bank in the middle of a session.
