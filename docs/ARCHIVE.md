# Restore a Vortex edition

[Edition history](../CHANGELOG.md) · [Private drafts](https://github.com/MarkCopeland8889/Vortex/releases) · [File inventory](editions.json) · [Source tags](https://github.com/MarkCopeland8889/Vortex/tags)

The Git repository holds the source, design, tests and development history. Each archived edition also has a **draft** containing a Windows x64 package, change notes and a SHA-256 checksum. Access requires the owner account. Keep the drafts private. A normal Git clone only brings down the source history.

## Restore the current build

Use the draft for **0.5.0** in the private releases list. Extract the full ZIP to a new writable folder, keep the contents of `Vortex` together and start `Vortex.exe`. Use [Start here](../START-HERE.md) for session controls.

Alternatively, from a checkout of **main** with Python 3.11 or newer and the GitHub CLI signed in to the owner account, run the command for the edition you want.

```powershell
python scripts/restore-edition.py 0.5.0
python scripts/restore-edition.py 0.4.0
python scripts/restore-edition.py 0.3.2-preview
python scripts/restore-edition.py singularity-study
```

The tool prints the path of the verified ZIP. Full packages stay in `local/editions/assets`. Reconstructed packages go to `local/editions/restored`. It never launches an app or opens a song. It refuses to overwrite a conflicting file. Use `--offline` with a populated cache, `--cache` to supply a different directory of downloaded files, or `--output` for a separate reconstruction folder. A shared-library restore uses approximately 3.6 GB before extraction. The cache is reusable.

## What each archive contains

| Editions | Stored on GitHub | How to verify |
| --- | --- | --- |
| 0.1.0 | Repacked command-line host, original effects bank and notices | ZIP checksum and 100-processor host check |
| 0.2.0 | Repacked playable preview | 120 original manifest entries plus the manifest |
| 0.2.1 and 0.5.0 | Complete original portable ZIPs | Original ZIP size and checksum |
| 0.3.0, 0.3.1, 0.3.2, 0.3.3 and 0.4.0 | Edition ZIP and unchanged shared library in 0.5.0 | Reconstructed ZIP matches the original byte for byte |
| 0.3.0-preview and 0.3.2-preview | Early executable, edition files and unchanged shared library in 0.5.0 | Every restored file checked against the surviving manifest |
| Singularity study | Standalone instrument, tests, generated listening clips and notes | Repacked ZIP checksum |

The shared library consists of **7,192 identical files** in the `Vortex/Sounds` and `Vortex/Processors` folders. Keep the 0.5.0 draft and its full package intact. The restore tool reads the original ZIP directory and puts the compressed records back in the order used by each release. Preview folders had no surviving original ZIP, so their checks cover file contents.

**Manual recovery** works without Python. Extract the chosen edition into a new folder and copy only `Sounds` and `Processors` from the extracted 0.5.0 folder into the edition's `Vortex` folder. Its own executable, supporting files, notices and `Files.csv` must stay together. The separate `Archive` folder is for reconstruction. Use the script when you need the original ZIP checksum.

## Boundaries

The archive covers the independent Windows project from its first recorded host through 0.5.0, including the standalone study. There is no earlier numbered edition in this source history. Development checkpoints use their original Git dates. Tags identify the recorded source checkpoints. The two preview labels distinguish same-version builds recovered from verification folders.

The included demo songs and generated listening examples belong to the application. Personal sessions, recordings, registrations, browser data, credentials, caches, local dependency checkouts and intermediate build files stay outside this archive. Local links to `out/` in earlier engineering notes refer to the extracted packages. The [dependency inventory](../DEPENDENCIES.md) and [third-party notices](../LICENSES.md) remain applicable. No public license is granted for original Vortex work.

[GitHub private access](https://docs.github.com/en/repositories/creating-and-managing-repositories/about-repositories) lets the owner read and retrieve the files. Keep collaborators and invitations empty, GitHub Pages off and Actions disabled. Never publish a draft, enable public downloads or change visibility as part of archiving an edition.
