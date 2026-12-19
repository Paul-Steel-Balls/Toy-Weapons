#pragma once
#include "Glass.h"
#include <algorithm>

namespace SeedSong
{
// 80 bpm, eight bars. The other world answers the same fifth in reverse.
struct Scene
{
    bool sable=false, masonry=false, tower=false, lit=false, rain=false, danger=false;
    float nearField=0;
};
struct Player
{
    static constexpr int Beat=Glass::Rate*3/4;
    int cursor=0;
    uint32_t state=1701;
    double wind=0,wood=0,drip=0,pop=0;
    double answer=0,pluck=0,bells=0,nearby=0,fire=0,water=0,duck=0;
    static double note(double hz,double age,double fall)
    {
        double phase=6.28318530718*hz*age;
        return (1-std::exp(-90*age))*std::exp(-fall*age)*
            (std::sin(phase)+.24*std::sin(2.003*phase)+.09*std::sin(3.01*phase));
    }
    void render(const Scene& s,int16_t* out,int count)
    {
        constexpr double D=293.665,E=329.628,G=392,A=440,B=493.883;
        constexpr double call[]={D,A,B,0, A,E,D,0, G,B,A,0, E,G,D,0,
                                 D,A,2*D,B, A,0,E,0, G,E,D,0, A,0,D,0};
        constexpr double reply[]={A,D,E,0, G,E,D,0, B,G,E,0, A,G,E,0,
                                  A,D,G,E, D,0,G,0, B,A,G,0, E,0,D,0};
        constexpr double bass[]={D,D,G,A,D,B,G,D};
        for(int i=0;i<count;++i)
        {
            auto glide=[](double& v,double target){v+=(target-v)*.00024;};
            glide(answer,s.sable);glide(pluck,s.masonry);glide(bells,s.tower);
            glide(nearby,s.nearField);glide(fire,s.lit);glide(water,s.rain);glide(duck,s.danger);
            int beat=cursor/Beat;
            double t=double(cursor%Beat)/Glass::Rate;
            double bar=double(cursor%(4*Beat))/Glass::Rate;
            // Taper each voice before its slot ends, including the loop seam.
            double tail=std::min(1.,(.75-t)*30);
            double lead=note(call[beat],t,4.1)*(1-answer)+note(reply[beat],t,3.7)*answer;
            double root=bass[beat/4];
            double pad=note(root*.5,bar,1.2)*std::min(1.,(3-bar)*12);
            // A bowed fifth swells underneath the shorter wooden answer.
            double swell=std::sin(3.14159265359*bar/3.);
            double phase=6.28318530718*root*bar;
            double bow=swell*swell*(std::sin(phase*.5)+.58*std::sin(phase*.751)
                       +.32*std::sin(phase*.502));
            double off=t-.375;
            double strings=pluck*(off<0?0:note(root*(beat%2?1.5:1.),off,7.2));
            double glass=bells*(beat%4==2?note(root*3,t,6):0);
            double song=(pad*.55+bow*(.26+.17*pluck)+tail*(lead+.52*strings+.35*glass))*(1-.62*duck);
            state=state*1664525u+1013904223u;
            double noise=double(state)/2147483648.-1;
            wind+=.008*(noise-wind);
            // A rare, signed ember excites a short filtered tick without a DC bias.
            pop=.945*pop+((state>>20)==0?double(state&65535)/32768.-1:0.);
            wood+=.29*(pop-wood);
            drip+=.34*(noise-drip);
            double air=wind*(1.5+.4*std::sin(cursor*6.28318530718/(8*Beat)));
            double field=.58*air+fire*(.52*wood+.16*wind)+water*.27*drip;
            double sample=3200*song+nearby*1450*field;
            out[i]=int16_t(std::clamp(sample,-30000.,30000.));
            cursor=(cursor+1)%(32*Beat);
        }
    }
};
}
