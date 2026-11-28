# OpenRGB for RGBPrompt (Qt-free helper)

Patched, **Qt-free** build of [OpenRGB](https://gitlab.com/CalcProgrammer1/OpenRGB) used by
[RGBPrompt Player](https://rgbprompt.com/) as its lighting helper. OpenRGB is licensed under
the **GNU General Public License v2.0** (see `LICENSE`). This tree, the release binaries, and
the corresponding source tarball are distributed under the same license.

RGBPrompt Player itself is a separate, closed-source product. This repository is only the
GPL helper and the scripts needed to reproduce it.

This repository is not affiliated with the OpenRGB project.

## What this tree is

- Upstream OpenRGB commit [`f81fd32`](https://gitlab.com/CalcProgrammer1/OpenRGB/-/commit/f81fd32259fdd1cdcf506c9797c4be3730dfa0b3).
- EVision Direct support for `320F:5000` (for example the Redragon K552), as proposed
  upstream in merge request **!3809**. Stock modes are kept; this does not flash firmware
  or write persistent profiles.
- GK-CFG / Skyloong GK104 support (`1EA7:0907`) on top of that base.
- Qt is not compiled or linked. macOS build files live in `qtfree/`; Windows build files
  live in `qtfree-windows/`. See `SOURCE-NOTES.md` for the exact additive changes.

The current main branch is this slim tree (`f81fd32-evision.1-gk104-qtfree`). It is the
helper bundled in official RGBPrompt Player **0.8.0** and **0.8.1**.

## Current release: `f81fd32-evision.1-gk104-qtfree`

Download the binaries and the complete corresponding source from the
[GitHub Release](https://github.com/rgbprompt-lib/openrgb-rgbprompt/releases/tag/f81fd32-evision.1-gk104-qtfree).
The release tarball is the canonical corresponding source for the published binaries.

| Asset | SHA-256 | Size |
| --- | --- | --- |
| `OpenRGB-RGBPrompt-macos-arm64.zip` | `cd9a2d8117961ba0a5e45c6240e10213c5803f9e28cd19c9a821982a2c1ad37d` | 3,959,251 bytes |
| `OpenRGB-RGBPrompt-windows-x64.zip` | `4826578c834981ba6a96703fa29add03c9a788ed5f1c0bc6d8dc2b9d6c62e70c` | 3,708,667 bytes |
| `openrgb-f81fd32-evision.1-gk104-qtfree-src.tar.gz` | `bc6a96cbca76f5b27fc336ae76624cfde84fa6f115a7defa64d0c0955c3860f8` | 22,918,669 bytes |

Helper executable hashes:

| File | SHA-256 |
| --- | --- |
| Windows `OpenRGB-RGBPrompt/OpenRGB.exe` (as published, and as nested in Player 0.8.0 / 0.8.1) | `b845611600860551286366b4cf84d2e59663450b9dfd65741fd5bd7bc741155d` |
| macOS `OpenRGB.app/Contents/MacOS/OpenRGB` in the release zip | `9b4b841fc33e6fb0bf47451ca7abcbf5050b4a4facedabf0a778af64a7e8f66b` |
| Same macOS Mach-O with the code signature removed | `e23d6ebec08ac1f80176bba5f1869b3fd454dc018779fd85ea25f56107452767` |
| macOS `CMSDigest` / `CDHash` (sha256) | `a3beb91ec6ed78a9896d280dcbb630c72868d7375256233ea6d993730410e631` |

Official Player packages re-sign the nested Mac helper with Developer ID (team `3ZEMHQZW5S`)
and a new timestamp, so the **file** SHA-256 of `Contents/MacOS/OpenRGB` inside the Player
app differs from the release zip. The unsigned bytes and the code-directory digest stay
identical. For Player 0.8.0 the nested signed Mach-O is
`3e173dcd92bd214cb3f1163cbcac1ba17191a2fe7abc3f3f601da2958dabf9cc`. Player 0.8.1 uses the
same slim helper and the same re-sign step; confirm the nested hash in that release's
`build-info.json` after packaging.

## Previous release (kept)

The earlier Qt-based Windows build remains available and is not deleted:

- Tag [`f81fd32-evision.1`](https://github.com/rgbprompt-lib/openrgb-rgbprompt/releases/tag/f81fd32-evision.1)
- `OpenRGB-RGBPrompt-windows-x64.zip` SHA-256 `ba9215c7cd327d7c177bfdade8bc26ecccf9d0b3e84bcf3c3d5c8be1daa381e5` (22,558,950 bytes)
- Corresponding source `openrgb-f81fd32-evision.1-source.tar.gz`
- Historical patch and Qt Windows build script: [`legacy/f81fd32-evision.1/`](legacy/f81fd32-evision.1/)

Official Player 0.8.x does **not** ship that Qt build.

## Building it yourself

Detailed steps are in [`qtfree/BUILD.md`](qtfree/BUILD.md) and [`SOURCE-NOTES.md`](SOURCE-NOTES.md).
Those files still mention earlier Player versions; the source in this tree is the
`f81fd32-evision.1-gk104-qtfree` helper shipped with Player 0.8.0 and 0.8.1.

### macOS (arm64)

Prerequisites: CMake >= 3.20, a C/C++/ObjC toolchain. Official binaries were built with
`qtfree/CMakeLists.txt` and a `DEP_PREFIX` of hidapi 0.15.0, libusb 1.0.30, and mbedtls 3.6.3
from `qtfree/deps-src/` (not Homebrew). See `qtfree/BUILD.md` and `qtfree/scripts/`.

### Windows (x64)

Prerequisites: Visual Studio 2022 C++ tools (MSVC v143 x64), CMake >= 3.20.

```powershell
powershell -ExecutionPolicy Bypass -File qtfree-windows\build-openrgb-qtfree.ps1 `
  -SourceRoot <path-to-this-tree> `
  -CopySource
```

The official Windows helper reuses the in-tree dependencies (hidapi-hotplug, libusb 1.0.27,
mbedtls 3.2.1, PawnIO). The script does not upload, Authenticode-sign, or install Qt.

## Upstream OpenRGB

The upstream project README is preserved as [`README.OpenRGB.md`](README.OpenRGB.md).

OpenRGB is a project of Adam Honse and its contributors.
