# Development guide

## Platform

The game is a C/OpenGL Windows x64 application. These instructions use x86-64 Linux for the build tooling and Linux mock-host tests. They have been prepared from the released source snapshot. A native Windows build environment has not been established.

From a Debian-like Linux environment, the project uses:

- GCC and g++, GNU binutils with i386pep support, and Bash.
- Python 3, Pillow and FontTools.
- EGL/Mesa and the C math library.
- DejaVu Sans and Noto Sans Tamil system fonts. Caveat is optional for handwritten-looking art.
- OpenMP for offline lighting generation.

For example, on Debian or a compatible environment, install the relevant GCC, binutils, Python, font and Mesa/EGL packages. Check `ld -V` for `i386pep`. Distribution package names may vary.

For Python dependencies, use a virtual environment:

```bash
python3 -m venv .venv
source .venv/bin/activate
python -m pip install -r requirements-dev.txt
```

## Rebuild using the existing game data

From the repository root, extract the prepared data and executable from the corresponding release ZIP using the provided command. The script verifies both files before writing them.

```bash
python3 tools/prepare_release.py /path/to/FRIENDS_Sunday_at_Eight_Windows_x64.zip
cd src
python3 shade.py
bash build.sh
```

Do not mix Beach.dat from a different revision with the current assets.h. The executable expects the specific asset geometry, atlas and material layout recorded in that header.

## Rebuild the generated assets

This route is optional if you already have the matching release archive. Use a fresh working copy, since the generators update runtime data and headers.

```bash
cd src
python3 make.py
python3 shade.py
bash build.sh
```

The generator requires the bundled detail.bin, people.png and other procedural inputs. It can generate a large amount of geometry and lighting data and takes significant time and RAM. Output may vary with fonts, build tools and generator environment. The original release files and reserved input assets should be retained separately.

## Verification

```bash
# From repository root. No Beach.dat needed.
bash tools/smoke.sh

# With matching Beach.dat in place.
bash src/regress.sh
bash src/sanitize.sh

# Optional full suite with frames.
bash src/regress.sh frames

# After building framecheck through regress.sh.
cd src
EGL_PLATFORM=surfaceless ./framecheck g h
```

The framecheck command generates 1920×1080 captures of the guided story. The Linux mock-host suite exercises native ABI calls and real OpenGL using EGL. It does not substitute for running FRIENDS.exe on a real Windows machine. The sanitizer harness runs Linux simulations rather than the Windows desktop executable.

For release integrity, compare the hashes documented in [RELEASE.md](RELEASE.md). The runtime files were kept unchanged in the Git preparation.
