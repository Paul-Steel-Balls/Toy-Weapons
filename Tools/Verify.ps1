$ErrorActionPreference='Stop'
$project=(Resolve-Path "$PSScriptRoot\..").Path
$log=Get-Content "$project\Saved\Play\Game.log" -Raw
foreach($line in @('Toy input smoke passed','Rain rescue passed','Automatic fire pause passed','Moon Veil passed','Double veil passed','Concord ending passed','Forecast passed','Lesson passed','Guided finish','Replay passed','Starfall run passed','Founder sequence passed','Three masks passed','Local run replay passed','Turn mode passed','Picture mode passed','Card history passed','World reactions passed','LogExit: Exiting.')) {
    if (!$log.Contains($line)) {throw "Capture incomplete. Missing $line"}
}
if($log -match 'Log\w+: Error:|Fatal error:|Multiple directional lights are competing'){throw 'Engine logged errors. Check Saved/Play/Game.log'}
Add-Type -AssemblyName System.Drawing
foreach($shot in @('Village','Hearth','Planet','System','City','Citizen','Sable','Oracle','Veil','DoubleVeil','Concord','Forecast','SpentRain','Wildfire','Grain','Timber','Guide','Title','Lesson','LessonSable','LessonRain','LessonSpent','LessonSafe','LessonFaith','LessonVeil','LessonSaved','Duel','Finish','Draft','GiftPreview','TwinSong','SecondDraft','LastDraft','EightCards','Visitor','RunWon','RunLost','PairReady','PipPower','Pip','PipBloom','StarWings','JunBloom','MiriBloom','SunMoth','BirdSong','StarOwl','FoodSafe','SongShield','OwlReply','ContinueRun','Resumed','TurnMode','PictureMode','FoodPreview','SunfruitPaid','FaithPaid','RainHistory','RainGarden','SunOrchard','VillageStar','SkyScore','RaisingHome','NewHome','NewFollowers')){
    if(!$log.Contains('Screenshot "'+$shot+'"')){throw "Missing screenshot $shot in most recent play log"}
    $image=[Drawing.Bitmap]::new("$project\Saved\$shot.png")
    try {
        if ($image.Width -ne 1440 -or $image.Height -ne 900) {throw "Unexpected dimensions for $shot"}
        $colors=@{}
        for ($x=100;$x -lt 1340;$x+=60){
            for ($y=150;$y -lt 650;$y+=50){ $colors[$image.GetPixel($x,$y).ToArgb()]=$true }
        }
        if($colors.Count -lt 30){throw "$shot lacks scene detail"}
        Write-Host "$shot verified"
    } finally {$image.Dispose()}
}
Write-Host 'In-engine input, rescue and sixty-five scene checks passed.'
