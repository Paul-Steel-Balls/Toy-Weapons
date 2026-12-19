# Run after building the editor and Shipping targets. Stage locally under Saved.
$ErrorActionPreference='Stop'
$dir=(Resolve-Path "$PSScriptRoot\..").Path
$root=$env:UE_ROOT
if(!$root){$root=(Get-ItemProperty 'HKCU:\Software\Epic Games\Unreal Engine\Builds').'5.9'}
if(!(Test-Path "$dir\Binaries\Win64\ToyWeapons-Win64-Shipping.exe")){throw 'Build the ToyWeapons target first.'}
$log="$dir\Saved\Package.log"
$flags=@('BuildCookRun',"-project=$dir\ToyWeapons.uproject",'-noP4','-nocompile','-nocompileeditor','-skipbuildeditor','-installed','-unattended','-platform=Win64','-clientconfig=Shipping','-cook','-stage','-pak','-compressed','-package','-nodebuginfo','-utf8output','-unrealexe=UnrealEditor-Cmd.exe','-AdditionalCookerOptions=-Multiprocess -DDC=ToyLocal -NoZenAutoLaunch -NoSound -nullrhi')
& "$root\Engine\Build\BatchFiles\RunUAT.bat" @flags *> $log
$code=$LASTEXITCODE
Get-Content $log -Tail 14
if($code){exit $code}
if(!(Test-Path "$dir\Saved\StagedBuilds\Windows\ToyWeapons.exe")){throw 'No staged game.'}
$manifest=(Get-Content "$dir\Saved\StagedBuilds\Windows\Manifest_UFSFiles_Win64.txt" | ForEach-Object {($_ -split "`t")[0].Replace('\','/')})
$art=Get-ChildItem "$dir\Content\Illuminations" -File -Filter *.png
foreach($image in $art){
    if("ToyWeapons/Content/Illuminations/$($image.Name)" -notin $manifest){throw "Missing runtime art $($image.Name). Update ToyWeapons.Build.cs and rebuild Shipping."}
}
Write-Host "Verified all $($art.Count) runtime textures in the staged manifest."
