# Qt-free extraction modifications

Base: staged source `inputs/openrgb-f81fd32-evision.1-source.tar.gz`
(SHA-256 9010374b5f79d3a08b155af87c6ead3e41f32b3c93153a59d0bbd98c22ec98ef,
upstream f81fd32 + EVision Direct patch).
Working tree: `scratch/openrgb-f81fd32-evision.1/`.

All changes are additive and confined to `qtfree/`. No upstream source file was
edited, so every device controller/detector and non-UI runtime file is byte-identical
to the pinned tree.

1. `qtfree/CMakeLists.txt` (new)
   - Replaces qmake. Project `OpenRGBQtFree`, C++17, arm64, min macOS 11.0.
   - Controller selection reproduces the upstream qmake macOS rule exactly:
     all `Controllers/**/*.cpp` minus `*_Windows*`, `*_Linux*`, `*_FreeBSD*`
     (unless also `*_MacOS*`). 906 baseline sources -> 906 in the build.
   - `GenesisXenon200Controller.cpp` is skipped as a standalone translation
     unit because `SinowealthControllerDetect.cpp` already `#include`s it
     (line 20). Compiling both would duplicate symbols. The capability is still
     compiled and linked inside the detector TU; see `nm` evidence.
   - Compiles the non-UI tail: NetworkServer/Client/Protocol, DetectionManager,
     ResourceManager, Settings/Log/Profile managers, RGBController core, cli,
     i2c_smbus + i2c_tools, SPD accessors, interop/DeviceGuard, net_port,
     serial_port (macOS), dmiinfo, super_io, scsiapi (macOS), AutoStart (macOS),
     KeyboardLayoutManager, SuspendResume (macOS IOKit), e131, hueplusplus
     (network devices), `qt/macutils.mm` (Cocoa, not Qt), and `qt/hsv.cpp`.
   - `qt/hsv.cpp` is needed because controllers (Kasa, Elgato, LIFX, Cougar,
     EVision V2, RealtekBridge) call `rgb2hsv`/`hsv2rgb`; upstream only pulls it
     in through the GUI `qt/*.cpp` glob. It contains no Qt.
   - Build-time deps: hidapi/libusb via pkg-config, mbedtls via -L; all resolved
     from the machine's Homebrew at compile/link time. The produced binary was
     then bundled with the staged dylibs in `inputs/vendor-libs/` and has no
     Homebrew runtime dependency.

2. `qtfree/qtfree_defines.h` (new)
   - Provides `VERSION_STRING`, `BUILDDATE_STRING`, `GIT_COMMIT_ID`,
     `GIT_COMMIT_DATE`, `GIT_BRANCH`, which upstream qmake generates. Forced
     include via `-include`.

3. `qtfree/qtfree_startup.cpp` (new)
   - Headless `startup()` replacement for upstream `startup/startup.cpp`
     (which creates `QApplication`/`OpenRGBDialog`).
   - Waits for ResourceManager init; in `--server` mode returns the
     NetworkServer online state; if `RET_FLAG_START_GUI` is set it logs an
     error and fails (no GUI was built).
   - Entry point remains upstream `startup/main_FreeBSD_Linux_MacOS.cpp`, which
     already does CLI pre-detection, ResourceManager init, signal handling, and
     the server wait loop.

## Omitted from the build (and why)

- `qt/*.cpp` except `hsv.cpp`, all `qt/*.ui`, `qt/resources.qrc`, translations:
  Qt GUI/resources.
- `startup/startup.cpp`: Qt GUI startup, replaced by `qtfree_startup.cpp`.
- `PluginManager.cpp` + `OpenRGBPluginAPI.cpp`: Qt plugin loader host
  (`QPluginLoader`). `PluginManager` is only constructed by the GUI dialog and
  every non-UI consumer null-checks it. `PluginManagerInterface.h` /
  `OpenRGBPluginInterface.h` remain in tree. Network SDK plugin *packet* support
  that depends on a live PluginManager is naturally inert with a null manager.
  This is a UI-host exclusion, not a device-driver exclusion.
- `precompiled_header.h`: build-speed only, not semantics.
- Platform files that upstream qmake also excludes on macOS (`*_Windows*`,
  `*_Linux*`, `*_FreeBSD*`): listed in `out/inventory.md`. These are not losses
  introduced by this PoC.

## Binary bundling (out/qt-free-poc)

- Copied `scratch/build/OpenRGBQtFree` and the five staged dylibs from
  `inputs/vendor-libs/`.
- Rewrote every install id and dependency to `@rpath/<name>`, removed all
  `/opt/homebrew` LC_RPATH entries, added `@executable_path/lib` to the
  executable and `@loader_path` to each dylib (`out/bundle-rpaths.sh`).
- Ad-hoc re-signed each Mach-O with `codesign --force --sign -`.
- Verified recursive closure with `out/verify-closure.py`
  (`logs/dyld-closure.txt`): only the 6 local images + Apple system
  frameworks/libs; zero Qt; zero Homebrew paths.
