#!/usr/bin/env python3
"""Package the current commit with its pinned Box2D sources."""

import io
import subprocess
import tarfile
from pathlib import Path


root = Path(__file__).resolve().parents[1]
box2d = root / "external" / "box2d"


def git(directory, *args):
    return subprocess.check_output(["git", *args], cwd=directory)


def tree(directory, commit, prefix):
    data = git(directory, "archive", "--format=tar", "--prefix=" + prefix, commit)
    return tarfile.open(fileobj=io.BytesIO(data))


commit = git(root, "rev-parse", "HEAD").decode().strip()
revision = git(root, "rev-parse", commit + ":external/box2d").decode().strip()
version = git(root, "describe", "--tags", "--always", commit).decode().strip()
prefix = "qml-box2d-" + version.removeprefix("v").replace("/", "-")
output = prefix + ".tar.bz2"

if not (box2d / ".git").exists():
    raise SystemExit("Run 'git submodule update --init external/box2d' first.")

with tree(root, commit, prefix + "/") as plugin, \
     tree(box2d, revision, prefix + "/external/box2d/") as engine, \
     tarfile.open(output, "x:bz2") as archive:
    for source in (plugin, engine):
        for entry in source:
            if source is plugin and entry.name == prefix + "/external/box2d":
                continue  # Replace the empty submodule directory with its contents.
            archive.addfile(entry, source.extractfile(entry) if entry.isfile() else None)

print(output)
