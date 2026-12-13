# Vortex development handoff

The owner completed plan review and requested implementation. The Vortex 0.2.1 personal preview is at source checkpoint 490a195. Start with [the quick guide](START-HERE.md), [results](PROGRESS.md), [current gaps](KNOWN_ISSUES.md) and [remaining tasks](TASKS.md). The review PDF captures the earlier planning phase.

## Keep separate

Work only in this project. Never inspect, copy, scan or migrate the original project. The development folder is Vortex-Astra. Windows title, executable, product metadata and About use Vortex. There is no dedicated FL integration. Preserve user projects, recording files, safe copies and local registrations. Keep all third-party binary artifacts local.

## Use this build

Launch out/Vortex/Vortex.exe from the entire portable folder. Audio starts with output only. User data goes to StudioData beside that executable. The separate ZIP can be extracted to a fresh writable folder. It contains the tested assets and no StudioData. Check the [manifest](out/Vortex/Files.csv) and [notices](out/Vortex/Notices).

## Build and repeat the checks

Use PowerShell 7 at the repository root, MSVC x64 with the Windows SDK and Visual Studio CMake and Ninja tooling. Read scripts/build.ps1 and scripts/setup.ps1 for exact pins. The scripts retrieve and verify missing dependencies. Preserve locked hashes.

```powershell
git status --short
git log -4 --oneline
./scripts/build.ps1 -Config Debug -Jobs 4 -Test
./scripts/build.ps1 -Config Release -Jobs 4 -Test
$root = (Get-Location).Path
$exe = Join-Path $root 'build\Release\Vortex.exe'
$views = Join-Path $root 'build\Release\views'
$preview = Start-Process -FilePath $exe -WindowStyle Hidden -ArgumentList '--screens', ('"'+$views+'"') -PassThru -Wait
if ($preview.ExitCode -ne 0) { throw 'Snapshot generation failed' }
./scripts/package.ps1 -Name Vortex-new
./scripts/archive.ps1 -Name Vortex-new
```

Pick a fresh package name each time. Packaging intentionally refuses to overwrite an existing folder. Results are in build/Debug/verification and build/Release/verification. Require bank.txt, results.txt and interface.txt with nonzero counts. Compare them with the [reported evidence](docs/Verification.md).

The GUI executable has hidden test modes. Pass an absolute, separate output folder as the second argument. Use Start-Process with -WindowStyle Hidden, -Wait and -PassThru to check the exit code. Run --host with a third argument of bank, then --verify and --gui-test. These three checks have been repeated on the portable build with results under build/package-qa. The optional --device-check runs a short callback test on default stereo output, clears the audio going to the speakers and requests no input. The optional --native-session takes an output folder and two explicitly trusted absolute paths, first an installed VST3 instrument and then an effect. These third-party binaries remain external.

## Resume

The original backup of this repository is local/checkpoints/plan-a5b6c85.bundle. The earlier 0.2.0 portable snapshot is preserved under local/checkpoints. Keep the project local. Re-run the [tests](TESTING.md) on changes, maintain independent commits and document actual failures. Prioritize data safety, timing, device interaction and the first complete musician session before marking D1 through D4 accepted. Proceed through the remaining workstation requirements before the full Singularity instrument.
