$root = (Get-ItemProperty 'HKCU:\Software\Epic Games\Unreal Engine\Builds').'5.9'
$dir = (Resolve-Path "$PSScriptRoot\..").Path
$local = "$dir\Saved\Bake"
New-Item -ItemType Directory -Path "$local\Temp" -Force | Out-Null
$old=$env:TEMP,$env:TMP
try {
    $env:TEMP=$env:TMP="$local\Temp"
    & "$root\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "$dir\ToyWeapons.uproject" -run=pythonscript "-script=$dir\Tools\Materials.py" -EnablePlugins=PythonScriptPlugin -NullRHI -unattended -Multiprocess "-UserDir=$local" "-abslog=$local\Materials.log" -DDC=ToyLocal "-LocalDataCachePath=$dir\DerivedDataCache" -NoZenAutoLaunch -NoSound -nosplash
    $result=$LASTEXITCODE
} finally { $env:TEMP,$env:TMP=$old }
exit $result
