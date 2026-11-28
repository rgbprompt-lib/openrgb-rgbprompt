# OpenRGB helper f81fd32-evision.1-gk104-qtfree — corresponding source

Built 2026-11-25 (Asia/Shanghai) for RGBPrompt Player 0.7.2 (planned) so the
official Mac/Windows packages include the already real-device-proven GK-CFG
path for 1EA7:0907, without dropping other device support (including EVision
320F:5000).

## Base

- Upstream OpenRGB `f81fd32` + EVision Direct (`f81fd32-evision.1`).
- Official 0.6.1-build8 qt-free corresponding source is the functional
  baseline of the production 0.6.1/0.7.0/0.7.1 helpers (unsigned Mac Mach-O
  SHA-256 `e29e2382c2424ecc449b07aea3c0260aaea7fb06f70ab720c0b38a6b6c7c3cab`).

## Additive changes in this tree

- `Controllers/GK104GkcfgController/*` — GK-CFG RAM RGB host path.
- `Controllers/SkyloongController/GK104UnifiedDetect.cpp` and the existing
  Skyloong detector registration move (unified “GK104 / Skyloong GK104 Pro”).
- Official 0.6.1 Windows qt-free patches already used to produce the 0.6.1
  Windows helper, applied in-tree so this source actually compiles without Qt:
  `startup/main_Windows.cpp` (drop `QApplication`) and
  `SuspendResume/SuspendResume_Windows.{h,cpp}` (Win32 power notifications).
  Original patch files: `modifications/`.
- `qtfree/CMakeLists.txt` is the official 0.6.1 DEP_PREFIX / minos 14.2 file
  used to compile the official Mac helper in this release (not the Homebrew
  shortcut). The Homebrew development file is kept as
  `qtfree/CMakeLists.homebrew-dev.txt` and was not used for the official Mac
  binary.

Pinned macOS dylib sources remain `qtfree/deps-src/` (hidapi 0.15.0, libusb
1.0.30, mbedtls 3.6.3). Windows reuses the in-tree official dependencies
(hidapi-hotplug, libusb 1.0.27, mbedtls 3.2.1, PawnIO).

Version string: `f81fd32-evision.1-gk104-qtfree` (CFBundleVersion on the Mac
helper). Hashes of the signed packages and this tarball are recorded in the
release `build-info.json` / `SHA256SUMS.txt` after packaging.
