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
            string hue=new[]{"ff8839","52ded5","ffcd6d","ffa6ce"}[n];
            string top=new[]{"631e38","104269","253267","562c66"}[n];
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
            } else {
                for(int s=-1;s<=1;s+=2)for(int j=0;j<6;j++){
                    int x=154+s*(118-10*j),y=80+j*23;
                    Shape(j%2==0?hue:white,154,196+j*6,x,y,x-s*14,y+49);}
                Disk(hue,154,138,34);Disk(top,154,130,30);Star(white,154,113,23);
                Shape(white,154,153,112,234,196,234);}
            for(int k=0;k<3;k++)for(int j=0;j<12;j++){
                int x=j*26,y=rand.Next(159,212)+k*23+(int)(60*Math.Sin(j*.28));
                Shape(k==0?top:k==1?"263151":night,x-40,280,x,y,x+49,280);}
            using(var b=new SolidBrush(C(night)))g.FillRectangle(b,0,276,308,124);
            for(int j=0;j<2;j++)using(var p=new Pen(C(edge),j==0?3:1))g.DrawRectangle(p,4+j*6,4+j*6,300-j*12,392-j*12);
            using(var p=new Pen(C(edge),2))g.DrawLine(p,11,276,297,276);
            Star(hue,154,276,17);Disk(night,42,45,26);Ring(edge,42,45,27,3);
            Star(edge,27,374,8);Star(edge,281,374,8);
            bmp.Save(output,ImageFormat.Png);
        }
    }
}
"@
$engraver=New-Object Engrave
foreach($i in 0..3){$engraver.Make($i,"$PSScriptRoot\..\Content\Illuminations\$i.png")}
