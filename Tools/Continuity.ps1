# Run from a Git checkout after recording the tested game revision.
$ErrorActionPreference='Stop'
$root=(Resolve-Path "$PSScriptRoot\..").Path
$index=Get-Content "$root\AGENTS.md" -Raw
foreach($name in 'HANDOFF','README','GAME_DESIGN','ROADMAP','DEVELOPMENT','DECISIONS','KNOWN_ISSUES','OWNER_ACTION_REQUIRED','PROGRESS','CHANGELOG','QUALITY_STANDARDS','ART_DIRECTION','AUDIO_DIRECTION','ASSET_REGISTRY'){
    $file="$name.md"
    if(!(Test-Path -LiteralPath "$root\$file" -PathType Leaf) -or !$index.Contains("($file)")){throw "Missing document or AGENTS link: $file"}
    if($name -ne 'OWNER_ACTION_REQUIRED' -and !(Get-Content "$root\$file" -Raw).Trim()){throw "Empty $file"}
}
$registry=Get-Content "$root\ASSET_REGISTRY.md" -Raw
foreach($asset in Get-ChildItem "$root\Content" -File -Recurse){
    if(!$registry.Contains($asset.Name)){throw "Check provenance: $($asset.FullName)"}
}
$handoff=Get-Content "$root\HANDOFF.md" -Raw
if($handoff -notmatch 'Latest verified game commit: `([a-f0-9]{40})`'){throw 'Record the full game commit in HANDOFF.md'}
$revision=$Matches[1]
git -C $root merge-base --is-ancestor $revision HEAD
if($LASTEXITCODE){throw "Game revision missing from current history: $revision"}
$paths=@('Source','Tests','Config','Content','ToyWeapons.uproject','Play Toy Weapons.cmd','Tools',':(exclude)Tools/Continuity.ps1')
git -C $root diff --exit-code --stat $revision -- @paths
if($LASTEXITCODE){throw 'Game or tool changes since handoff. Review and verify before updating the game revision.'}
$extra=git -C $root ls-files --others --exclude-standard -- @paths
if($LASTEXITCODE -or $extra){throw "Review untracked game files: $extra"}
Write-Host "Continuity checks passed for $revision"
