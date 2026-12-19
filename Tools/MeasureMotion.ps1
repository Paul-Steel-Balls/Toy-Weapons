param([string]$Folder="$PSScriptRoot\..\Saved\Stability")
$ErrorActionPreference='Stop'
# Compare exactly the same 12 fixed-time frames. The central crop excludes UI
# and most of the passing stars. Movement itself contributes to these counts.
Add-Type -ReferencedAssemblies System.Drawing -TypeDefinition @"
using System;
using System.Drawing;
using System.Drawing.Imaging;
using System.IO;
using System.Runtime.InteropServices;
public class MotionCheck {
    static byte[] Read(string name){
        using(var bmp=new Bitmap(name)){
            if(bmp.Width!=1440 || bmp.Height!=900)throw new Exception("Expected 1440 x 900");
            var crop=new Rectangle(336,180,768,540);
            var data=bmp.LockBits(crop,ImageLockMode.ReadOnly,PixelFormat.Format32bppArgb);
            byte[] row=new byte[4*crop.Width];
            byte[] v=new byte[crop.Width*crop.Height];
            for(int y=0;y<crop.Height;y++){
                Marshal.Copy(IntPtr.Add(data.Scan0,data.Stride*y),row,0,row.Length);
                for(int x=0;x<crop.Width;x++) v[y*crop.Width+x]=(byte)((row[4*x]*19+row[4*x+1]*183+row[4*x+2]*54)>>8);
            }
            bmp.UnlockBits(data);return v;
        }
    }
    public static void Run(string path,int start){
        long total=0,extreme=0,variation=0,detail=0,swaps=0;
        byte[] a=null,b=null;
        for(int i=0;i<12;i++){
            byte[] c=Read(Path.Combine(path,"Frame"+(start+i)+".png"));
            if(i>1){
                total+=c.Length;
                for(int j=0;j<c.Length;j++){
                    int u=b[j]-a[j], v=c[j]-b[j];
                    variation+=Math.Abs(v);
                    if(Math.Abs(v)>18)extreme++;
                    if(u*v<0 && Math.Min(Math.Abs(u),Math.Abs(v))>8)swaps++;
                    if(j%768>0)detail+=Math.Abs(c[j]-c[j-1]);
                }
            }
            a=b;b=c;
        }
        Console.WriteLine("{0}  mean change {1:F3}  jumps {2}  reversals {3}  edge contrast {4:F3}",start,variation/(double)total,extreme,swaps,detail/(double)total);
    }
}
"@
foreach($start in 120,250,400){[MotionCheck]::Run((Resolve-Path -LiteralPath $Folder).Path,$start)}
