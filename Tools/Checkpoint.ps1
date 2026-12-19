$ErrorActionPreference='Stop'
$dir=(Resolve-Path "$PSScriptRoot\..").Path
& "$PSScriptRoot\Verify.ps1"
& "$PSScriptRoot\Test.cmd"
if ($LASTEXITCODE) {throw "Native simulation tests failed ($LASTEXITCODE)"}
$verification=Get-Item "$dir\Saved\Play\Game.log"
$module=Get-Item "$dir\Binaries\Win64\UnrealEditor-ToyWeapons.dll"
if($module.LastWriteTimeUtc -gt $verification.LastWriteTimeUtc){throw 'Run Play.ps1 -Capture for the current module first.'}
foreach($folder in 'Content','Config','Source'){
    if (Get-ChildItem "$dir\$folder" -Recurse -File | Where-Object LastWriteTimeUtc -gt $verification.LastWriteTimeUtc) {
        throw "$folder changed after the latest capture. Rebuild and run -Capture first."
    }
}
Add-Type -AssemblyName System.IO.Compression.FileSystem
New-Item -ItemType Directory -Force "$dir\Builds" | Out-Null
$zipPath="$dir\Builds\ToyWeapons-$(Get-Date -Format yyyyMMdd-HHmmss).zip"
$files=Get-ChildItem "$dir\*.md","$dir\*.cmd","$dir\*.uproject","$dir\.gitignore" -File
foreach($folder in 'Config','Content','Source','Tools','Tests','Binaries\Win64'){
    $files+=Get-ChildItem "$dir\$folder" -File -Recurse | Where-Object Extension -ne '.pdb'
}
$files+=Get-ChildItem "$dir\Saved\*.png" -File | Where-Object BaseName -notlike '*-preview'
$zip=[IO.Compression.ZipFile]::Open($zipPath,'Create')
try {
    foreach($f in $files){
        $relative=$f.FullName.Substring($dir.Length+1).Replace('\','/')
        [IO.Compression.ZipFileExtensions]::CreateEntryFromFile($zip,$f.FullName,$relative) | Out-Null
    }
} finally { $zip.Dispose() }
$zip=[IO.Compression.ZipFile]::OpenRead($zipPath)
try {
    if ($files.Count -ne $zip.Entries.Count) {throw 'Checkpoint entry count mismatch'}
    foreach($e in $zip.Entries){
        $stream=$e.Open()
        try {
            $actual=(Get-FileHash -Algorithm SHA256 -InputStream $stream).Hash
            $expected=(Get-FileHash -Algorithm SHA256 -LiteralPath (Join-Path $dir $e.FullName)).Hash
            if($actual -ne $expected){throw "Checkpoint mismatch for $($e.FullName)"}
        } finally { $stream.Dispose() }
    }
    Write-Host "Verified $($zip.Entries.Count) entries byte for byte in $zipPath"
} finally { $zip.Dispose() }
