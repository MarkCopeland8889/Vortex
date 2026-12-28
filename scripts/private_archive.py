"""Check or extend the owner's private Vortex archive. Never publish a release."""
import argparse
import csv
import hashlib
import io
import json
import os
from pathlib import Path
import re
import stat
import subprocess
import zipfile

ROOT = Path(__file__).resolve().parents[1]
INDEX = ROOT / "docs" / "editions.json"
OWNER = "MarkCopeland8889"
REPO = OWNER + "/Vortex"
API = "repos/" + REPO
OWNER_ID, REPO_ID = 208320342, 1515649339
ALLOWED = re.compile(
    r"Vortex/(?:Vortex\.exe|sfizz\.dll|libwinpthread-1\.dll|Start here\.txt|Sound catalog\.csv|"
    r"Files\.csv|(?:Airwindows|Notices|Previews|Checks)/[^/]+|(?:Sounds|Processors)/.+|"
    r"Examples/(?:(?:Library|Violet Hours|Surge|Singularity05)\.(?:wav|vtxsong)|score\.mid))"
)
BLOCKED = re.compile(
    r"(?i)(?:^|/)(?:StudioData|WebProfile|Recordings|Projects|Recovery|Cookies|Credentials|"
    r"Login Data|\.env.*|\.git|\.ssh|Secrets?\.json)(?:/|$)|\.(?:pfx|p12|pem|dmp|kdbx)$"
)


def check(ok, reason):
    if not ok:
        raise ValueError(reason)


def read_version(s):
    check(re.fullmatch(r"[0-9]+\.[0-9]+\.[0-9]+", s), "Expected a version like 0.5.1")
    return s


def digest(f):
    return hashlib.file_digest(f, "sha256").hexdigest()


def inspect_zip(path, version):
    """Verify the exact portable manifest and all payloads before any network write."""
    read_version(version)
    check(path.is_file() and not path.is_symlink() and path.resolve().parent == ROOT / "out",
          "Use a new portable ZIP directly under out/")
    check(path.name == f"Vortex-{version}-Windows-x64.zip" and path.stat().st_size < 2**31,
          "Check package version or size")
    with path.open("rb") as stream:
        total = digest(stream)
    with zipfile.ZipFile(path) as z:
        names = set()
        for entry in z.infolist():
            name = entry.filename
            check(ALLOWED.fullmatch(name) and not BLOCKED.search(name)
                  and not stat.S_ISLNK(entry.external_attr >> 16)
                  and not any(c in name for c in "\\:")
                  and all(part and part == part.rstrip(" .") for part in name.split("/"))
                  and name.casefold() not in names, f"Review unexpected package entry {name}")
            names.add(name.casefold())
        raw = z.read("Vortex/Files.csv")
        rows = list(csv.DictReader(io.StringIO(raw.decode("utf-8-sig"))))
        manifest = {"Vortex/" + r["Path"].replace("\\", "/"): r for r in rows}
        check(len(rows) == len(manifest) == len(names) - 1
              and set(manifest) | {"Vortex/Files.csv"} == set(z.namelist())
              and "Vortex/Vortex.exe" in manifest
              and any(k.startswith("Vortex/Notices/") for k in manifest)
              and sum(k.startswith("Vortex/Airwindows/") for k in manifest) == 100,
              "Incomplete or inconsistent portable manifest")
        for name, row in manifest.items():
            with z.open(name) as f:
                check(z.getinfo(name).file_size == int(row["Size"])
                      and digest(f) == row["SHA256"].lower(), f"Failed verification for {name}")
    return dict(version=version, name=path.name, size=path.stat().st_size, count=len(names),
                sha256=total, exe=manifest["Vortex/Vortex.exe"]["SHA256"].lower(),
                manifest=hashlib.sha256(raw).hexdigest())


def command(*args, data=None):
    result = subprocess.run(args, cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                            input=data, env={**os.environ, "GH_PROMPT_DISABLED": "1",
                                             "GH_HOST": "github.com", "GIT_TERMINAL_PROMPT": "0"})
    if result.returncode:
        message = re.sub(r"https?://\S+\?\S+", "[URL]", result.stderr.decode(errors="replace"))
        raise ValueError(f"{args[0]} {args[1]} failed. {message[:350]}")
    return result.stdout.decode("utf-8").strip()


def api(endpoint, post=None):
    args = ["gh", "api", "--hostname", "github.com", endpoint]
    if post is not None:
        args.extend(["--input", "-"])
    return json.loads(command(*args, data=json.dumps(post).encode() if post else None))


def guard():
    project = api(API)
    actor = api("user")
    check((actor["id"], actor["login"]) == (OWNER_ID, OWNER)
          and (project["id"], project["owner"]["id"], project["full_name"]) == (REPO_ID, OWNER_ID, REPO)
          and project["private"] and project["visibility"] == "private"
          and project["permissions"]["admin"] and not project["has_pages"]
          and project["license"] is None, "Wrong owner, repository, visibility or license")
    check([c["id"] for c in api(API + "/collaborators")] == [OWNER_ID]
          and not api(API + "/invitations") and not api(API + "/actions/permissions")["enabled"],
          "Check collaborators, pending invitations or Actions before archiving")


def pages(endpoint):
    page = 1
    while True:
        batch = api(f"{API}/{endpoint}?per_page=100&page={page}")
        yield from batch
        if len(batch) < 100:
            break
        page += 1


def verify_asset(release, item):
    check(release["draft"] and release["tag_name"] == item["tag"]
          and release["author"]["id"] == OWNER_ID and release["id"] == item["release_id"]
          and release["html_url"] == item["draft_url"] and len(release["assets"]) == 1
          and item["sha256"] in (release["body"] or ""), f"Check draft {item['tag']}")
    asset = release["assets"][0]
    check(asset["id"] == item["asset_id"] and asset["state"] == "uploaded"
          and asset["name"] == item["name"] and asset["size"] == item["size"]
          and asset["digest"] == "sha256:" + item["sha256"], f"Check file for {item['tag']}")


def verify_inventory(editions, pending=None):
    guard()
    tags = {t["name"]: t["commit"]["sha"] for t in pages("tags")}
    releases = {}
    for release in pages("releases"):
        tag = release["tag_name"]
        check(release["draft"] and tag not in releases, f"Unexpected release state for {tag}")
        releases[tag] = release
    indexed = {s["tag"] for s in editions.values()}
    check(len(indexed) == len(editions) and (set(releases) | set(tags)) <= (indexed | {pending}),
          "Unindexed version on GitHub. Reconcile its draft and tag first.")
    for key, item in editions.items():
        tag = item["tag"]
        check(key == item["version"] and tags.get(tag) == item["commit"]
              and tag in releases, f"Check version or tag for {key}")
        if "base" in item:
            check("base" not in editions[item["base"]], "Invalid library dependency")
        verify_asset(releases[tag], item)
    print(f"Verified {len(editions)} private drafts, source tags and asset checksums. Owner access only.")
    return tags, releases


def add(document, package, item):
    """Only tag a reviewed commit already present on private main. Reruns never overwrite."""
    v = item["version"]
    tag = "v" + v
    entries = document["editions"]
    check(v not in entries, "Already archived. Use --verify.")
    check(command("git", "branch", "--show-current") == "main"
          and not command("git", "status", "--porcelain"), "Use a clean, committed main branch")
    sha = command("git", "rev-parse", "HEAD")
    cmake = command("git", "show", "HEAD:CMakeLists.txt")
    check(f"project(Vortex VERSION {v} " in cmake, "Check the source version")
    notes = command("git", "show", f"HEAD:docs/releases/{v}.md")
    first, _, body = notes.partition("\n")
    check(first.startswith("# ") and first[2:].strip() and body.strip(), "Add a title and change notes")
    check(v in command("git", "show", "HEAD:CHANGELOG.md"), "Missing edition history")
    title = f"Vortex {v} | {first[2:].strip()}"
    text = (body.strip() + f"\n\n[Source at {sha[:7]}](https://github.com/{REPO}/tree/{tag})"
            + f"\n\nAsset SHA-256 `{item['sha256']}`\n\nPrivate Windows x64 archive. "
            "No public distribution or license grant for original Vortex work. "
            "Bundled third-party notices remain in effect.")
    tags, releases = verify_inventory(entries, pending=tag)
    check(api(API + "/commits/main")["sha"] == sha and tags.get(tag, sha) == sha,
          "Private main or the remote tag points elsewhere")
    if tag not in tags:
        ref = api(API + "/git/refs", {"ref": "refs/tags/" + tag, "sha": sha})
        check(ref["object"]["sha"] == sha, "Unexpected remote tag")
    draft = releases.get(tag)
    if draft is None:
        draft = api(API + "/releases", dict(tag_name=tag, target_commitish=sha, draft=True,
                                             name=title, body=text))
    check(draft["draft"] and draft["author"]["id"] == OWNER_ID and draft["tag_name"] == tag
          and draft["name"] == title and draft["body"] == text, "Conflicting draft")
    if not draft["assets"]:
        guard()
        command("gh", "release", "upload", tag, str(package), "--repo", "github.com/" + REPO)
    draft = api(API + "/releases/" + str(draft["id"]))
    check(len(draft["assets"]) == 1, "Check incomplete or duplicate uploads")
    item.update(tag=tag, commit=sha, draft_url=draft["html_url"], release_id=draft["id"],
                asset_id=draft["assets"][0]["id"])
    verify_asset(draft, item)
    entries[v] = item
    verify_inventory(entries)
    INDEX.write_text(json.dumps(document, indent=2) + "\n", encoding="utf-8", newline="\n")
    print("Review and commit the updated docs/editions.json. The build is a private draft.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    action = parser.add_mutually_exclusive_group(required=True)
    action.add_argument("--verify", action="store_true", help="Read-only check of the live private archive")
    action.add_argument("--check", metavar="VERSION", help="Verify a complete portable ZIP locally")
    action.add_argument("--add", metavar="VERSION", help="Archive a reviewed, previously pushed edition")
    args = parser.parse_args()
    try:
        document = json.loads(INDEX.read_text(encoding="utf-8"))
        check(document["repository"] == REPO and document["editions"], "Invalid edition inventory")
        if args.verify:
            verify_inventory(document["editions"])
            return
        version = read_version(args.check or args.add)
        package = ROOT / "out" / f"Vortex-{version}-Windows-x64.zip"
        item = inspect_zip(package, version)
        existing = document["editions"].get(version)
        if existing:
            known = existing.get("original", existing)
            check(all(known.get(k) == value for k, value in item.items()), "Archive differs from inventory")
        print(f"Verified {item['count']:,} files in {item['name']} ({item['sha256']})")
        if args.add:
            add(document, package, item)
    except (OSError, ValueError, KeyError, zipfile.BadZipFile) as exc:
        parser.exit(1, f"Archive check stopped. {exc}\n")


if __name__ == "__main__":
    main()
