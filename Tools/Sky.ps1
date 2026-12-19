Add-Type -ReferencedAssemblies System.Drawing -TypeDefinition @"
using System;
using System.Drawing;
public static class Nebula {
    static Random rand=new Random(1573);
    static double[,] cells=new double[512,512];
    static double mix(double a,double b,double f){return a+(b-a)*f*f*(3-2*f);}
    static double sample(double u,double v,int scale){
        double x=u*scale,y=v*scale;
        int a=(int)x%scale,b=(int)y%scale,c=(a+1)%scale,d=(b+1)%scale;
        return mix(mix(cells[a,b],cells[c,b],x-(int)x),mix(cells[a,d],cells[c,d],x-(int)x),y-(int)y);
    }
    static int chan(double f){return (int)Math.Min(255,Math.Max(0,f));}
    public static void Bake(string path){
        for(int i=0;i<512;i++)for(int j=0;j<512;j++)cells[i,j]=rand.NextDouble();
        using(var im=new Bitmap(2048,1024)){
            for(int x=0;x<2048;x++)for(int y=0;y<1024;y++){
                double u=x/2048.0,v=y/1024.0;
                double t=0,amp=1;
                for(int k=4;k<=512;k*=2){t+=(sample(u,v,k)-.5)*amp;amp*=.63;}
                double dist=(v-.52-.22*Math.Sin(u*12.566)-.16*t);
                double glow=Math.Exp(-dist*dist*16)*Math.Max(.06,.58+t);
                glow+=Math.Exp(-Math.Abs(dist+.04*t)*43)*(.35+sample(u,v,32));
                double dust=rand.NextDouble()*3;
                double red=sample(u,v,8);
                double stars=rand.NextDouble()<.011?rand.NextDouble()*158:0;
                im.SetPixel(x,y,Color.FromArgb(chan(14+dust+glow*(8+100*red)+stars),chan(24+dust+glow*(102-77*red)+stars),chan(49+dust+glow*121+stars)));
            }
            im.Save(path,System.Drawing.Imaging.ImageFormat.Png);
        }
        using(var halo=new Bitmap(768,768)){
            for(int x=0;x<768;x++)for(int y=0;y<768;y++){
                double u=x/384.0-1,v=y/384.0-1;
                double r=Math.Sqrt(u*u+v*v),a=Math.Atan2(v,u);
                double rays=.16*Math.Pow(Math.Abs(Math.Cos(6*a)),40)+.08*Math.Pow(Math.Abs(Math.Sin(34*a)),16);
                double c=(Math.Exp(-r*4)*1.7+Math.Exp(-r*9)+rays*Math.Exp(-r*2))*Math.Max(0,1-r*r);
                halo.SetPixel(x,y,Color.FromArgb(chan(255*c),chan(255*c),chan(255*c)));
            }
            halo.Save(System.IO.Path.Combine(System.IO.Path.GetDirectoryName(path),"Halo.png"),System.Drawing.Imaging.ImageFormat.Png);
        }
        using(var sun=new Bitmap(1024,512)){
            for(int x=0;x<1024;x++)for(int y=0;y<512;y++){
                double u=x/1024.0,v=y/512.0;
                double q=sample(u,v,16)*.4+sample(u,v,64)*.4+sample(u,v,128)*.2;
                double l=.5+.5*Math.Sin(42*v+9*q);
                sun.SetPixel(x,y,Color.FromArgb(255,chan(78+138*q+34*l),chan(13+97*q*q+28*l)));
            }
            sun.Save(System.IO.Path.Combine(System.IO.Path.GetDirectoryName(path),"Sun.png"),System.Drawing.Imaging.ImageFormat.Png);
        }
    }
}
"@
[Nebula]::Bake("$PSScriptRoot\..\Content\Illuminations\Sky.png")

