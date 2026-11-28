# Building the Qt-free OpenRGB helper (RGBPrompt Player 0.6.1)

This tree is the corresponding source for the Qt-free OpenRGB helper
bundled with RGBPrompt Player 0.6.1 (build 8). It is not enough to use
only the public `f81fd32-evision.1` OpenRGB sources: you also need the
additive `qtfree/` (macOS) and `qtfree-windows/` files, the Mac
dependency sources, and the bundle scripts in this package.

License: GPL-2.0-or-later (see `LICENSE` in the tree root). No Qt is
compiled or linked.

Base: upstream OpenRGB `f81fd32` plus the EVision Direct patch
(`qtfree/openrgb-evision-direct-f81fd32.patch`). The sources in this
archive are already patched. Device controllers were not removed; the
`qtfree` CMake files follow the same platform controller-selection
rules as upstream qmake.

## macOS (arm64)

Prerequisites: CMake >= 3.20, a C/C++/ObjC toolchain, pkg-config.

1. The CMake file in `qtfree/` historically resolves hidapi, libusb and
   mbed TLS from Homebrew at compile/link time (`/opt/homebrew`). That
   is a build-host shortcut only.
2. From this directory:

       cmake -S qtfree -B qtfree/build -DCMAKE_BUILD_TYPE=Release
       cmake --build qtfree/build -j 2

3. Build the same three libraries from the pinned sources in
   `qtfree/deps-src/` (SHA-256 in `qtfree/deps-src/SHA256SUMS.txt`):

       hidapi-0.15.0.tar.gz
       libusb-1.0.30.tar.bz2
       mbedtls-3.6.3.tar.gz

   Stage the resulting dylibs next to the executable and run
   `qtfree/scripts/bundle-rpaths.sh` so every install name and
   dependency becomes `@rpath/...`, Homebrew `LC_RPATH` entries are
   removed, and the binary uses `@executable_path/lib`.
4. Confirm a closed, Qt-free, Homebrew-free runtime with
   `qtfree/scripts/verify-closure.py`. The shipped macOS helper has no
   Qt strings and no `/opt/homebrew` runtime path.

More detail on what was added or omitted (GUI, plugins) is in
`qtfree/MODIFICATIONS.md`. Those omissions are UI-host exclusions, not
device-driver cuts.

## Windows (x64)

Prerequisites: Visual Studio 2022 C++ tools (MSVC v143 x64), CMake >= 3.20.

The helper reuses the official in-tree Windows dependencies already in
this source tree (hidapi-hotplug, libusb 1.0.27, mbedtls 3.2.1, PawnIO)
so Windows device and hotplug capability is not reduced.

From a Developer PowerShell prompt, with this tree as `-SourceRoot`:

    powershell -ExecutionPolicy Bypass -File qtfree-windows\build-openrgb-qtfree.ps1 `
      -SourceRoot <path-to-this-tree> `
      -CopySource

The script configures `qtfree-windows/CMakeLists.txt`, builds
`OpenRGB.exe`, and stages `OpenRGB-RGBPrompt\OpenRGB.exe` in the layout
the Player expects. It does not upload, sign, or install Qt.

## What is not this package

RGBPrompt Player itself remains a separate, private project. This
archive is only the GPL helper and the scripts needed to reproduce it.
