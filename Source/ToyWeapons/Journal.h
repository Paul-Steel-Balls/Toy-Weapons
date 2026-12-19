#pragma once
#include "Seed.h"

namespace Seed
{
// Reconstruct a run from its seed, draft slots and accepted player inputs.
// Never persist engine objects, struct padding, or a partially updated world.
struct Journal
{
    static constexpr uint32_t Version=1601, LimitTicks=Period*20;
    // 3 duels x 20 rounds x at most 9 cards and 2 Reprise repeats.
    static constexpr uint32_t Capacity=3*20*11;
    uint32_t version=0,seed=0,kept=0,slots[3]={},tick=0,world=0,size=0;
    uint32_t moves[Capacity]={};
    void start(uint32_t key){*this=Journal();seed=key;version=Version;}
    void pick(int slot)
    {
        if(kept>=3 || unsigned(slot)>2){version=0;return;}
        slots[kept++]=uint32_t(slot);tick=0;world=0;
    }
    void record(int at,int side,int card)
    {
        if(!kept || size>=Capacity){version=0;return;}
        moves[size++]=((kept-1)*LimitTicks+uint32_t(at))*64u+uint32_t(side*32+card);
    }
    bool valid() const
    {
        if(version!=Version || kept<1 || kept>3 || tick>LimitTicks || world>1 || size>Capacity)return false;
        for(uint32_t i=0;i<kept;++i)if(slots[i]>2)return false;
        return true;
    }
    bool restore(Journey& outRun,Duel& outMatch,Duel::Forecast (*history)[Count]=nullptr) const
    {
        if(!valid())return false;
        Journey run;Duel match;
        Duel::Forecast recent[Count]{};
        run.begin(seed);
        uint32_t j=0;
        for(uint32_t i=0;i<kept;++i)
        {
            if(!run.pick(int(slots[i]),match))return false;
            while(j<size && moves[j]/64/LimitTicks==i)
            {
                uint32_t event=moves[j++];
                int at=int(event/64%LimitTicks);
                if(at<match.tick)return false;
                while(match.tick<at && match.winner<0)match.step();
                const int side=int(event/32%2),card=int(event%32);
                if(history && i+1==kept && at/Period==int(tick)/Period)
                {
                    if(card>=Count)return false;
                    recent[card]=match.preview(side,card);
                }
                if(!match.play(0,side,card))return false;
            }
            if(i+1<kept)
            {
                while(match.winner<0 && match.tick<match.cutoff())match.step();
                if(!run.next(match))return false;
            }
        }
        if(j!=size || tick<uint32_t(match.tick))return false;
        while(uint32_t(match.tick)<tick && match.winner<0)match.step();
        if(uint32_t(match.tick)!=tick || (match.winner>=0 && !run.next(match)))return false;
        if(history)std::copy_n(recent,Count,*history);
        outRun=run;outMatch=match;
        return true;
    }
};
static_assert(sizeof(Journal)==(9+Journal::Capacity)*sizeof(uint32_t));
}
