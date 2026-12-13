# Review hold

The latest instruction is to finish planning and stop so Mark can review. Do not build, launch, activate providers or modify the app until Mark resumes development. Never access the original project, including after approval. Dedicated FL integration was explicitly dropped. No FL edition or plug-ins are prerequisites. Use original native instant-preset and insert-recorder tools.

## Application name

The application is **Vortex**. `Vortex-Astra` is the folder name only. After approval, update the prototype’s `getApplicationName()` in `src/Main.cpp`, the CMake target, test commands and Windows product metadata together. Verify `Vortex.exe`, the title bar, About panel and any shortcut. Keep an independent internal application ID and storage roots. The paths below identify the frozen experimental build only.

## Before a future authorized implementation session

1. Read [review](REVIEW.md), [scope](PROJECT_SPEC.md), [D1 queue](TASKS.md), [status](PROGRESS.md), [issues](KNOWN_ISSUES.md), [verification](docs/Verification.md) and [coverage](docs/Coverage.md).
2. Stay in this directory. Run `git status --short` and `git log -3 --oneline`. The frozen experiment is bc7dbb2. There is no prior project baseline. Preserve unrelated changes. Follow the safety and isolation instructions in AGENTS.md.
3. Complete D1 items in order. Give the product its confirmed name, retire the dedicated FL code and keep the selected open-source effects. Reconcile Debug linking and package provenance.
4. Existing candidate commands from repository root after approval are `./scripts/build.ps1 -Config Release` and `./scripts/build.ps1 -Config Debug`. They may download locked dependencies. The resulting executable under build/<configuration>/VortexAstra.exe currently has test modes only. It is not a studio GUI.
5. The console-equivalent check is `& 'build/Release/VortexAstra.exe' --host "$PWD/build/Release/verification" bank` on Windows. Wait for the process and inspect verification/bank.txt. GUI executables can return to the shell before exit. A registration for --verify in the initial CMake file does not by itself implement that test. Require a nonzero assertion count and real fixture output before trusting CTest. Never run the retired FL experiment. It remains in the frozen source pending removal.
6. Maintain source, docs, evidence columns and stable commits together from that point. Do not publish or add automatic external credentials.

The plan is in [Vortex-Plan.pdf](Vortex-Plan.pdf). The detailed instructions are also authored as Markdown. The supplement in docs/briefs preserves the functional parts of the three supplied briefs, with legacy startup and execution directions excluded.
