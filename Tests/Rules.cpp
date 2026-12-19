#include "../Source/ToyWeapons/Seed.h"
#include <cassert>
#include <cstdio>
#include "../Source/ToyWeapons/Glass.h"
#include "../Source/ToyWeapons/SeedSong.h"
using namespace Seed;
int main(){
    std::setvbuf(stdout,nullptr,_IONBF,0);
    for(int phrase=0;phrase<8;++phrase)
    {
        int16_t pcm[Glass::Samples];
        Glass::strike(phrase,pcm);
        int peak=0;
        for(int s:pcm)peak=std::max(peak,std::abs(s));
        assert(peak>1000 && peak<24000 && std::abs(int(pcm[Glass::Samples-1]))<3);
        printf("voice %d peak %d / 32767\n",phrase,peak);
    }
    {
        SeedSong::Player music;
        int peak=0,previous=0,jump=0;
        for(int scene=0;scene<5;++scene)
        {
            SeedSong::Scene mix{scene==2,scene>=1,scene>=2,true,scene==1,scene==3,scene==4?0.f:1.f};
            int16_t block[1200];
            double energy=0;
            for(int n=0;n<120;++n)
            {
                music.render(mix,block,1200);
                for(int x:block)
                {
                    energy+=double(x)*x;
                    peak=std::max(peak,std::abs(x));
                    jump=std::max(jump,std::abs(x-previous));
                    previous=x;
                }
            }
            assert(energy>1e9);
            printf("score scene %d rms %.1f\n",scene,std::sqrt(energy/144000));
        }
        printf("score peak %d max sample step %d\n",peak,jump);
        assert(peak<12000 && jump<4500 && music.cursor==8*SeedSong::Player::Beat);
    }
    // Reproduce the early faith loss and the guided save with different input timing.
    for(int delay : {0,30,90,140})
    {
        Duel lesson;
        auto advance=[&](int target){while(lesson.tick<target && lesson.winner<0)lesson.step();};
        assert(lesson.play(0,0,Fire));
        advance(delay);
        assert(lesson.play(0,1,Chorus));
        advance(Period);
        assert(lesson.play(0,0,Compass));
        advance(Period+30);
        assert(lesson.fireThreat() && lesson.play(0,0,Rain) && !lesson.fireThreat());
        advance(Period*2);
        assert(lesson.streak[1]==1 && lesson.faithPercent(1)>=70);
        Duel idle=lesson;
        while(idle.tick<Period*3 && idle.winner<0)idle.step();
        assert(idle.winner==1 && idle.route==1 && idle.faithPercent(1)>=70);
        auto forecast=lesson.preview(0,Fire);
        assert(lesson.town[0].ready() && forecast.displaced>=lesson.concordMargin(1));
        assert(lesson.play(0,0,Fire) && lesson.faithPercent(1)<70);
        assert(lesson.play(0,0,Veil) && !lesson.legal(1,0,Chorus));
        advance(Period*3);
        assert(!lesson.streak[1] && lesson.winner<0 && !lesson.town[0].veiled && lesson.power[0]==3);
    }
    puts("Guided faith loss and rescue passed");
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
    Duel forecast;
    forecast.town[0].convert(0,3);
    auto result=forecast.preview(0,Fire);
    assert(result.legal && result.gained==1 && result.displaced==0 && result.ideas==8);
    assert(forecast.power[0]==3 && forecast.lastCard==-1 && !forecast.town[0].fire);
    forecast.town[0].need=2;
    result=forecast.preview(0,Compass);
    assert(result.ideas==10 && result.timber==4 && result.need==4 && result.power==1);
    forecast.town[1].food=39;
    assert(forecast.preview(1,Rain).food==1);
    forecast.town[1].convert(1,9);
    result=forecast.preview(1,Chorus);
    assert(result.gained==3 && result.displaced==3 && result.need==0);
    forecast.town[1].veiled=true;
    assert(!forecast.preview(1,Chorus).legal && forecast.preview(1,Rain).gained==0);
    assert(!forecast.preview(2,Fire).legal && !forecast.preview(0,Count).legal);
    forecast.town[0].population=7;
    forecast.town[0].convert(1,4);
    assert(forecast.support(1)==13 && forecast.concordMargin(1)==1);
    forecast.town[0].convert(0,1);
    assert(forecast.support(1)==12 && forecast.concordMargin(1)==0);
    Duel timing;
    assert(timing.response(Rain,160)==Duel::Response::Ready);
    assert(timing.play(0,0,Fire) && timing.town[0].hearthAge==0);
    timing.step();
    assert(timing.play(0,1,Rain) && timing.town[0].hearthAge==1);
    assert(timing.response(Rain,160)==Duel::Response::Spent);
    assert(timing.response(Veil,60)==Duel::Response::NoPower);
    timing.tick=Period-160;
    assert(timing.response(Rain,160)==Duel::Response::Spent);
    timing.tick++;
    assert(timing.response(Rain,160)==Duel::Response::AfterReturn);
    timing.tick=Limit-1;
    assert(timing.response(Rain,160)==Duel::Response::Spent);
    timing.town[0].veiled=true;
    assert(timing.response(Veil,60)==Duel::Response::Shielded);
    Duel rescue;
    rescue.town[0].wet=0;
    rescue.play(0,0,Fire);
    assert(rescue.town[0].burn);
    assert(rescue.play(0,0,Rain) && !rescue.town[0].burn && rescue.town[0].fire);
    assert(rescue.town[0].hearthAge==0);
    Duel loss;
    loss.town[0].wet=0;loss.play(0,0,Fire);
    for(int i=0;i<160;++i)loss.step();
    assert(loss.town[0].houses==1);
    Duel shield;
    assert(shield.play(0,1,Veil));
    assert(!shield.play(1,1,Chorus) && !shield.play(1,1,Veil));
    assert(shield.power[1]==3 && shield.town[1].followers(1)==5);
    assert(shield.play(1,1,Rain) && shield.town[1].followers(1)==5);
    assert(shield.town[1].wet>0 && shield.play(0,0,Chorus));
    for(int i=0;i<Period;++i)shield.step();
    assert(!shield.town[1].veiled && shield.legal(1,1,Chorus));
    Duel intercept;
    intercept.town[1].fire=true;
    while(intercept.tick<30)intercept.step();
    assert(intercept.omen==Chorus && intercept.play(0,0,Veil));
    while(intercept.tick<90)intercept.step();
    assert(intercept.power[1]==2 && intercept.town[0].followers(1)==0);
    Duel counter;
    counter.play(0,0,Fire);
    while(counter.tick<630) counter.step();
    assert(counter.omen==Fire && counter.omenAt==690);
    assert(counter.play(0,0,Rain));
    while(counter.tick<690)counter.step();
    assert(!counter.town[0].burn && counter.town[0].fire && counter.omen==-1);
    assert(counter.lastMaker==1 && counter.lastWorld==0 && counter.lastCard==Fire);
    Duel rivalAid;
    assert(rivalAid.play(0,1,Fire));
    for(int step=0;step<20;++step)rivalAid.step();
    assert(!rivalAid.town[1].burn && rivalAid.town[1].fire && rivalAid.power[1]==2);
    assert(!rivalAid.play(-1,0,Fire) && !rivalAid.play(0,2,Fire) && !rivalAid.play(0,0,Count));
    for(int m=0;m<3;++m)
    {
        Journey run;run.begin(5);Duel d1;assert(run.pick(m,d1));
        assert(d1.patron==m && d1.longGame);
        if(m==Briar)assert(d1.preview(0,Rain).timber==4);
        if(m==Lyra)assert(d1.preview(1,Chorus).gained==(d1.town[1].fire?6:4));
        if(m==Aster)assert(d1.legal(0,0,Forge));
        for(int r=1;r<3;++r)assert((run.offers[r][0]-BaseCards)/3==m && run.offers[r][1]>=Reprise && run.offers[r][2]>=Reprise);
    }
    Duel full;full.unlocked|=1<<Orchard;full.town[0].food=40;
    assert(full.preview(0,Orchard).ideas==28 && full.preview(0,Orchard).food==0);
    for(int maker=0;maker<3;++maker)for(int sky=0;sky<4;++sky)
    {
        Journey run;run.begin(maker+sky);Duel trial;run.sky[0]=sky;run.pick(maker,trial);
        trial.unlocked|=1<<Mirror;
        int visits=0;
        while(trial.winner<0 && trial.tick<trial.cutoff())
        {
            if(trial.tick%Period==0)
            {
                bool extra=(trial.tick/Period+1)%3==0;
                assert((trial.visitor>=0)==extra);
                if(extra)
                {
                    ++visits;
                    assert(trial.visitor>=Reprise && trial.visitor<Count && trial.visitor!=Mirror);
                    assert(trial.available(0,trial.visitor) && !trial.available(1,trial.visitor));
                }
                if(maker==Briar){trial.play(0,0,Rain);trial.play(0,0,Orchard);trial.play(0,1,Chorus);}
                if(maker==Lyra){trial.play(0,0,Twins);trial.play(0,1,Chorus);}
                if(maker==Aster){trial.play(0,0,Forge);trial.play(0,0,Compass);}
            }
            trial.step();
        }
        assert(visits==6 && trial.winner>=0 && (trial.tick==19*Period || trial.tick==20*Period));
        printf("Maker %d sky %d stars %d:%d seconds %d\n",maker,sky,trial.stars(0),trial.stars(1),trial.tick/20);
    }
    Duel timed;timed.longGame=true;
    timed.tick=2*Period-1;timed.streak[0]=1;
    for(auto& t:timed.town)t.convert(0,100);
    timed.step();assert(timed.faithStars[0]==1 && !timed.streak[0] && timed.winner<0);
    Duel tie;tie.longGame=true;
    tie.tick=19*Period-1;tie.step();
    assert(tie.overtime && tie.winner<0 && tie.rounds()==20);
    tie.town[0].ideas=500;tie.tick=20*Period-1;tie.step();
    assert(tie.winner==0 && tie.route==4);
    for(unsigned seed=0;seed<96;++seed)
    {
        Journey run;
        run.begin(seed);
        int seen=0,skies=0;
        Duel match;
        for(int i=0;i<Journey::Stops;++i)
        {
            assert(!(skies&(1<<run.sky[i])));
            skies|=1<<run.sky[i];
            for(int c:run.offers[i]){assert(c>=BaseCards && c<Count && !(seen&(1<<c)));seen|=1<<c;}
            assert(!run.pick(-1,match) && !run.pick(3,match));
            assert(run.pick((seed+i)%3,match) && !run.pick(0,match));
            assert(match.town[1].ideas==i*15 && run.handSize()==6+i);
            for(int j=0;j<run.handSize();++j)assert(match.available(0,run.hand(j)));
            assert(!run.next(match));
            match.winner=1;assert(!run.next(match));
            match.winner=0;assert(run.next(match)==(i<2));
        }
        run.begin(seed+1);assert(run.kept==0 && run.stage==0 && run.picking);
    }
    for(int card=BaseCards;card<Count;++card)
    {
        Duel match;
        assert(!match.legal(0,0,card));
        match.unlocked|=1<<card;
        match.town[0].timber=10;
        match.town[0].food=10;
        match.power[0]=2;
        assert(!match.legal(1,0,card));
        if(card==Reprise)match.used[0]=(1<<Rain)|(1<<Chorus);
        auto before=match;
        auto p=match.preview(0,card);
        assert(p.legal && match.used[0]==before.used[0] && match.play(0,0,card) && !match.play(0,0,card));
        assert(p.power==match.power[0] && p.gained==match.support(0)-before.support(0));
        assert(p.food==match.town[0].food-10 && p.timber==match.town[0].timber-10 && p.ideas==match.town[0].ideas);
        if(card==Reprise)assert(match.available(0,Rain) && match.available(0,Chorus));
        if(card==Mirror)assert(p.ideas==8);
        if(card==Eclipse)assert(match.town[0].veiled && match.town[1].veiled);
        if(card==Comet)assert(match.town[1].ideas==12 && p.food==4 && p.timber==4);
        if(card==Wind)assert(p.power==3 && p.food==-8);
        if(card==Grove)assert(p.timber==12);
        if(card==Orchard)assert(p.food==14 && p.gained==4);
        if(card==Twins)assert(p.gained==8);
        if(card==Feast)assert(p.food==-6 && p.gained==4);
        if(card==Forge)assert(p.timber==-6 && p.ideas==34);
        if(card==Library)assert(p.ideas==8);
        if(card==Fireflies)assert(p.ideas==9);
        if(card==Phoenix)assert(match.town[0].fire && p.gained==3);
        while(match.tick<Period)match.step();
        assert(match.available(0,card));
    }
    Duel warded;warded.unlocked=(1<<Count)-1;
    assert(!warded.play(0,1,Wind) && !warded.play(0,0,Wind) && !warded.play(0,0,Forge));
    assert(warded.play(0,0,Veil) && !warded.legal(0,0,Feast));
    assert(warded.preview(0,Twins).gained==4);
    warded.town[1].veiled=true;
    assert(!warded.legal(0,0,Twins));
    warded.town[0].burn=90;
    assert(warded.play(0,0,Phoenix) && !warded.town[0].burn && warded.town[0].fire);
    puts("Three Makers, thirteen gifts, overtime and 96 journeys passed");
    int rawOverlaps=0,bodyOverlaps=0;
    bool sawInvention=false,sawConcord=false;
    for(int policy=0;policy<11;++policy){
        Duel match;
        while(match.winner<0){
            if(match.tick%Period==0){
                if(policy>0 && policy<9){
                    if(policy==5 || policy==6)
                    {
                        match.play(0,policy==5?0:1,Fire);
                        match.play(0,policy==5?1:0,Chorus);
                    }
                    else match.play(0,0,match.tick?Compass:Fire);
                    if(policy==8)match.play(0,0,Veil);
                    if(policy==7 && match.tick%1200==0)match.play(0,1,Chorus);
                    if(policy==2)match.play(0,1,Chorus);
                    if(policy==3)match.play(0,0,Chorus);
                    if(policy==4)match.play(0,match.town[0].followers(0)*4<match.town[0].population*3?0:1,Chorus);
                }
            }
            if(policy>=9)
            {
                // Let the rival commit before deciding where converts matter.
                if(match.tick==0)match.play(0,0,Fire);
                if(match.town[0].burn)match.play(0,0,Rain);
                if(match.tick%Period==(policy==9 ? 480 : 245))
                {
                    int lost=match.town[0].population-match.town[0].followers(0);
                    int target=lost>=6 ? 0 : 1;
                    if(match.town[target].ready())match.play(0,target,Fire);
                    match.play(0,1-target,Chorus);
                }
            }
            for(int m=0;m<2;++m)
                assert((match.concordMargin(m)>0)==(match.support(m)*10>=match.total()*7 && match.town[1-m].followers(m)>=4));
            match.step();
            for(auto& t:match.town){
                assert(t.population<=MaxPeople && t.houses<=12 && t.food>=0);
                for(int i=0;i<t.population;++i)
                {
                    const Person& p=t.people[i];
                    assert(std::isfinite(p.bodyX) && std::isfinite(p.bodyY));
                    for(int j=0;j<i;++j)
                    {
                        const Person& q=t.people[j];
                        auto close=[](float x,float y){return x*x+y*y<25*25;};
                        rawOverlaps+=close(p.x-q.x,p.y-q.y);
                        bodyOverlaps+=close(p.drawX(.5f)-q.drawX(.5f),p.drawY(.5f)-q.drawY(.5f));
                    }
                    int other=p.companion;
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
    printf("Hood overlaps, raw routes %d, interpolated bodies %d\n",rawOverlaps,bodyOverlaps);
    assert(rawOverlaps>0 && bodyOverlaps*20<rawOverlaps);
    assert(sawInvention && sawConcord);
    puts("Simulation checks passed.");
}
