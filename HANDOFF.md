# Vortex development handoff

## Independent Singularity study

Read [the listening guide](singularity/README.md) and [the new evidence ledger](docs/SingularityStudy.md). The authorized flagship work has a private test instrument under singularity with a separate CMake entry. Start build/Singularity/Vortex.exe only when a listening session is wanted. Keep the running DAW, its user data and older previews separate. No 0.4 project understands the study format. Continue with workstation D5 through D7, listening review and isolated DSP tests. Never report a native slot, a model session or an accepted bank from study tests.

The owner completed plan review and requested implementation. The Vortex 0.4.0 personal preview is at application source checkpoint 44a1e8e. The previous 0.3.3 preview stays separate. Start with [the quick guide](START-HERE.md), [results](PROGRESS.md), [current gaps](KNOWN_ISSUES.md) and [remaining tasks](TASKS.md). The review PDF captures the earlier planning phase.

## Keep separate

Work only in this project. Never inspect, copy, scan or migrate the original project. The development folder is Vortex-Astra. Windows title, executable, product metadata and About use Vortex. There is no dedicated FL integration. Preserve user projects, recording files, safe copies and local registrations. Keep all third-party binary artifacts local.

## Use this build

Launch [Vortex 0.4.0](out/Vortex-0.4.0/Vortex.exe) from the full writable portable folder. Audio starts with output only. Local data and user plug-in registrations start fresh beside this executable. The ZIP also excludes StudioData. Use Scan plug-ins to register trusted third-party instruments. Open 0.3.3 projects in that earlier build. See the [manifest](out/Vortex-0.4.0/Files.csv), [notices](out/Vortex-0.4.0/Notices) and [test procedure](TESTING.md).

## Build and repeat the checks

Use PowerShell 7 at the repository root, MSVC x64 with the Windows SDK and Visual Studio CMake and Ninja tooling. Use Python 3.11 or newer. Read scripts/build.ps1, scripts/setup.ps1, scripts/webview.ps1 and scripts/instruments.lock.json for pins. Only the Browser tab and browser checks require the Microsoft Edge WebView2 Runtime. The build links the x64 loader statically. Keep StudioData/WebProfile out of archives and source control. Git for Windows supplies the shell for the private LSP build. The scripts retrieve and verify missing dependencies. Preserve locked hashes.

```powershell
git status --short
git log -4 --oneline
./scripts/build.ps1 -Config Debug -Jobs 4 -Test
./scripts/build.ps1 -Config Release -Jobs 4 -Test
python scripts/instruments.py
if ($LASTEXITCODE) { throw 'Instrument staging failed' }
./scripts/lsp.ps1
python scripts/stock.py
if ($LASTEXITCODE) { throw 'VST3 staging failed' }
$root = (Get-Location).Path
$exe = Join-Path $root 'build\Release\Vortex.exe'
$reports = Join-Path $root 'build\Release\verification'
foreach ($flag in @('--live-editor','--stock','--sounds','--library-test','--browser-test')) {
    $report = Start-Process -FilePath $exe -WindowStyle Hidden -ArgumentList $flag, ('"'+$reports+'"') -PassThru -Wait
    if ($report.ExitCode -ne 0) { throw "Failed $flag" }
}
$views = Join-Path $root 'build\Release\views'
$preview = Start-Process -FilePath $exe -WindowStyle Hidden -ArgumentList '--screens', ('"'+$views+'"') -PassThru -Wait
if ($preview.ExitCode -ne 0) { throw 'Snapshot generation failed' }
./scripts/package.ps1 -Name Vortex-new
# The archive script also refuses to overwrite an existing versioned ZIP.
./scripts/archive.ps1 -Name Vortex-new
```

Pick a fresh package name each time. Packaging intentionally refuses to overwrite an existing folder. Results are in build/Debug/verification and build/Release/verification. Require bank.txt, results.txt, interface.txt, performance.txt, release04.txt, live-editor.txt, library.txt, browser.txt, sounds.txt and stock.txt to have current passes. The stock report must pass 200 entries. Verify a staged folder again with python scripts/manifest.py Vortex-new. Compare them with the [reported evidence](docs/Verification.md).

The GUI executable has hidden test modes. Pass an absolute, separate output folder as the second argument. Use Start-Process with -WindowStyle Hidden, -Wait and -PassThru to check the exit code. Run --host with a third argument of bank, then --verify, --gui-test, --performance-test and --release-test. Also run --rehearse and --reopen04 as separate processes in the same disposable output directory. Run the clean checks against the extracted ZIP. See [results](docs/Verification.md) for exact folders. The optional --splice-test checks the public website with a dedicated browser profile in the test directory. It needs network access. Use separate output folders for repeated runs. The optional --device-check runs a short callback test on default stereo output, lists the driver sizes, subdivides the Direct pass into 32-sample blocks, outputs silent frames for this test and requests no input. The optional --native-session takes an output folder and two explicitly trusted absolute paths, first an installed VST3 instrument and then an effect. These third-party binaries remain external.

## Resume

Use --vital-test and --vital-reopen as described in [Testing](TESTING.md) with a trusted local registration directory. Recheck failure isolation before changing live renderer or slot handling. The original Vital dropout was reproduced in the sustained-note fixture. The specific reason for a missing registration in the reported song remains uncertain.

Since 0.3.2, stopped timing edits keep the current renderer and mark edited tracks for preparation on Play or Record. Use --performance-test for edge drags, control gestures, MIDI recording and channel isolation. Run --live-editor after a plug-in change. Preserve the parameter ID adjustments when importing new saves. Keep a saved copy before opening projects in earlier builds. Measure real device latency separately from internal block size.

The original backup of this repository is local/checkpoints/plan-a5b6c85.bundle. The earlier 0.2.0 portable snapshot is preserved under local/checkpoints. Keep the project local. Re-run the [tests](TESTING.md) on changes, maintain independent commits and document actual failures. Prioritize data safety, timing, device interaction and the first complete musician session before marking D1 through D4 accepted. Proceed through the remaining workstation requirements before the full Singularity instrument.
