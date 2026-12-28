"""Restore a complete Vortex archive from the owner's private GitHub drafts.

Requires Python 3.11+ and, for uncached assets, GitHub CLI signed in to the owner.
Never executes or extracts an application. Caches and outputs stay below local/
unless explicitly redirected. No personal StudioData is required.
"""
import argparse
import csv
import hashlib
import io
import json
from pathlib import Path, PurePosixPath
import shutil
import subprocess
import tempfile
import zipfile

ROOT = Path(__file__).resolve().parents[1]
INDEX = ROOT / "docs" / "editions.json"
REPO = "MarkCopeland8889/Vortex"
BLOCK = 2 * 1024 * 1024


def require(condition, message):
    if not condition:
        raise ValueError(message)


def digest(path):
    with path.open("rb") as f:
        return hashlib.file_digest(f, "sha256").hexdigest()


def valid(path, spec):
    return (path.is_file() and not path.is_symlink()
            and path.stat().st_size == spec["size"] and digest(path) == spec["sha256"])


def local_name(name):
    require(PurePosixPath(name).name == name and name.endswith(".zip")
            and not any(c in name for c in "\\:"), "Invalid archive name")
    return name


def acquire(spec, cache, offline):
    name = local_name(spec["name"])
    path = cache / name
    if path.exists() or path.is_symlink():
        require(valid(path, spec), f"Existing file has the wrong digest. Check {path}")
        return path
    require(not offline, f"Missing cached asset {path}")
    cache.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=cache) as temp:
        print(f"Downloading {name} from the private archive", flush=True)
        with (Path(temp) / name).open("xb") as output:
            subprocess.run(["gh", "api", f"repos/{REPO}/releases/assets/{int(spec['asset_id'])}",
                            "-H", "Accept: application/octet-stream"], stdout=output, check=True)
        require(valid(Path(temp) / name, spec), f"GitHub asset failed verification for {name}")
        install(Path(temp) / name, path)
    return path


def install(source, target):
    # Creating a hard link is exclusive. Fall back to exclusive copy on other filesystems.
    try:
        target.hardlink_to(source)
    except FileExistsError:
        raise
    except OSError:
        with target.open("xb") as out, source.open("rb") as data:
            shutil.copyfileobj(data, out, BLOCK)


def shared_records(base, directory):
    """Reorder raw ZIP records by filename. 0.3.0 used a different collation."""
    with zipfile.ZipFile(base) as full, zipfile.ZipFile(io.BytesIO(directory)) as original:
        rows = sorted(full.infolist(), key=lambda entry: entry.header_offset)
        offsets = [entry.header_offset for entry in rows] + [full.start_dir]
        lengths = {entry.filename: (offsets[i], offsets[i+1] - offsets[i])
                   for i, entry in enumerate(rows)}
        ordered = sorted(original.infolist(), key=lambda entry: entry.header_offset)
        runs = []
        for entry in ordered:
            if entry.filename.startswith(("Vortex/Sounds/", "Vortex/Processors/")):
                start, size = lengths[entry.filename]
                if runs and runs[-1][0] + runs[-1][1] == start:
                    runs[-1][1] += size
                else:
                    runs.append([start, size])
        return iter(runs)


def restore_exact(base, edition, spec, target):
    """Reuse identical compressed ZIP records and the edition's original directory."""
    with zipfile.ZipFile(edition) as z, base.open("rb") as b, edition.open("rb") as e:
        recipe = json.loads(z.read("Archive/Restore.json"))
        require(recipe["base"] == base.name and recipe["target"] == spec["name"]
                and recipe["sha256"] == spec["sha256"], "Archive index mismatch")
        directory = z.read("Archive/Directory.bin")
        records = shared_records(base, directory)
        with target.open("xb") as out:
            for source, offset, length in recipe["parts"]:
                data = {"base": b, "edition": e}[source]
                require(offset >= 0 and 0 < length <= spec["size"], "Invalid source range")
                while length:
                    if source == "base":
                        offset, portion = next(records, (-1, 0))
                    else:
                        portion = length
                    require(0 < portion <= length, "Inconsistent shared record")
                    data.seek(offset)
                    length -= portion
                    while portion:
                        block = data.read(min(portion, BLOCK))
                        require(block, "Truncated edition data")
                        out.write(block)
                        portion -= len(block)
            require(next(records, None) is None, "Extra shared records")
            out.write(directory)
    require(valid(target, spec), "Restored ZIP differs from its original release")


def restore_preview(base, edition, spec, target):
    """A preview survived as extracted files. Use only files named by the old manifest."""
    with zipfile.ZipFile(edition) as small, zipfile.ZipFile(base) as shared, \
            zipfile.ZipFile(target, "x", zipfile.ZIP_DEFLATED, compresslevel=1) as out:
        inventory = small.read("Vortex/Files.csv")
        require(hashlib.sha256(inventory).hexdigest() == spec["manifest"], "Wrong manifest")
        rows = csv.DictReader(io.StringIO(inventory.decode("utf-8-sig")))
        out.writestr("Vortex/Files.csv", inventory)
        names = {"vortex/files.csv"}
        for row in rows:
            name = "Vortex/" + row["Path"].replace("\\", "/")
            require(not any(p in ("", ".", "..") or ":" in p for p in name.split("/"))
                    and name.casefold() not in names and "/studiodata/" not in name.casefold(),
                    f"Invalid old manifest entry {name}")
            names.add(name.casefold())
            source = shared if name.startswith(("Vortex/Sounds/", "Vortex/Processors/")) else small
            data = source.read(name)
            require(len(data) == int(row["Size"]) and hashlib.sha256(data).hexdigest()
                    == row["SHA256"].lower(), f"Mismatched preview file {name}")
            out.writestr(name, data)
        require(len(names) == spec["files"], "Incomplete preview")
    verify_preview(target, spec)


def verify_preview(path, spec):
    with zipfile.ZipFile(path) as z:
        inventory = z.read("Vortex/Files.csv")
        require(hashlib.sha256(inventory).hexdigest() == spec["manifest"]
                and len(z.infolist()) == spec["files"], "Wrong preview inventory")
        for row in csv.DictReader(io.StringIO(inventory.decode("utf-8-sig"))):
            name = "Vortex/" + row["Path"].replace("\\", "/")
            with z.open(name) as f:
                require(hashlib.file_digest(f, "sha256").hexdigest() == row["SHA256"].lower(),
                        f"File mismatch in {name}")


def restore(version, editions, cache, outdir, offline):
    spec = editions[version]
    edition = acquire(spec, cache, offline)
    if "base" not in spec:
        return edition
    original = spec.get("original")
    name = original["name"] if original else f"Vortex-{version}-Windows-x64.zip"
    target = outdir / local_name(name)
    if target.exists() or target.is_symlink():
        require(target.is_file() and not target.is_symlink(), f"Unsafe destination {target}")
        if original:
            require(valid(target, original), f"Refusing to replace {target}")
        else:
            verify_preview(target, spec)
        return target
    base = acquire(editions[spec["base"]], cache, offline)
    outdir.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=outdir) as temp:
        staged = Path(temp) / name
        if original:
            restore_exact(base, edition, original, staged)
        else:
            restore_preview(base, edition, spec, staged)
        install(staged, target)
    return target


def main():
    editions = json.loads(INDEX.read_text(encoding="utf-8"))["editions"]
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("edition", choices=sorted(editions))
    parser.add_argument("--cache", type=Path, default=ROOT / "local" / "editions" / "assets")
    parser.add_argument("--output", type=Path, default=ROOT / "local" / "editions" / "restored",
                        help="Output directory for reconstructed files. Full assets stay in the cache.")
    parser.add_argument("--offline", action="store_true", help="Use only files already in the cache")
    args = parser.parse_args()
    try:
        path = restore(args.edition, editions, args.cache, args.output, args.offline)
    except (OSError, ValueError, KeyError, zipfile.BadZipFile, subprocess.CalledProcessError) as exc:
        parser.exit(1, f"Could not verify the edition. {exc}\n")
    print("Verified", path)


if __name__ == "__main__":
    main()
