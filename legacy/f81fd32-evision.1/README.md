# OpenRGB for RGBPrompt (patched build)

Patched build of [OpenRGB](https://gitlab.com/CalcProgrammer1/OpenRGB) used by the
RGBPrompt Player as its lighting backend. OpenRGB is licensed under the
**GNU General Public License v2.0** (see `LICENSE`); this build and its source are
distributed under the same license.

## What it is

- Upstream: OpenRGB commit [`f81fd32`](https://gitlab.com/CalcProgrammer1/OpenRGB/-/commit/f81fd32259fdd1cdcf506c9797c4be3730dfa0b3)
  ("Fix forward slash key LED on Mountain Everest 60").
- One patch: [`patches/openrgb-evision-direct-f81fd32.patch`](patches/openrgb-evision-direct-f81fd32.patch),
  the change proposed upstream as merge request **!3809**: per-key RAM-only
  *Direct* mode for EVision `320F:5000` keyboards (for example the Redragon K552)
  with firmware `bcdDevice` 0x0103 / 0x0104. The stock modes are kept; it does
  not flash firmware or write persistent profiles.
- No other changes to OpenRGB.

## Releases

| Tag | Asset | SHA-256 | Size |
| --- | --- | --- | --- |
| `f81fd32-evision.1` | `OpenRGB-RGBPrompt-windows-x64.zip` | `ba9215c7cd327d7c177bfdade8bc26ecccf9d0b3e84bcf3c3d5c8be1daa381e5` | 22,558,950 bytes |

Each release also carries the complete corresponding source
(`openrgb-f81fd32-evision.1-source.tar.gz`: upstream `f81fd32` with the patch applied).

## Building it yourself (Windows x64)

[`scripts/build-windows.ps1`](scripts/build-windows.ps1) reproduces the release zip
per-user (no admin): Qt 6.8.3 `win64_msvc2022_64` via aqtinstall, MSVC from an
existing Visual Studio 2022, then the same `qmake CONFIG+=release` / jom /
`windeployqt` steps as upstream `scripts/build-windows.bat`, and packages
`OpenRGB-RGBPrompt/OpenRGB.exe` into the zip (the zip also contains `LICENSE.txt` and the patch).

```
powershell -ExecutionPolicy Bypass -File scripts\build-windows.ps1 -Patch patches\openrgb-evision-direct-f81fd32.patch
```

Or apply the patch by hand:

```
git clone https://gitlab.com/CalcProgrammer1/OpenRGB.git
cd OpenRGB && git checkout f81fd32259fdd1cdcf506c9797c4be3730dfa0b3
git apply ../patches/openrgb-evision-direct-f81fd32.patch
```

OpenRGB is a project of Adam Honse and its contributors; this repository is not
affiliated with the OpenRGB project.
