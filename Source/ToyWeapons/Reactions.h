#pragma once
#include "Seed.h"

// Presentation only. Independent clocks let a quick second card, a pause
// or a switch leave the previous reaction intact. No changes to save data.
namespace Seed
{
struct Reactions
{
    struct World
    {
        double rain=-100,fruit=-100,shield=-100,meal=-100;
        double inspiration=-100,star=-100,wood=-100,hearth=-100;
        int sparks=0,source=0,woodSource=-1,plot=-1,overflow=0;
        struct Citizen {double joined=-100;int side=-1;} people[MaxPeople];
        double raised[12]{};
        World(){for(auto& t:raised)t=-100;}
    } side[2];
    double until=-100;

    void observe(const Duel& before,const Duel& after,double now,int card=-1,int target=-1)
    {
        for(int w=0;w<2;++w)
        {
            auto& r=side[w];
            const auto& a=before.town[w];
            const auto& b=after.town[w];
            bool changed=w==target;
            if(w==target && card==Rain){r.rain=now;changed=true;}
            if(w==target && card==Orchard)
            {
                r.fruit=now;r.overflow=(b.ideas-a.ideas)/2;changed=true;
            }
            if(!a.veiled && b.veiled){r.shield=now;changed=true;}
            if((!a.fire && b.fire) || (w==target && card==Fire && !b.burn))
            {r.hearth=now;changed=true;}
            if(w==target && (card==Feast || card==Comet || card==Wind))
            {r.meal=now;changed=true;}
            int delivered=-1;
            for(int i=0;i<a.population;++i)
            {
                const auto& p=a.people[i];
                if(b.people[i].faith>=0 && b.people[i].faith!=p.faith)
                {
                    r.people[i]={now,b.people[i].faith};changed=true;
                }
                if(p.carrying && !b.people[i].carrying && (p.trips+i)%3==0)delivered=i;
            }
            if(b.houses>a.houses && b.houses<=12)
            {r.raised[b.houses-1]=now;changed=true;}
            if(a.houses<12 && (b.timber>a.timber || b.houses>a.houses))
            {
                // A grant can trigger the next build one simulation tick later.
                if(b.timber>a.timber || delivered>=0 || now-r.wood>.4)
                {r.wood=now;r.woodSource=delivered;r.plot=a.houses;changed=true;}
            }
            if(b.ideas>a.ideas)
            {
                int gain=b.ideas-a.ideas;
                if(now-r.inspiration>.65 || gain>=r.sparks)
                {
                    r.inspiration=now;r.sparks=gain;
                    r.source=(after.tick/100+b.ideas)%b.population;
                }
                changed=true;
            }
            if(after.longGame && after.stars(w)>before.stars(w))
            {r.star=now;changed=true;}
            if(changed)until=now+3.9;
        }
    }
};
}
