# One hundred individual effects

## Native effects in 0.5

The first two entries in the picker are VORTEX EQ and VORTEX Dynamics. Both run in the native processor chain. See the [0.5 guide](Release05.md) for controls, output protection and delay. The separately counted Airwindows collection follows these entries.

> The personal collection uses 100 Airwindows Windows x64 plug-ins. The insert picker groups these processors by category. They do not represent different editions of the same host.

| Collection | Individual modules |
| --- | --- |
| Space | Galactic, Verbity, Chamber, MatrixVerb, Infinity, PocketVerbs, kPlate140, kCathedral, kChamberAR, kWoodRoom |
| Delay | TapeDelay, PurestEcho, ADT, PitchDelay, Doublelay, Echojam, SampleDelay, StarChild, NonlinearSpace, MV |
| Modulation | Chorus, ChorusEnsemble, StereoDoubler, Flutter, Tremolo, AutoPan, Vibrato, RingModulator, PhaseNudge, GalacticVibe |
| Dynamics | ButterComp2, Pressure5, Logical4, VariMu, Thunder, Pop, Pyewacket, Surge, BlockParty, PurestSquish |
| Tone | Baxandall, Air3, Parametric, EQ, FatEQ, ToneSlant, MackEQ, ResEQ, Capacitor2, PearEQ |
| Filters | Highpass2, Lowpass2, ZBandpass, ZNotch, XRegion, YHighpass, Isolator2, Infrasonic, Ultrasonic, Hermepass |
| Tape | ToTape6, FromTape, IronOxide5, ChromeOxide, TapeBias, TapeDust, TapeFat, TapeHack2, ToVinyl4, DrumSlam |
| Drive | PurestDrive, Density, Spiral2, Fracture, Tube2, HardVacuum, Mojo, BassDrive, BigAmp, GrindAmp |
| Mix | Console7Channel, Console7Buss, Channel9, BussColors4, CStrip2, MidSide, Wider, StereoFX, PurestGain, BitDualPan |
| Finish | DeBess, DeHiss, SoftGate, Gatelope, DeRez3, BitGlitter, ADClip8, ClipOnly2, Mastering, Monitoring |

**Vortex 0.2.1.** All 100 individual x64 DLLs matched the [pinned manifest](../scripts/bank.csv). Each processed 96 stereo blocks of 256 samples at 48 kHz, produced finite non-silent output and closed. The host restored and compared all exposed parameter values where available. A second fixture independently inserted, saved, reopened and processed each effect through the song renderer. See [host checks](../out/Vortex/Checks/bank.txt) and [song checks](../out/Vortex/Checks/results.txt).

**Further testing.** Listen at realistic and extreme settings. Measure mono compatibility, latency, silence, bypass transitions, independent instances and long-session stability. The packaged tests measure a short run.

**Additional tools**  
Granite is separate. A native parametric EQ, compressor with optional key input, gate, spectrum, tuner, phase correlation, utility trim, aligned delay and room reverb should be reachable without finding a particular legacy binary.

Further reading   [Airwindows downloads](https://www.airwindows.com/vsts/) · [Airwindows source](https://github.com/airwindows/airwindows) · [FST headers](https://github.com/pierreguillot/FTS)

[Plan index](../README.md) · [Requirements](../docs/Coverage.md)
