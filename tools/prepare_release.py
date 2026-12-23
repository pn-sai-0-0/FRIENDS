#!/usr/bin/env python3
"""Stage the two matching runtime files from the December 2026 release ZIP."""
import argparse
from hashlib import sha256
from pathlib import Path
import shutil
import tempfile
from zipfile import ZipFile

ROOT = Path(__file__).resolve().parents[1]
FILES = {
    "FRIENDS.exe": (346112, "4e2c24dc115e5bcb47051822dc21fdf6c48beda8ee25c8c6bb066dabc774f493"),
    "Beach.dat": (204594984, "04888630bc912352e683eb8f6ae16908a4d2b5f0ba494561bcf3571bc6e801a4"),
}

def digest(path):
    h = sha256()
    with path.open("rb") as handle:
        for block in iter(lambda: handle.read(1024 * 1024), b""):
            h.update(block)
    return h.hexdigest()

def matches(path, expected):
    return path.is_file() and path.stat().st_size == expected[0] and digest(path) == expected[1]

def run(archive):
    with tempfile.TemporaryDirectory(prefix=".stage-release-", dir=ROOT) as tmp:
        staging = Path(tmp)
        with ZipFile(archive) as z:
            for name, expected in FILES.items():
                info = z.getinfo("FRIENDS/" + name)
                if info.file_size != expected[0]:
                    raise ValueError(f"Incompatible release: {name} size mismatch")
                with z.open(info) as source, (staging/name).open("wb") as target:
                    shutil.copyfileobj(source, target)
                if not matches(staging/name, expected):
                    raise ValueError(f"Incompatible release: {name} checksum mismatch")
                if (ROOT/name).exists() and not matches(ROOT/name, expected):
                    raise ValueError(f"{name} already exists with different bytes. Move it aside to preserve it.")
        for name, expected in FILES.items():
            if not (ROOT/name).exists():
                (staging/name).replace(ROOT/name)
            print(f"Verified {name} ({expected[0]:,} bytes)")
    print("Ready. Both runtime files are in the repository root.")

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("archive", type=Path, help="Path to the original Windows release ZIP")
    args = parser.parse_args()
    try:
        run(args.archive)
    except (OSError, ValueError, KeyError) as error:
        parser.exit(1, f"Error: {error}\n")
