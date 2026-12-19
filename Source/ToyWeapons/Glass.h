#pragma once
#include <cmath>
#include <cstdint>

namespace Glass
{
constexpr int Rate=24000, Samples=Rate*2;
// Each phrase is a tuned three-note figure with a different attack surface.
inline void strike(int phrase,int16_t* output)
{
    constexpr double tones[][3]={
        {293.665,440.00,587.33},    // fire
        {783.991,659.25,493.88},    // rain
        {329.628,493.88,739.99},    // compass
        {392.000,493.88,587.33},    // chorus
        {587.330,880.00,1174.66},   // herald
        {246.942,220.00,164.81},    // Vesper
        {207.652,196.00,146.83},    // warning
        {659.255,493.88,329.63},    // moon veil
        {523.251,659.255,1046.50}, // Pip
        {440.000,659.255,987.767}, // Jun
        {329.628,493.883,830.609}, // Miri
        {587.330,392.000,293.665}, // Sun Moth
        {880.000,698.456,523.251}, // Nightingale
        {493.883,369.994,246.942}  // Star Owl
    };
    uint32_t rng=317;
    double last=0;
    for(int i=0;i<Samples;++i)
    {
        double sample=0;
        double age=double(i)/Rate;
        for(int j=0;j<3;++j)
        {
            double t=age-(phrase>=11?.19:phrase>=8?.078:phrase==3?.038:phrase==1?.155:.111)*j;
            if(t<0)continue;
            double p=t*6.28318530718*tones[phrase][j];
            double env=(1-std::exp(-(phrase==3?16.:124.)*t))*std::exp(-(phrase==4?2.7:3.4)*t);
            sample+=env*(std::sin(p)+.18*std::sin(2.012*p)*std::exp(-4*t));
            if(phrase>=8)sample+=.38*env*std::sin(.5*p+.4*std::sin(32*t))*std::exp(-2*t);
            if(phrase==3)sample+=.48*env*std::sin(p*1.007);
            if(phrase==2)sample+=.32*env*std::sin(p*3.1)*std::exp(-8*t);
        }
        rng=rng*1664525u+1013904223u;
        double white=double(rng)/2147483648.-1.;
        last=.94*last+.06*white;
        if(phrase==0)sample+=std::exp(-3*age)*(1.45*last+((rng&511)<5?.33*white:0));
        if(phrase==1)sample+=.22*(white-last)*std::sin(age*3)*std::exp(-1.75*age);
        double end=age>1.95?(2-age)*20:1;
        output[i]=int16_t(3400*sample*end);
    }
}
}

