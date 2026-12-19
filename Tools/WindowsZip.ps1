param([ValidatePattern('^[A-Za-z0-9.-]+$')][string]$Version='19.1')
$ErrorActionPreference='Stop'
$dir=(Resolve-Path "$PSScriptRoot\..").Path
$stage="$dir\Saved\StagedBuilds\Windows"
$zipFile="$dir\Builds\ToyWeapons-Windows-$Version.zip"
$test="$dir\Saved\Unpacked-$Version"
if((Test-Path -LiteralPath $test) -or (Test-Path -LiteralPath $zipFile)){throw 'Choose an unused version.'}
if(Select-String -Path "$dir\Saved\Temp\Win64\ToyWeapons\Config\DefaultEngine.ini" -Pattern 'SecurityToken|AndroidFileServerRuntimeSettings' -Quiet){throw 'Local settings present in stage'}
foreach($name in 'ToyWeapons.exe','ToyWeapons\Binaries\Win64\ToyWeapons-Win64-Shipping.exe','ToyWeapons\Content\Paks\ToyWeapons-Windows.pak','NOTICES.txt'){
    if(!(Test-Path -LiteralPath "$stage\$name" -PathType Leaf)){throw "Missing $name"}
}
if((Get-FileHash "$stage\ToyWeapons\Binaries\Win64\ToyWeapons-Win64-Shipping.exe").Hash -ne (Get-FileHash "$dir\Binaries\Win64\ToyWeapons-Win64-Shipping.exe").Hash){throw 'Stale staged executable'}
Add-Type -AssemblyName System.IO.Compression.FileSystem
New-Item -ItemType Directory -Path "$dir\Builds" -Force | Out-Null
$files=Get-ChildItem -LiteralPath $stage -Recurse -File | Where-Object Name -notlike 'Manifest_*'
$zip=[IO.Compression.ZipFile]::Open($zipFile,'Create')
try{
    foreach($file in $files){
        $relative=$file.FullName.Substring($stage.Length+1).Replace('\','/')
        if($relative -match '/Saved/|\.pdb$|\.log$|\.target$'){throw "Unexpected runtime file $relative"}
        [IO.Compression.ZipFileExtensions]::CreateEntryFromFile($zip,$file.FullName,$relative,[IO.Compression.CompressionLevel]::Fastest)|Out-Null
    }
}finally{$zip.Dispose()}
[IO.Compression.ZipFile]::ExtractToDirectory($zipFile,$test)
foreach($file in $files){
    $copy=$test+$file.FullName.Substring($stage.Length)
    if((Get-FileHash -LiteralPath $copy).Hash -ne (Get-FileHash -LiteralPath $file.FullName).Hash){throw "Archive mismatch $copy"}
}
Write-Host "Verified $($files.Count) Windows files in $zipFile"
Get-FileHash $zipFile | Format-List
