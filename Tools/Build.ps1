param([ValidateSet('ToyWeaponsEditor','ToyWeapons')][string]$Target = 'ToyWeaponsEditor')
$ErrorActionPreference='Stop'
$root = $env:UE_ROOT
if (!$root) { $root = (Get-ItemProperty 'HKCU:\Software\Epic Games\Unreal Engine\Builds').'5.9' }
$dir = (Resolve-Path "$PSScriptRoot\..").Path
$local = "$dir\Saved\Build"
New-Item -ItemType Directory -Path "$local\Temp" -Force | Out-Null
$old = $env:TEMP,$env:TMP,$env:DOTNET_CLI_HOME
try {
    $env:TEMP = $env:TMP = "$local\Temp"
    $env:DOTNET_CLI_HOME = $local
    $session = [guid]::NewGuid().ToString()
    # Provide a session ID so UBT does not rotate the user's shared Trace.uba.
    Write-Host "Generating the Unreal 5.9 action graph for $Target ..."
    $configuration=if($Target -eq 'ToyWeapons'){'Shipping'}else{'Development'}
    & "$root\Engine\Build\BatchFiles\Build.bat" $Target Win64 $configuration "-Project=$dir\ToyWeapons.uproject" "-Session=$session" "-Log=$local\Build.txt" "-WriteOutdatedActions=$local\Actions-$session.json" -NoUBA -WaitMutex -NoHotReloadFromIDE > "$local\Export.txt"
    $file = "$local\Actions-$session.json"
    if ($LASTEXITCODE -ne 0) {
        $log = Get-Content "$local\Build.txt" -Raw
        if (!(Test-Path $file) -or !$log.Contains("Exported build actions to $file") -or
            !$log.Contains('UBA executor is not expected to be invoked from a recursive UBT call.') -or
            !$log.Contains('Unhandled 1 aggregate exceptions')) {
            Get-Content "$local\Export.txt" -Tail 24
            throw "Build action generation failed. See $local\Build.txt"
        }
        Write-Warning "UBA cannot execute in export mode. Running the exported graph locally. Details in $local\Export.txt"
    }
    $jobs = @((Get-Content $file -Raw | ConvertFrom-Json).Actions)
    # Both targets use project-local actions with checked output paths.
    $done = @{}
    while ($done.Count -lt $jobs.Count) {
        $before = $done.Count
        foreach ($job in $jobs) {
            if ($done.ContainsKey($job.Id)) {continue}
            if ($job.PrerequisiteActions | Where-Object { !$done.ContainsKey($_) } | Measure-Object | Where-Object Count -gt 0) {continue}
            foreach ($path in $job.ProducedItems) {
                if (![IO.Path]::GetFullPath($path).StartsWith("$dir\",[StringComparison]::OrdinalIgnoreCase)) {throw "External output $path"}
            }
            $exe = Split-Path $job.CommandPath -Leaf
            # The standalone target stages runtime DLLs and the Windows resource.
            # Handle only literal engine copies. Never execute the exported shell.
            if ($exe -eq 'cmd.exe' -and $job.Type -eq 'BuildProject' -and
                $job.CommandArguments -match '^/C "copy /Y "([^"]+)" "([^"]+)" 1>nul"$') {
                $from=[IO.Path]::GetFullPath($Matches[1])
                $to=[IO.Path]::GetFullPath($Matches[2])
                if(!$from.StartsWith("$root\Engine\",[StringComparison]::OrdinalIgnoreCase) -or
                    $to -notin $job.ProducedItems -or [IO.Path]::GetExtension($to) -notin '.rc2','.dll'){
                    throw 'Unexpected runtime copy'
                }
                [IO.Directory]::CreateDirectory((Split-Path -Parent $to)) | Out-Null
                Copy-Item -LiteralPath $from -Destination $to -Force
                $done[$job.Id]=$true
                continue
            }
            if ($exe -notin 'cl.exe','link.exe','rc.exe','dotnet.exe') {throw "Unexpected tool $exe"}
            Write-Host "Building $($job.StatusDescription)"
            $params = $job.CommandArguments
            if ($exe -eq 'dotnet.exe') {
                if ($job.Type -ne 'WriteMetadata') { throw 'Unexpected dotnet action' }
                $params += " -Log=$local\Metadata.txt"
            }
            $info = New-Object System.Diagnostics.ProcessStartInfo
            $info.FileName = $job.CommandPath
            if($exe -eq 'link.exe'){
                $sdkBin='C:\Program Files (x86)\Windows Kits\10\bin\10.0.26100.0\x64'
                $info.EnvironmentVariables['PATH']="$sdkBin;$env:PATH"
            }
            $info.Arguments = $params
            $info.WorkingDirectory = $job.WorkingDirectory
            $info.UseShellExecute = $false
            $info.CreateNoWindow = $true
            $info.RedirectStandardOutput = $true
            $info.RedirectStandardError = $true
            $proc = [Diagnostics.Process]::Start($info)
            $stdout = $proc.StandardOutput.ReadToEndAsync()
            $stderr = $proc.StandardError.ReadToEndAsync()
            $proc.WaitForExit()
            if ($stdout.Result) {Write-Host $stdout.Result}
            if ($stderr.Result) {Write-Host $stderr.Result}
            if ($proc.ExitCode) { throw "$exe failed with $($proc.ExitCode)" }
            $done[$job.Id] = $true
        }
        if ($done.Count -eq $before) { throw 'Unresolved prerequisites' }
    }
    if ($Target -eq 'ToyWeapons') {
        if(!(Test-Path "$dir\Binaries\Win64\ToyWeapons-Win64-Shipping.exe")){throw 'Missing shipping binary'}
    } elseif (!(Test-Path "$dir\Binaries\Win64\UnrealEditor-ToyWeapons.dll") -or !(Test-Path "$dir\Binaries\Win64\UnrealEditor.modules")) {
        throw 'Unreal editor module or module manifest is missing'
    }
    Write-Host "Completed $($done.Count) local actions."
    $result = 0
} finally {
    $env:TEMP,$env:TMP,$env:DOTNET_CLI_HOME = $old
}
exit $result


