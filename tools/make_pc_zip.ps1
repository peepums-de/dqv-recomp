# Dragon Quest V Recompiled: the Windows download as a zip (docs/RELEASE.md 4.4, 4.6)
#
# Run from the repository's root in PowerShell, after a fresh release build:
#
#   python tools/configure_pc.py --release
#   ninja -f build/pc-release/build.ninja
#   powershell -ExecutionPolicy Bypass -File tools\make_pc_zip.ps1
#
# Result: out\release\DQVRecompiled-<version>-windows.zip holding one folder:
#   DQVRecompiled-<version>\dqv.exe
#   DQVRecompiled-<version>\portable.txt   (keeps saves and settings in a "data" folder here)
#   DQVRecompiled-<version>\README.txt
#   DQVRecompiled-<version>\LICENSE.txt, THIRD_PARTY_NOTICES.txt
#
# Nothing from the game goes in: no ROM, BIOS, saves, hd\ files. dqv.pdb and
# dqv.map are copied to out\release\symbols-<version>\ to keep privately
# (they name the addresses in players' crash logs, tools/pc_sym.py).

$ErrorActionPreference = 'Stop'
$repo = Split-Path -Parent $PSScriptRoot
if (-not (Test-Path (Join-Path $repo 'runtime\src\version.h'))) { $repo = (Get-Location).Path }

# The version, from the one place it is set
$vh = Get-Content (Join-Path $repo 'runtime\src\version.h')
function Get-Part($name) {
    $m = $vh | Select-String -Pattern "^#define DQV_VERSION_$name\s+(\d+)"
    if (-not $m) { throw "DQV_VERSION_$name not found in runtime\src\version.h" }
    return $m.Matches[0].Groups[1].Value
}
$version = "$(Get-Part 'MAJOR').$(Get-Part 'MINOR').$(Get-Part 'PATCH')"

# The release exe must exist and be newer than the last commit, so an old build is never shipped
$exe = Join-Path $repo 'out\pc-release\dqv.exe'
if (-not (Test-Path $exe)) { throw "out\pc-release\dqv.exe is missing: build the release first (see the top of this script)" }
$lastCommit = [DateTimeOffset]::FromUnixTimeSeconds([long](git -C $repo log -1 --format=%ct)).LocalDateTime
$built = (Get-Item $exe).LastWriteTime
if ($built -lt $lastCommit) {
    throw "out\pc-release\dqv.exe was built $built, before the last commit ($lastCommit). Rebuild the release first."
}

$outDir  = Join-Path $repo 'out\release'
$name    = "DQVRecompiled-$version"
$stage   = Join-Path $outDir $name
$zip     = Join-Path $outDir "$name-windows.zip"
$symbols = Join-Path $outDir "symbols-$version"

if (Test-Path $stage) { Remove-Item $stage -Recurse -Force }
if (Test-Path $zip)   { Remove-Item $zip -Force }
New-Item -ItemType Directory -Force -Path $stage, $symbols | Out-Null

Copy-Item $exe $stage
# The licences: this program's (GPLv3) and the parts shipped inside it
Copy-Item (Join-Path $repo 'LICENSE') (Join-Path $stage 'LICENSE.txt')
Copy-Item (Join-Path $repo 'THIRD_PARTY_NOTICES.txt') $stage

$crlf = "`r`n"
$portable = @(
    'With this file next to dqv.exe, the game keeps its data (saves, settings, your ROM copy, logs)',
    'in a "data" folder here. Delete this file to use %LOCALAPPDATA%\DQV Recompiled instead.'
) -join $crlf
[IO.File]::WriteAllText((Join-Path $stage 'portable.txt'), $portable + $crlf)

$readme = @(
    "Dragon Quest V Recompiled $version for Windows",
    '',
    'Needs: 64-bit Windows 10 or 11, a graphics card with OpenGL 4.3, and your own',
    'copy of Dragon Quest V for the Nintendo DS (European release). No game files',
    'come with this download.',
    '',
    'To play:',
    '  1. Unzip this folder somewhere you can write to, such as Documents or your',
    '     desktop (not Program Files).',
    '  2. Run dqv.exe. The setup asks for your ROM, and an existing save if you have one.',
    '',
    'If Windows says "Windows protected your PC", choose "More info", then "Run anyway".',
    '',
    'Your saves and settings stay in the "data" folder next to dqv.exe. To move the game,',
    'keep that folder with it. To remove the game, delete this folder.',
    '',
    'The game offers new versions when it starts and installs them itself (also:',
    'Settings > General > Check for updates).'
) -join $crlf
[IO.File]::WriteAllText((Join-Path $stage 'README.txt'), $readme + $crlf)

# Only these files may be in the zip
$allowed = @('dqv.exe', 'portable.txt', 'README.txt', 'LICENSE.txt', 'THIRD_PARTY_NOTICES.txt')
$extra = Get-ChildItem $stage -Recurse -File | Where-Object { $allowed -notcontains $_.Name }
if ($extra) { throw "Unexpected files in the zip folder: $($extra.Name -join ', ')" }

# .NET's zip writer, not Compress-Archive: Windows PowerShell 5.1's writes
# backslashes in the paths, which other unzip tools read as part of the name
Add-Type -AssemblyName System.IO.Compression
Add-Type -AssemblyName System.IO.Compression.FileSystem
# (.NET Framework's CreateFromDirectory writes backslashes too: one entry a file, named by hand)
$archive = [IO.Compression.ZipFile]::Open($zip, [IO.Compression.ZipArchiveMode]::Create)
try {
    foreach ($f in Get-ChildItem $stage -File) {
        [IO.Compression.ZipFileExtensions]::CreateEntryFromFile($archive, $f.FullName, "$name/$($f.Name)", [IO.Compression.CompressionLevel]::Optimal) | Out-Null
    }
} finally { $archive.Dispose() }
Remove-Item $stage -Recurse -Force

foreach ($f in 'dqv.pdb', 'dqv.map') {
    $p = Join-Path $repo "out\pc-release\$f"
    if (Test-Path $p) { Copy-Item $p $symbols -Force }
}

$hash = (Get-FileHash $zip -Algorithm SHA256).Hash.ToLower()
"$hash  $name-windows.zip" | Set-Content -Encoding ascii (Join-Path $outDir "$name-windows.zip.sha256")

Write-Host ""
Write-Host "Made $zip"
Write-Host "SHA-256 $hash"
Write-Host "Symbols kept privately in $symbols (do not upload them)"
