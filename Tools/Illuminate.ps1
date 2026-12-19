$ErrorActionPreference='Stop'
Add-Type -ReferencedAssemblies System.Drawing -TypeDefinition @"
using System;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
public class Engrave {
    Graphics g;
    Color C(string c){return ColorTranslator.FromHtml("#"+c);}
    void Disk(string c,float x,float y,float r){
        using(var b=new SolidBrush(C(c)))g.FillEllipse(b,x-r,y-r,2*r,2*r);}
    void Ring(string c,float x,float y,float r,float w){
        using(var p=new Pen(C(c),w))g.DrawEllipse(p,x-r,y-r,2*r,2*r);}
    void Shape(string c,params float[] xy){
        PointF[] pts=new PointF[xy.Length/2];
        for(int i=0;i<pts.Length;i++)pts[i]=new PointF(xy[i*2],xy[i*2+1]);
        using(var b=new SolidBrush(C(c)))g.FillPolygon(b,pts);}
    void Star(string c,float x,float y,float r){
        Shape(c,x,y-r,x+r*.2f,y-r*.2f,x+r*.8f,y,x+r*.2f,y+r*.2f,x,y+r,x-r*.2f,y+r*.2f,x-r*.8f,y,x-r*.2f,y-r*.2f);}
    public void Make(int n,string output){
        using(var bmp=new Bitmap(616,800))
        using(g=Graphics.FromImage(bmp)){
            g.SmoothingMode=SmoothingMode.AntiAlias;g.ScaleTransform(2,2);
            string edge="efc784", night="101729", white="fff2bd";
            string hue=new[]{"ff8839","52ded5","ffcd6d","ffa6ce","bbaaff"}[n];
            string top=new[]{"631e38","104269","253267","562c66","282356"}[n];
            var rand=new Random(120+n);
            g.Clear(C(night));
            using(var b=new LinearGradientBrush(new Rectangle(0,0,308,290),C(top),C(hue),90f))g.FillRectangle(b,8,8,292,274);
            for(int j=0;j<105;j++)Disk(white,rand.Next(12,296),rand.Next(11,246),rand.Next(1,4)*.42f);
            for(int j=0;j<3;j++) Ring(edge,154,150,88+j*17,1);
            Disk(top,154,150,85);
            for(int j=0;j<42;j++){
                g.TranslateTransform(154,150);g.RotateTransform(j*360f/42);
                Shape(edge,0,-119,1,-90,-1,-90);
                g.ResetTransform();g.ScaleTransform(2,2);}
            if(n==0){
                Shape("ed3936",154,227,113,217,89,184,94,128,118,149,115,102,149,48,154,89,194,126,201,99,220,161,212,194,194,219);
                Shape(hue,151,228,110,202,105,164,133,179,128,141,151,91,168,142,191,168,195,148,204,182,189,212);
                Shape(white,152,231,130,204,132,174,143,185,158,142,181,195,174,214);
                for(int j=0;j<8;j++)Star(white,95+rand.Next(125),rand.Next(34,126),6);
            } else if(n==1){
                for(int j=0;j<26;j++){int x=rand.Next(20,280),y=rand.Next(34,214);Shape(white,x,y,x-12,y+29,x-8,y+26);}
                Disk(hue,154,172,58);Shape(hue,98,157,154,44,210,157);
                Shape("2388ac",154,58,154,171,131,214,174,226,205,198,211,164);
                Disk(white,132,166,12);Star(white,158,130,21);
                for(int j=0;j<3;j++)using(var p=new Pen(C(white),2))g.DrawEllipse(p,68+j*12,220+j*4,172-j*24,32-j*8);
            } else if(n==2){
                for(int j=0;j<8;j++){
                    g.TranslateTransform(154,150);g.RotateTransform(45*j);
                    int tip=(j%2==0)?102:65;
                    Shape(hue,0,-tip,-19,-18,0,0);Shape("df7944",0,-tip,19,-18,0,0);
                    g.ResetTransform();g.ScaleTransform(2,2);}
                Ring(edge,154,150,70,3);Disk(night,154,150,29);Star(white,154,150,26);
            } else if(n==4){
                Shape(edge,154,52,226,94,216,163,196,198,154,232,112,198,92,163,82,94);
                Shape("6153bb",154,59,219,97,208,160,190,194,154,224,118,194,100,160,89,97);
                Shape(top,154,59,219,97,208,160,190,194,154,224);
                Disk(white,154,138,48);Disk(top,169,120,46);
                Star(white,174,112,30);Star(edge,153,104,9);Star(hue,187,139,12);
                for(int j=0;j<8;j++){Disk(edge,96+j*8,105-j*5,2);Disk(edge,212-j*8,105-j*5,2);}
            } else {
                for(int s=-1;s<=1;s+=2)for(int j=0;j<6;j++){
                    int x=154+s*(118-10*j),y=80+j*23;
                    Shape(j%2==0?hue:white,154,196+j*6,x,y,x-s*14,y+49);}
                Disk(hue,154,138,34);Disk(top,154,130,30);Star(white,154,113,23);
                Shape(white,154,153,112,234,196,234);}
            // The four borders are tiny landscapes: a village, a lake, an observatory and a procession.
            for(int k=0;k<3;k++)for(int j=0;j<15;j++){
                int x=j*23,y=rand.Next(174,216)+k*21+(int)(54*Math.Sin(j*.23));
                Shape(k==0?top:k==1?"263151":night,x-34,280,x,y,x+39,280);}
            for(int s=-1;s<=1;s+=2)for(int j=0;j<6;j++){
                int x=154+s*(118-18*j), y=202+j*9+rand.Next(20);
                if(n==0 || n==2 || n==4){
                    int h=n==2?rand.Next(20,55):rand.Next(12,28);
                    Shape(night,x-10,275,x-10,y,x+10,y,x+10,275);
                    Shape(night,x-16,y+3,x,y-h,x+16,y+3);
                    Shape(edge,x+2,y-h,x+16,y+3,x+10,y+3);
                    Disk(white,x,y-h,2);
                    for(int q=0;q<2;q++)for(int z=0;z<2;z++)
                        Shape(hue,x+q*8-6,y+7+z*12,x+q*8-2,y+7+z*12,x+q*8-2,y+13+z*12,x+q*8-6,y+13+z*12);
                }else if(n==1){
                    for(int q=0;q<6;q++)Shape(night,x-18+q*2,y+q*6,x,y-42+q*6,x+18-q*2,y+q*6);
                    for(int q=0;q<3;q++){
                        int z=rand.Next(68,219),b=rand.Next(238,275);
                        Shape(rand.Next(2)==0?hue:white,z-12,b,z,b-1,z+15,b,z,b+1);}
                }else{
                    Shape(night,x-16,278,x,y-4,x+18,278);
                    Disk(night,x,y-6,10); Disk(hue,x-s*4,y-6,2);
                    Star(white,x-s*7,y-25,6);
                }
            }
            for(int s=-1;s<=1;s+=2){
                for(int j=0;j<14;j++){
                    float x=154+s*(139-j*.55f),y=268-j*10;
                    Shape(edge,x,y,x-s*12,y-13,x-s*4,y-11);
                }
            }
            using(var b=new SolidBrush(C(night)))g.FillRectangle(b,0,276,308,124);
            for(int j=0;j<2;j++)using(var p=new Pen(C(edge),j==0?3:1))g.DrawRectangle(p,4+j*6,4+j*6,300-j*12,392-j*12);
            using(var p=new Pen(C(edge),2))g.DrawLine(p,11,276,297,276);
            Star(hue,154,276,17);Disk(night,42,45,26);Ring(edge,42,45,27,3);
            for(int x=0;x<2;x++){
                int p=x==0?18:290,s=x==0?1:-1;
                for(int j=0;j<3;j++)Shape(edge,p,287+j*9,p+s*(28-j*9),287,p,288+j*9);
                Star(edge,p+s*9,374,8);
                Shape(edge,p+s*14,374,p+s*54,373,p+s*65,374,p+s*54,375);
            }
            Ring(hue,42,45,22,1);
            for(int j=0;j<5;j++)Star(edge,266-j*12,26,j==0?9:3);
            bmp.Save(output,ImageFormat.Png);
        }
    }
}
"@
$engraver=New-Object Engrave
foreach($i in 0..4){$engraver.Make($i,"$PSScriptRoot\..\Content\Illuminations\$i.png")}
