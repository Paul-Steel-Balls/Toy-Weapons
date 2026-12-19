#include "../Source/ToyWeapons/Seed.h"
#include <cassert>
#include <cstdio>
using namespace Seed;
int main(){
    Duel d;
    assert(d.play(0,0,Fire) && d.town[0].fire);
    assert(!d.play(0,0,Fire) && !d.play(0,0,Compass));
    assert(d.play(0,1,Chorus) && d.town[1].followers(0)==3);
    assert(!d.play(0,0,Rain));
    for(int i=0;i<Period;++i) d.step();
    assert(d.power[0]==3 && d.used[0]==0 && d.town[1].fire);
    Town pair;
    pair.people[0].faith=1;
    for(int i=0;i<3;++i) pair.meet(0);
    assert(pair.people[0].companion==1 && pair.people[1].companion==0);
    assert(pair.people[1].faith==1 && pair.people[1].welcomed);
    pair.people[1].faith=0;
    pair.meet(0);
    assert(pair.people[1].faith==0);
    Duel rescue;
    rescue.town[0].wet=0;
    rescue.play(0,0,Fire);
    assert(rescue.town[0].burn);
    assert(rescue.play(0,0,Rain) && !rescue.town[0].burn && rescue.town[0].fire);
    Duel loss;
    loss.town[0].wet=0;loss.play(0,0,Fire);
    for(int i=0;i<160;++i)loss.step();
    assert(loss.town[0].houses==1);
    Duel rivalAid;
    assert(rivalAid.play(0,1,Fire));
    for(int step=0;step<20;++step)rivalAid.step();
    assert(!rivalAid.town[1].burn && rivalAid.town[1].fire && rivalAid.power[1]==2);
    assert(!rivalAid.play(-1,0,Fire) && !rivalAid.play(0,2,Fire) && !rivalAid.play(0,0,Count));
    bool sawInvention=false,sawConcord=false;
    for(int policy=0;policy<8;++policy){
        Duel match;
        while(match.winner<0){
            if(match.tick%Period==0){
                if(policy>0){
                    if(policy==5 || policy==6)
                    {
                        match.play(0,policy==5?0:1,Fire);
                        match.play(0,policy==5?1:0,Chorus);
                    }
                    else match.play(0,0,match.tick?Compass:Fire);
                    if(policy==7 && match.tick%1200==0)match.play(0,1,Chorus);
                    if(policy==2)match.play(0,1,Chorus);
                    if(policy==3)match.play(0,0,Chorus);
                    if(policy==4)match.play(0,match.town[0].followers(0)*4<match.town[0].population*3?0:1,Chorus);
                }
            }
            match.step();
            for(auto& t:match.town){
                assert(t.population<=MaxPeople && t.houses<=12 && t.food>=0);
                for(int i=0;i<t.population;++i)
                {
                    int other=t.people[i].companion;
                    assert(other<0 || (other!=i && other<t.population && t.people[other].companion==i));
                }
                assert(t.followers(0)+t.followers(1)<=t.population);
            }
            assert(match.tick<=Limit);
        }
        sawInvention |= match.winner==0 && match.route==2;
        sawConcord |= match.winner==0 && match.route==1;
        assert(!match.play(0,0,Rain));
        int finalTick=match.tick;
        match.step();
        assert(match.tick==finalTick);
        if(!policy)assert(match.winner==1);
        printf("strategy %d winner %d route %d turn %d ideas %d:%d belief %d/%d homes %d people %d\n",policy,match.winner,match.route,match.tick/Period,match.town[0].ideas,match.town[1].ideas,match.support(0),match.total(),match.town[0].houses,match.town[0].population);
    }
    assert(sawInvention && sawConcord);
    puts("Simulation checks passed.");
}



