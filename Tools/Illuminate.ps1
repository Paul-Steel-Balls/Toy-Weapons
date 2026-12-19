param([switch]$RunOnly,[switch]$MasksOnly)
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
    public void Mask(int m,string output){
        using(var bmp=new Bitmap(512,512))
        using(g=Graphics.FromImage(bmp)){
            g.SmoothingMode=SmoothingMode.AntiAlias;
            g.TranslateTransform(256,256);g.ScaleTransform(2,2);
            string black="10152e", liner="070c1b", gold="ffc677", tip="fff5cc";
            string a=new[]{"ff9148","ff8cba","83efff"}[m],b=new[]{"b33143","a1377a","286497"}[m];
            string shadow=new[]{"632040","552956","303070"}[m];
            Disk(liner,0,0,125);Ring(gold,0,0,121,3);Ring(b,0,0,116,2);
            using(var sky=new LinearGradientBrush(new Rectangle(-110,-110,220,220),C(black),C(shadow),90f))
                g.FillEllipse(sky,-110,-110,220,220);
            for(int n=0;n<48;n++){
                var state=g.Save();g.RotateTransform(n*7.5f);
                Shape(n%2==0?gold:b,0,-119,-1,-113,0,n%3==0?-88:-104,1,-113);
                if(n%6==0)Star(tip,0,-112,4);
                g.Restore(state);
            }
            Ring(a,0,0,94,1);Ring(gold,0,0,76,1);
            Disk(b,0,-26,55);Disk(black,0,-17,52);
            Star(tip,0,-83,10);
            var rand=new Random(451+m);
            for(int j=0;j<64;j++){
                int x=rand.Next(-96,96),y=rand.Next(-96,96);
                if(x*x+y*y<9110)Disk(tip,x,y,j%3==0?1.4f:.7f);
            }
            for(int s=-1;s<=1;s+=2){
                var state=g.Save();g.ScaleTransform(s,1);
                if(m==0){
                    Shape(gold,2,-16,54,-58,103,-64,90,-17,62,11,85,28,71,69,29,53,2,23);
                    Shape(b,3,-10,51,-52,99,-61,83,-20,53,11,79,29,66,62,29,47,6,23);
                    for(int j=0;j<5;j++) Shape(j%2==0?a:shadow,16,8,92-j*4,-56+j*10,85-j*4,-44+j*10);
                    Shape(shadow,12,9,49,14,68,35,64,59,39,39);
                    Disk(gold,50,-17,18);Disk(black,49,-16,13);Star(tip,48,-15,10);
                    Disk(a,48,32,8);Disk(gold,48,32,4);
                    Shape(gold,4,-19,20,-57,34,-67,23,-54);Disk(tip,34,-67,4);
                }else if(m==1){
                    for(int j=0;j<6;j++){
                        float x=106-j*6,y=-61+j*22;
                        Shape(gold,2,22+j*7,x,y,x-7,y+23,19,52+j*5);
                        Shape(j%2==0?a:b,5,24+j*7,x-4,y+6,x-10,y+21,20,49+j*5);
                    }
                    Shape(shadow,0,7,60,-16,49,23,20,46,0,61);
                    Shape(a,0,-5,15,-68,32,-45,18,9);
                    Shape(tip,0,-5,15,-65,18,-40,10,-4);
                    Disk(gold,64,-61,7);Ring(a,64,-61,12,1);
                    for(int j=0;j<3;j++)Disk(tip,54+6*j,47+7*j,3-j*.6f);
                }else{
                    Shape(gold,0,-7,87,-71,80,-13,92,28,51,64,0,90);
                    Shape(b,0,-4,82,-63,74,-8,85,27,40,69,0,86);
                    for(int j=0;j<5;j++)Shape(j%2==0?a:shadow,0,62,84-j*6,21+j*9,38-j*7,67+j*4);
                    Disk(black,37,4,41);Ring(gold,37,4,37,3);Ring(b,37,4,32,1.5f);
                    Disk(a,35,5,21);Disk(black,33,5,15);Star(tip,32,4,10);
                    Shape(a,3,-8,23,-50,82,-62,63,-41,26,-28);
                    Shape(tip,6,-9,30,-36,77,-57,61,-39,26,-22);
                }
                g.Restore(state);
            }
            if(m==0){
                Shape(gold,0,-28,18,11,0,89,-18,11);Shape(shadow,0,-10,13,11,0,77,-13,11);
                Disk(black,0,-6,19);Ring(gold,0,-6,18,2);Star(tip,0,-6,14);
                for(int j=0;j<3;j++)Disk(a,0,25+j*13,6-j);
            }else{
                if(m==1){
                    Disk(gold,0,2,39);Disk(black,0,4,36);
                    for(int s=-1;s<=1;s+=2){Disk(a,s*16,5,7);Star(tip,s*16,5,6);}
                }
                Shape(gold,0,4,12,19,0,48,-12,19);Shape(b,0,7,0,43,10,20);
                Star(tip,0,-33,15);
            }
            Star(tip,0,101,9);
            bmp.Save(output,ImageFormat.Png);
        }
    }
    public void Make(int n,string output){
        using(var bmp=new Bitmap(616,800))
        using(g=Graphics.FromImage(bmp)){
            g.SmoothingMode=SmoothingMode.AntiAlias;g.ScaleTransform(2,2);
            string edge="efc784", night="101729", white="fff2bd";
            string hue=new[]{"ff8839","52ded5","ffcd6d","ffa6ce","bbaaff","ffce53","68f4c0","91e9fa","ff93a3","c8aeff","ff6931","f27354","82cafa","aaff77","95f6d3","91ebff","ce8bff","ff9747","6ff5aa","ef92e8","7cbfff"}[n];
            string top=new[]{"631e38","104269","253267","562c66","282356","902552","12505b","143e72","77184c","48258a","922036","5b243b","252970","11605e","234776","3b4180","4c2578","85234b","16484b","4b225d","202e69"}[n];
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
            } else if(n==5){
                // Three golden fruits beneath a crown of leaves.
                for(int s=-1;s<=1;s+=2){
                    Shape("6ee2a3",154,110,154+74*s,68,154+56*s,110,154+30*s,120);
                    Shape("20755b",154,113,154+74*s,68,154+40*s,109);}
                Star(white,154,76,24);
                for(int j=0;j<3;j++){
                    int x=108+j*46,y=j==1?178:144;
                    Disk(night,x,y,44);Disk("f9843b",x,y,41);Disk(hue,x-5,y-6,34);
                    Star(white,x-12,y-14,14);}
            } else if(n==6){
                for(int j=0;j<3;j++){
                    int x=97+j*57,y=j==1?44:98;
                    Shape(edge,x-6,y+77,x+6,y+77,x+4,232,x-4,232);
                    for(int i=0;i<3;i++){
                        int w=39+i*7,h=y+i*36;
                        Shape(hue,x,h,x-w,h+83,x+w,h+83);
                        Shape("257c84",x,h,x,h+83,x+w,h+83);
                        Star(white,x,h,11);}}
            } else if(n==7){
                for(int j=0;j<4;j++){
                    g.TranslateTransform(154,145);g.RotateTransform(28+j*90);
                    Shape(hue,0,0,0,-108,47,-82,40,-47);
                    Shape(white,0,-108,10,-34,0,0);
                    Shape("4387bb",0,0,40,-47,20,-49);
                    g.ResetTransform();g.ScaleTransform(2,2);}
                Disk(night,154,145,24);Star(white,154,145,22);
            } else if(n==8){
                Disk(edge,154,222,35);Disk(top,154,210,32);
                Shape(hue,64,116,244,116,221,170,185,191,123,191,87,170);
                Shape("a03866",154,116,244,116,221,170,185,191,154,191);
                for(int j=0;j<5;j++)Disk(white,83+35*j,115,12);
                Star(white,154,154,23);Star(white,154,75,34);
                Star(edge,105,77,13);Star(edge,203,77,13);
            } else if(n==9){
                for(int s=-1;s<=1;s+=2){
                    int x=154+s*48;
                    Disk(hue,x,135,55);Disk(top,x+s*18,121,47);
                    Ring(white,x,135,56,2);Star(white,x+s*15,117,25);
                    for(int j=0;j<3;j++)Ring(edge,x,135,64+j*7,1);}
                Star(white,154,171,46);Star(white,154,77,14);
            } else if(n==10){
                for(int s=-1;s<=1;s+=2)for(int j=0;j<5;j++){
                    int x=154+s*(116-11*j),y=58+30*j;
                    Shape(j%2==0?edge:hue,154,146,x,y,x-13*s,y+44,154,209);}
                Shape(white,154,231,127,154,150,116,143,70,182,100,164,101,181,158);
                Disk(night,155,91,3);Star(white,154,44,16);
            } else if(n==11){
                Shape(edge,78,154,236,154,209,184,180,189,176,208,201,222,104,222,129,208,125,189,96,184);
                Shape("a64e56",78,163,222,163,194,181,115,181);
                Shape(hue,98,148,170,59,184,74,110,149);
                Shape(white,122,60,151,32,216,88,185,120);
                Shape(hue,122,60,185,120,178,130,112,73);
                Star(white,142,144,28);Star(hue,93,96,13);Star(white,214,132,14);
            } else if(n==12){
                for(int s=-1;s<=1;s+=2){
                    Shape(hue,154,137,154+92*s,109,154+92*s,213,154,228);
                    Shape(white,154,137,154+74*s,88,154+74*s,196,154,218);
                    for(int j=0;j<4;j++)Shape(top,154+13*s,142+j*17,154+62*s,112+j*18,154+62*s,119+j*18,154+13*s,146+j*17);}
                Star(edge,154,77,47);Star(white,154,77,28);
            } else if(n==13){
                for(int s=-1;s<=1;s+=2){
                    Shape(hue,154,136,154+s*54,61,154+s*101,71,154+s*87,130,154,156);
                    Shape("3d99ae",154,153,154+s*72,137,154+s*60,198,154,160);
                    Shape(white,154,140,154+s*86,81,154+s*35,131);
                    Star(white,154+s*79,179,13);}
                Disk(night,154,144,21);Disk(edge,154,184,33);Star(white,154,184,32);
                Star(white,154,68,20);
            } else if(n==14){
                for(int s=-1;s<=1;s+=2){
                    g.TranslateTransform(154,144);g.RotateTransform(90*s);
                    using(var p=new Pen(C(hue),17))g.DrawArc(p,-72,-72,144,144,-65,120);
                    Shape(white,73,83,14,82,57,29);
                    g.ResetTransform();g.ScaleTransform(2,2);}
                Star(white,154,144,40);
            } else if(n==15){
                Shape(edge,154,51,224,119,154,225,84,119);
                Shape("3582af",154,61,213,120,154,209,95,120);
                Shape(hue,154,61,183,120,154,209,123,120);
                Shape(white,154,61,183,120,154,111,123,120);
                Star(white,199,121,25);Star(white,102,154,14);
            } else if(n==16){
                for(int j=0;j<16;j++){
                    g.TranslateTransform(154,141);g.RotateTransform(j*22.5f);
                    Shape(edge,0,-101,12,-58,-12,-58);
                    g.ResetTransform();g.ScaleTransform(2,2);}
                Disk(white,154,141,69);Disk(night,149,135,65);Star(hue,154,141,26);
            } else if(n==17){
                Shape(hue,72,160,243,42,155,211);
                Shape(white,92,154,211,77,150,184);
                Disk(hue,116,177,55);Disk("cc3c67",116,177,44);
                Star(white,116,177,44);Star(white,211,136,17);Star(white,110,90,14);
            } else if(n>=18){
                // Celestial cousins of the hooded figures in the village.
                string cloak=new[]{"16775a","733c9a","324da3"}[n-18];
                string trim=new[]{"d4f783","ffd0ef","ffdf89"}[n-18];
                for(int i=0;i<2;i++)Ring(white,154,134,99+6*i,1);
                for(int s=-1;s<=1;s+=2){
                    int x=154+s*52;
                    for(int j=0;j<4;j++){
                        int h=58+j*21,w=116-j*5;
                        Shape(j%2==0?edge:hue,x,151,154+w*s,h,154+(w-8)*s,h+39,x,180);}
                    Disk(edge,154+s*82,153,12);Disk(cloak,154+s*82,153,9);
                    Star(white,154+s*82,180,10);
                }
                Shape(cloak,154,140,268,257,40,257);
                Shape(hue,154,147,224,243,84,243);
                Disk(night,154,139,83);Disk(hue,154,137,80);
                Disk(cloak,154,143,75);
                Disk(edge,154,148,64);Disk(night,154,148,61);
                for(int s=-1;s<=1;s+=2){
                    int x=154+s*25;
                    Disk(cloak,x,147,13);Disk(trim,x,144,9);Disk(white,x-2,141,5);
                    Shape(hue,x+s*10,166,x+s*21,162,x+s*17,170);
                    Star(trim,154+s*65,206,14);
                    if(n==18){
                        for(int j=0;j<3;j++){
                            int h=38+j*24;
                            Shape(j%2==0?hue:trim,154,88+j*14,154+s*(66+7*j),h,154+s*48,h+30);}
                        Disk("ff844b",154+s*48,86,10);Disk(white,151+s*48,83,3);
                    }else if(n==19){
                        Disk(edge,154+s*42,78,35);Disk(cloak,154+s*51,65,32);
                        Star(trim,154+s*54,56,16);
                    }else{
                        Shape(edge,154,96,154+s*66,47,154+s*48,98);
                        Shape(hue,154,92,154+s*43,66,154+s*36,99);
                        Star(white,154+s*65,47,10);
                    }
                }
                Shape(trim,154,27,173,79,154,113,135,79);
                Shape(cloak,154,42,166,79,154,97,142,79);
                Star(white,154,75,12);
                Disk(edge,154,216,16);Disk(top,154,216,13);Star(trim,154,216,11);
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
                if(n==0 || n==2 || n==4 || n==7 || n==11 || n==12){
                    int h=n==2?rand.Next(20,55):rand.Next(12,28);
                    Shape(night,x-10,275,x-10,y,x+10,y,x+10,275);
                    Shape(night,x-16,y+3,x,y-h,x+16,y+3);
                    Shape(edge,x+2,y-h,x+16,y+3,x+10,y+3);
                    Disk(white,x,y-h,2);
                    for(int q=0;q<2;q++)for(int z=0;z<2;z++)
                        Shape(hue,x+q*8-6,y+7+z*12,x+q*8-2,y+7+z*12,x+q*8-2,y+13+z*12,x+q*8-6,y+13+z*12);
                }else if(n==1 || n==5 || n==6 || n==13){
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
$faces='Moth','Nightingale','Owl'
foreach($m in 0..2){$engraver.Mask($m,"$PSScriptRoot\..\Content\Illuminations\$($faces[$m]).png")}
if($MasksOnly){return}
$first=if($RunOnly){5}else{0}
foreach($i in $first..20){$engraver.Make($i,"$PSScriptRoot\..\Content\Illuminations\$i.png")}
