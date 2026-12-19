$ErrorActionPreference='Stop'
$dir=(Resolve-Path "$PSScriptRoot\..").Path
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
        try { $stream.CopyTo([IO.Stream]::Null) } finally { $stream.Dispose() }
    }
    Write-Host "Verified $($zip.Entries.Count) entries in $zipPath"
} finally { $zip.Dispose() }
