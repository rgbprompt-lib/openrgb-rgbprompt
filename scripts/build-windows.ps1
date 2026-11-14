#Requires -Version 5.1
<#
.SYNOPSIS
  Reproducible Windows x64 build of the RGBPrompt patched OpenRGB
  (upstream f81fd32 + openrgb-evision-direct-f81fd32.patch, MR !3809:
  Direct mode for EVision 320F:5000, e.g. Redragon K552).
  ASCII only (Windows PowerShell 5.1 reads BOM-less files as the ANSI page).

.DESCRIPTION
  Per-user only: no admin, no installers that need UAC.
    * Qt 6.8.3 msvc2022_64 via aqtinstall (pip --user) into
      %LOCALAPPDATA%\rgbprompt-build\openrgb\Qt  (same Qt as upstream CI)
    * MSVC from an existing VS 2022 install (VsDevCmd -arch=amd64; on ARM64
      hosts -host_arch=arm64, the x64 binaries run under Prism)
    * jom from aqt tools_jom when available, otherwise nmake
  Mirrors upstream scripts/build-windows.bat (qmake CONFIG+=release, jom,
  windeployqt with the same flags) and then packages:
    out\OpenRGB-RGBPrompt-windows-x64.zip  ->  OpenRGB-RGBPrompt/OpenRGB.exe
  plus SHA256.txt and manifest-snippet.json.

.EXAMPLE
  powershell -ExecutionPolicy Bypass -File Z:\rgbprompt-openrgb-build\windows\build-windows.ps1
#>
[CmdletBinding()]
param(
  [string]$Source = "",
  [string]$Commit = "f81fd32259fdd1cdcf506c9797c4be3730dfa0b3",
  [string]$Patch = "",
  [string]$QtVersion = "6.8.3",
  [string]$QtArch = "win64_msvc2022_64",
  [string]$QtBase = "",
  [string]$PipIndex = "",
  [int]$Jobs = 3,
  # Re-package an existing build (skips clone / qmake / compile).
  [switch]$PackageOnly
)

# Continue: PS 5.1 turns native stderr into terminating errors under Stop;
# every native call is checked with Check instead.
$ErrorActionPreference = "Continue"
Set-StrictMode -Version Latest
$ScriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
if (-not $Source) { $Source = Join-Path (Split-Path -Parent $ScriptDir) "src" }
if (-not $Patch) { $Patch = Join-Path (Split-Path -Parent $ScriptDir) "openrgb-evision-direct-f81fd32.patch" }

$Root = Join-Path $env:LOCALAPPDATA "rgbprompt-build\openrgb"
$QtRoot = Join-Path $Root "Qt"
$SrcDir = Join-Path $Root "src"
$OutDir = Join-Path $Root "out"
New-Item -ItemType Directory -Force -Path $Root, $QtRoot, $OutDir | Out-Null
# aqt writes aqtinstall.log into the working directory (System32 under a
# scheduled task), so work from the build root.
Set-Location $Root
$Started = Get-Date

function Step([string]$m) { Write-Host ""; Write-Host ("==> [{0:mm\:ss}] {1}" -f ((Get-Date) - $Started), $m) }
function Fail([string]$m) { Write-Host "FAIL: $m"; exit 1 }
function Check([string]$what) { if ($LASTEXITCODE -ne 0) { Fail "$what (exit $LASTEXITCODE)" } }

# ---------- Qt via aqtinstall ----------
$QtDirName = $QtArch -replace "^win64_", ""
$QtBin = Join-Path $QtRoot "$QtVersion\$QtDirName\bin"
if (-not (Test-Path (Join-Path $QtBin "qmake.exe"))) {
  Step "pip install --user aqtinstall"
  $pipArgs = @("-m", "pip", "install", "--user", "--disable-pip-version-check", "aqtinstall==3.3.0")
  if ($PipIndex) { $pipArgs += @("-i", $PipIndex) }
  & python @pipArgs; Check "pip install aqtinstall"
  Step "aqt install-qt $QtVersion $QtArch (qtbase + qttools essentials)"
  $aqtArgs = @("-m", "aqt", "install-qt", "windows", "desktop", $QtVersion, $QtArch, "-O", $QtRoot)
  if ($QtBase) { $aqtArgs += @("--base", $QtBase) }
  & python @aqtArgs; Check "aqt install-qt"
}
if (-not (Test-Path (Join-Path $QtBin "qmake.exe"))) { Fail "qmake.exe not found under $QtBin" }
$Jom = Get-ChildItem -Path (Join-Path $QtRoot "Tools") -Recurse -Filter "jom.exe" -ErrorAction SilentlyContinue | Select-Object -First 1
if (-not $Jom) {
  Step "aqt install-tool tools_jom (optional)"
  $toolArgs = @("-m", "aqt", "install-tool", "windows", "desktop", "tools_jom", "-O", $QtRoot)
  if ($QtBase) { $toolArgs += @("--base", $QtBase) }
  & python @toolArgs
  $Jom = Get-ChildItem -Path (Join-Path $QtRoot "Tools") -Recurse -Filter "jom.exe" -ErrorAction SilentlyContinue | Select-Object -First 1
}

# ---------- MSVC x64 environment ----------
Step "Loading MSVC x64 environment"
$osArch = [System.Runtime.InteropServices.RuntimeInformation]::OSArchitecture.ToString()
$hostArch = switch ($osArch) { "Arm64" { "arm64" } "X86" { "x86" } default { "amd64" } }
$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
$vsPath = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (-not $vsPath) { Fail "No VS 2022 with the x64 C++ tools" }
$devCmd = Join-Path $vsPath "Common7\Tools\VsDevCmd.bat"
cmd /c "`"$devCmd`" -arch=amd64 -host_arch=$hostArch >nul && set" | ForEach-Object {
  if ($_ -match "^(.*?)=(.*)$") { [System.Environment]::SetEnvironmentVariable($matches[1], $matches[2]) }
}
if (-not (Get-Command cl.exe -ErrorAction SilentlyContinue)) { Fail "cl.exe not on PATH after VsDevCmd" }
$env:PATH = "$QtBin;$env:PATH"
Write-Host "Host $osArch, VS $vsPath, Qt $QtBin, jom $(if ($Jom) { $Jom.FullName } else { 'none (nmake)' })"

# ---------- Source: shallow clone at the pinned commit + patch ----------
if ($PackageOnly) {
  if (-not (Test-Path (Join-Path $SrcDir "release\OpenRGB.exe"))) { Fail "-PackageOnly needs an existing build" }
  Push-Location $SrcDir
} else {
Step "Source $Source @ $Commit"
if (Test-Path $SrcDir) { Remove-Item -Recurse -Force $SrcDir }
$srcUrl = if (Test-Path $Source) { "file:///" + ((Resolve-Path $Source).Path -replace "\\", "/") } else { $Source }
& git -c safe.directory=* clone --config core.autocrlf=false --quiet --no-checkout --depth 1 $srcUrl $SrcDir; Check "git clone"
Push-Location $SrcDir
}
try {
  if (-not $PackageOnly) {
  $head = (& git rev-parse HEAD).Trim()
  if ($head -ne $Commit) {
    & git fetch --quiet --depth 1 origin $Commit; Check "git fetch $Commit"
  }
  & git -c advice.detachedHead=false checkout --quiet $Commit; Check "git checkout"
  & git -c core.autocrlf=false apply --check $Patch; Check "git apply --check"
  & git -c core.autocrlf=false apply $Patch; Check "git apply"
  Write-Host "Patched files:"; & git status --short

  # ---------- qmake + build (upstream build-windows.bat) ----------
  Step "qmake OpenRGB.pro CONFIG+=release"
  & qmake OpenRGB.pro "CONFIG-=debug_and_release" "CONFIG+=release"; Check "qmake"
  if ($Jom) {
    Step "jom -j $Jobs"
    & $Jom.FullName -j $Jobs; Check "jom"
  } else {
    Step "nmake (CL /MP$Jobs)"
    $env:CL = "/MP$Jobs"
    & nmake; Check "nmake"
  }
  $exe = Join-Path $SrcDir "release\OpenRGB.exe"
  if (-not (Test-Path $exe)) { Fail "release\OpenRGB.exe missing" }
  }

  Step "windeployqt (upstream flags)"
  & windeployqt --no-patchqt --no-quick-import --no-translations --no-system-d3d-compiler --no-compiler-runtime --no-opengl-sw --no-network .\release\
  Check "windeployqt"

  # ---------- Package ----------
  Step "Package OpenRGB-RGBPrompt-windows-x64.zip"
  $stage = Join-Path $OutDir "stage"
  if (Test-Path $stage) { Remove-Item -Recurse -Force $stage }
  $dest = Join-Path $stage "OpenRGB-RGBPrompt"
  New-Item -ItemType Directory -Force -Path $dest | Out-Null
  $skip = @(".obj", ".pch", ".pdb", ".ilk", ".exp", ".lib", ".res", ".cpp", ".h", ".rc", ".manifest")
  Get-ChildItem -Path (Join-Path $SrcDir "release") -Recurse -File |
    Where-Object { $skip -notcontains $_.Extension.ToLower() } |
    ForEach-Object {
      $rel = $_.FullName.Substring((Join-Path $SrcDir "release").Length + 1)
      $target = Join-Path $dest $rel
      New-Item -ItemType Directory -Force -Path (Split-Path -Parent $target) | Out-Null
      Copy-Item $_.FullName $target
    }
  # GPL-2.0: ship the license, the exact patch and where the source lives.
  Copy-Item (Join-Path $SrcDir "LICENSE") (Join-Path $dest "LICENSE.txt")
  Copy-Item $Patch (Join-Path $dest "openrgb-evision-direct-f81fd32.patch")
  @(
    "RGBPrompt patched OpenRGB (Windows x64)",
    "Upstream: https://gitlab.com/CalcProgrammer1/OpenRGB commit $Commit",
    "Patch: openrgb-evision-direct-f81fd32.patch (upstream MR !3809, EVision 320F:5000 Direct)",
    "Qt $QtVersion $QtArch, built $(Get-Date -Format o) with build-windows.ps1",
    "License: GPL-2.0-only (LICENSE.txt)"
  ) | Set-Content -Encoding ASCII (Join-Path $dest "SOURCE.txt")
  # App-local MSVC runtime (Microsoft's documented app-local deployment), so
  # OpenRGB.exe starts on PCs without the VC++ 2015-2022 redistributable.
  # windeployqt runs with --no-compiler-runtime like upstream.
  $crt = Get-ChildItem -Path (Join-Path $env:VCToolsRedistDir "x64") -Directory -Filter "Microsoft.VC*.CRT" -ErrorAction SilentlyContinue | Select-Object -First 1
  if (-not $crt) { Fail "MSVC x64 CRT redist folder not found under $env:VCToolsRedistDir" }
  Get-ChildItem -Path $crt.FullName -Filter "*.dll" | ForEach-Object { Copy-Item $_.FullName $dest }
  Write-Host "CRT: $($crt.FullName)"
  if (-not (Test-Path (Join-Path $dest "OpenRGB.exe"))) { Fail "staged OpenRGB.exe missing" }

  $zip = Join-Path $OutDir "OpenRGB-RGBPrompt-windows-x64.zip"
  if (Test-Path $zip) { Remove-Item -Force $zip }
  # bsdtar writes a deflate zip with forward slashes (Compress-Archive on
  # PowerShell 5.1 writes backslashes, which breaks other extractors).
  Push-Location $stage
  try { & tar.exe -a -c -f $zip "OpenRGB-RGBPrompt"; Check "tar zip" } finally { Pop-Location }

  $sha = (Get-FileHash -Algorithm SHA256 $zip).Hash.ToLower()
  $size = (Get-Item $zip).Length
  "$sha  OpenRGB-RGBPrompt-windows-x64.zip" | Set-Content -Encoding ASCII (Join-Path $OutDir "SHA256.txt")
  @{ size_bytes = $size; sha256 = $sha; executable = "OpenRGB-RGBPrompt/OpenRGB.exe"; commit = $Commit; qt = "$QtVersion $QtArch" } |
    ConvertTo-Json | Set-Content -Encoding ASCII (Join-Path $OutDir "manifest-snippet.json")
  Step "Done"
  Write-Host "zip   : $zip"
  Write-Host "sha256: $sha"
  Write-Host "size  : $size"
} finally { Pop-Location }
