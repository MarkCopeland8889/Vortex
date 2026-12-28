"""Offline regression tests for private archiving. No live writes or credentials."""
import copy
import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch
import zipfile

import private_archive as archive


class PrivacyTests(unittest.TestCase):
    def setUp(self):
        self.responses = {
            "user": dict(id=archive.OWNER_ID, login=archive.OWNER),
            archive.API: dict(id=archive.REPO_ID, owner=dict(id=archive.OWNER_ID),
                              full_name=archive.REPO, private=True, visibility="private",
                              permissions=dict(admin=True), has_pages=False, license=None),
            archive.API + "/collaborators": [dict(id=archive.OWNER_ID)],
            archive.API + "/invitations": [],
            archive.API + "/actions/permissions": dict(enabled=False),
        }

    def test_access_changes_stop_archiving(self):
        with patch.object(archive, "api", side_effect=self.responses.__getitem__):
            archive.guard()
            for field, value in [("private", False), ("visibility", "public"), ("has_pages", True),
                                 ("id", 0), ("license", {"name": "Other"})]:
                with self.subTest(field=field), patch.dict(self.responses[archive.API], {field: value}):
                    with self.assertRaises(ValueError):
                        archive.guard()
            for path, value in [("user", dict(id=0, login="other")),
                                (archive.API + "/collaborators", [dict(id=archive.OWNER_ID), dict(id=2)]),
                                (archive.API + "/invitations", [dict(id=1)]),
                                (archive.API + "/actions/permissions", dict(enabled=True))]:
                with self.subTest(path=path), patch.dict(self.responses, {path: value}):
                    with self.assertRaises(ValueError):
                        archive.guard()

    def test_asset_integrity_and_draft(self):
        item = json.loads(archive.INDEX.read_text(encoding="utf8"))["editions"]["0.5.0"]
        asset = dict(id=item["asset_id"], name=item["name"], size=item["size"],
                     state="uploaded", digest="sha256:" + item["sha256"])
        release = dict(id=item["release_id"], draft=True, tag_name=item["tag"],
                       author={"id": archive.OWNER_ID}, html_url=item["draft_url"],
                       body=item["sha256"], assets=[asset])
        archive.verify_asset(release, item)
        for obj, key, val in [(release, "draft", False), (release, "tag_name", "other"),
                              (release, "assets", [asset, asset]), (asset, "state", "starter"),
                              (asset, "id", 0), (asset, "digest", "bad"), (asset, "size", 0)]:
            with self.subTest(key=key), patch.dict(obj, {key: val}):
                with self.assertRaises(ValueError):
                    archive.verify_asset(release, item)

    def test_forbidden_payloads(self):
        with TemporaryDirectory() as tmp, patch.object(archive, "ROOT", Path(tmp).resolve()):
            folder = archive.ROOT / "out"
            folder.mkdir()
            package = folder / "Vortex-1.2.3-Windows-x64.zip"
            for name in ("StudioData/Recent.txt", "Examples/UserSong.vtxsong", "Sounds/../song.wav",
                         "Sounds/.env", "Processors/WebProfile/Cookies", "Sounds/Recordings/take.wav"):
                with self.subTest(name=name):
                    with zipfile.ZipFile(package, "w") as z:
                        z.writestr("Vortex/" + name, b"x")
                    with self.assertRaisesRegex(ValueError, "unexpected package entry"):
                        archive.inspect_zip(package, "1.2.3")

    def test_future_draft_and_interrupted_upload(self):
        sha = "0" * 40
        v, tag = "1.2.3", "v1.2.3"
        state = {"tags": {}, "releases": {}, "uploads": 0}
        item = dict(version=v, name="Vortex-1.2.3-Windows-x64.zip", size=99, sha256="1" * 64)
        package = Path(item["name"])
        doc = {"repository": archive.REPO, "editions": {}}

        def endpoint(path, post=None):
            if path in self.responses:
                return self.responses[path]
            if path.endswith("/commits/main"):
                return {"sha": sha}
            if path.endswith("/git/refs"):
                self.assertEqual(post, {"ref": "refs/tags/" + tag, "sha": sha})
                self.assertFalse(state["tags"])
                state["tags"][tag] = {"name": tag, "commit": {"sha": sha}}
                return {"object": {"sha": sha}}
            if path.endswith("/releases"):
                self.assertTrue(post["draft"])
                self.assertFalse(state["releases"])
                state["releases"][tag] = dict(**post, id=9, author={"id": archive.OWNER_ID},
                                               html_url="owner-draft", assets=[])
                return state["releases"][tag]
            if path.endswith("/releases/9"):
                return state["releases"][tag]
            if "?per_page=" in path:
                return list(state[path.split("?")[0].split("/")[-1]].values())
            self.fail("Unexpected request " + path)

        def command(*args):
            if args[0] == "git":
                return {"--show-current": "main", "--porcelain": "", "HEAD": sha,
                        "HEAD:CMakeLists.txt": "project(Vortex VERSION 1.2.3 LANGUAGES CXX)",
                        "HEAD:docs/releases/1.2.3.md": "# New edition\n\nRelease details",
                        "HEAD:CHANGELOG.md": v}[args[-1]]
            self.assertEqual(args, ("gh", "release", "upload", tag, str(package),
                                    "--repo", "github.com/" + archive.REPO))
            state["uploads"] += 1
            if state["uploads"] == 1:
                raise ValueError("connection interrupted")
            state["releases"][tag]["assets"].append(
                dict(id=10, state="uploaded", name=item["name"], size=99, digest="sha256:" + "1" * 64))

        with TemporaryDirectory() as tmp, patch.object(archive, "INDEX", Path(tmp) / "editions.json"), \
                patch.object(archive, "api", side_effect=endpoint), \
                patch.object(archive, "command", side_effect=command), patch("builtins.print"):
            with self.assertRaisesRegex(ValueError, "connection interrupted"):
                archive.add(doc, package, copy.copy(item))
            self.assertFalse(archive.INDEX.exists())
            archive.add(doc, package, copy.copy(item))
            self.assertEqual(json.loads(archive.INDEX.read_text())["editions"][v]["asset_id"], 10)
            with self.assertRaises(ValueError):
                archive.add(doc, package, copy.copy(item))
            self.assertEqual(state["uploads"], 2)


if __name__ == "__main__":
    unittest.main()
