param([switch]$Capture,[switch]$Smoke,[switch]$Mix,[switch]$Stability)
$ErrorActionPreference = 'Stop'
$root = $env:UE_ROOT
if (!$root) { $root = (Get-ItemProperty 'HKCU:\Software\Epic Games\Unreal Engine\Builds').'5.9' }
$dir = (Resolve-Path "$PSScriptRoot\..").Path
$local = "$dir\Saved\Play"
New-Item -ItemType Directory -Path "$local\Temp" -Force | Out-Null
$old = $env:TEMP,$env:TMP
try {
    $env:TEMP = $env:TMP = "$local\Temp"
    $flags = @("$dir\ToyWeapons.uproject",'-game','-windowed','-ResX=1440','-ResY=900','-nosplash',"-UserDir=$local","-abslog=$local\Game.log",'-d3d11','-Multiprocess','-DDC=ToyLocal',"-LocalDataCachePath=$dir\DerivedDataCache",'-DDC-ForceMemoryCache','-NoLiveCoding','-NoZenAutoLaunch','-NoCrashDialog')
    if ($Stability) { $Capture=$true; $Mix=$false; $flags += '-ToyStability','-UseFixedTimeStep','-FPS=60' }
    if ($Capture -or $Smoke) { # Captures and smoke tests need no editor control server or fixed port.
        $flags += '-unattended','-RenderOffscreen','-DisablePlugins=ModelContextProtocol','-ini:EditorPerProjectUserSettings:[/Script/ModelContextProtocol.ModelContextProtocolSettings]:bAutoStartServer=False,[/Script/ModelContextProtocol.ModelContextProtocolSettings]:bAutoStartServerExternallyManaged=False'
        if ($Capture -and $Mix) { $flags += '-DeterministicAudio','-UseFixedTimeStep','-FPS=30' }
        else { $flags += '-NoSound' }
    }
    if ($Capture) { $flags += '-ToyCapture' }
    if ($Smoke) { $flags += '-ExecCmds=quit' }
    & "$root\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" @flags
    $result = $LASTEXITCODE
} finally { $env:TEMP,$env:TMP = $old }
exit $result


