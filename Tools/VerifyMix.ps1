# Review the offline Unreal master, not just the dry synthesis.
$ErrorActionPreference='Stop'
$root=(Resolve-Path "$PSScriptRoot\..").Path
$wav=Get-Item "$root\Saved\ToyMix.wav"
$log=Get-Item "$root\Saved\Play\Game.log"
if (!(Select-String -Path $log.FullName -Pattern 'LogInit: Command Line:.*-DeterministicAudio' -Quiet) -or
    $wav.LastWriteTimeUtc -lt (Get-Item "$root\Saved\Concord.png").LastWriteTimeUtc) {
    throw 'Run Tools/Play.ps1 -Capture -Mix first.'
}
if(!('ToyMixReview' -as [type])){
Add-Type -TypeDefinition @'
using System;
using System.IO;
public static class ToyMixReview {
    public static void Check(string file){
        using(var input=new BinaryReader(File.OpenRead(file))){
            if(input.ReadUInt32()!=0x46464952)throw new Exception("Missing RIFF");
            input.ReadInt32();
            if(input.ReadUInt32()!=0x45564157)throw new Exception("Missing WAVE");
            int rate=0,channels=0;
            while(input.BaseStream.Position+8<=input.BaseStream.Length){
                uint id=input.ReadUInt32();
                int bytes=input.ReadInt32();
                long next=input.BaseStream.Position+bytes+(bytes&1);
                if(bytes<0 || next>input.BaseStream.Length+1)throw new Exception("Truncated WAV");
                if(id==0x20746d66){
                    if(input.ReadInt16()!=1)throw new Exception("Expected PCM");
                    channels=input.ReadInt16(); rate=input.ReadInt32();
                    input.ReadInt32(); input.ReadInt16();
                    if(input.ReadInt16()!=16)throw new Exception("Expected 16-bit");
                }
                if(id==0x61746164 && rate>0 && channels>0){
                    int peak=0,quiet=0,longest=0,quietEnd=0,frames=bytes/(2*channels);
                    double rms=0;
                    for(int i=0;i<frames;i++){
                        int level=0;
                        for(int c=0;c<channels;c++){
                            int x=input.ReadInt16();
                            level=Math.Max(level,Math.Abs(x));
                            rms+=(double)x*x;
                        }
                        peak=Math.Max(peak,level);
                        quiet=level<3?quiet+1:0;
                        if(quiet>longest){longest=quiet;quietEnd=i;}
                        if(i%rate==rate-1){
                            if(i/rate<54) Console.Write("{0}:{1:F0} ",i/rate,Math.Sqrt(rms/(rate*channels)));
                            rms=0;
                        }
                    }
                    Console.WriteLine("\n{0} Hz, {1} channels, {2:F2}s, peak {3}, longest quiet span {4:F2}s",rate,channels,(double)frames/rate,peak,(double)longest/rate);
                    if(quietEnd<15*rate || quietEnd>17*rate || peak<1000 || peak>=32767 || frames<50*rate || frames>54*rate || longest<rate || longest>3*rate)
                        throw new Exception("Inspect capture duration, peak and mute interval");
                    return;
                }
                input.BaseStream.Position=next;
            }
            throw new Exception("Missing WAV data");
        }
    }
}
'@
}
[ToyMixReview]::Check($wav.FullName)
