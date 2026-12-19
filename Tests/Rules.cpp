#include "../Source/ToyWeapons/Seed.h"
#include "../Source/ToyWeapons/Reactions.h"
#include "../Source/ToyWeapons/Journal.h"
#include <cassert>
#include <cstdio>
#include "../Source/ToyWeapons/Glass.h"
#include "../Source/ToyWeapons/SeedSong.h"
using namespace Seed;
int main(){
    std::setvbuf(stdout,nullptr,_IONBF,0);
    {
        Duel g;g.longGame=true;g.patron=Briar;g.unlocked|=1<<Orchard;
        g.town[0].food=30;g.town[0].ideas=87;g.town[0].timber=4;
        Reactions fx;
        auto cast=[&](int w,int c,double at)
        {
            Duel old=g;assert(g.play(0,w,c));fx.observe(old,g,at,c,w);
        };
        cast(0,Rain,1);cast(0,Orchard,1.2);cast(1,Chorus,1.3);
        auto& a=fx.side[0];auto& b=fx.side[1];
        assert(g.tick==0 && a.rain==1 && a.fruit==1.2 && a.overflow==10);
        assert(a.star==1.2 && a.sparks==20 && b.star<0 && b.rain<0);
        int joined=0;
        for(auto p:b.people)if(p.joined==1.3 && p.side==0)++joined;
        assert(joined==3 && a.wood==1 && a.plot==2);
        Duel old=g;g.step();fx.observe(old,g,1.35);
        assert(a.raised[2]==1.35 && a.sparks==20 && a.wood==1);
        assert(b.raised[2]<0 && fx.until>5);
        old=g;g.town[1].ideas=100;fx.observe(old,g,2);
        assert(b.star==2 && a.star==1.2);
        Duel sealed;sealed.town[1].veiled=true;old=sealed;
        assert(sealed.play(0,1,Rain));
        Reactions shield;shield.observe(old,sealed,1,Rain,1);
        for(auto p:shield.side[1].people)assert(p.joined<0);
        assert(shield.side[1].rain==1 && shield.side[1].star<0);
        puts("World reactions, rapid gifts, joiners, building and two scores passed");
    }
    for(int phrase=0;phrase<14;++phrase)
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
    for(int hero=0;hero<3;++hero)for(int order=0;order<2;++order)
    {
        Journey run;run.begin(63);Duel game;assert(run.pick(hero,game));
        const int first=order?Partner[hero]:Signature[hero],second=order?Signature[hero]:Partner[hero];
        for(int n=1;n<=3;++n)
        {
            game.town[0].timber+=6;
            assert(game.play(0,0,first) && !game.play(0,0,first));
            assert(!game.preview(2,second).combo && !game.play(0,2,second));
            auto prediction=game.preview(0,second);
            int ideas=game.town[0].ideas;
            assert(prediction.combo && game.bonds==n-1 && !game.rest());
            assert(game.play(0,0,second) && game.bonds==n && game.rest()==3);
            assert(game.growth()==(n<3?1:2) && !game.pairMask);
            assert(game.power[0]==prediction.power && prediction.power==(hero==Briar?2:0));
            assert(game.town[0].ideas-ideas==prediction.ideas);
            if(hero==Lyra)assert(prediction.ideas==16);
            if(hero==Aster)assert(!game.legal(1,0,Chorus) && game.town[0].veiled);
            for(int i=2;i>=0;--i)
            {
                for(int j=0;j<Period;++j)game.step();
                assert(game.rest()==i && !game.town[0].veiled);
                if(i==2)
                {
                    game.town[0].timber+=6;
                    assert(game.play(0,0,first) && game.play(0,0,second) && game.bonds==n);
                }
            }
        }
        game.winner=0;assert(run.next(game) && run.pick(1,game));
        assert(game.bonds==3 && game.growth()==2 && !game.rest() && !game.pairMask);
        game.winner=1;assert(!run.next(game));
        run.begin(42);assert(run.pick(hero,game) && !game.bonds);
        assert(game.play(1,1,Partner[hero]) && !game.pairMask);
        assert(game.play(0,0,Partner[hero]));
        for(int j=0;j<Period;++j)game.step();
        game.town[0].timber+=6; // Isolate the round boundary from automatic house building.
        assert(!game.pairMask && game.play(0,0,Signature[hero]) && !game.bonds);
    }
    Duel reprise;reprise.patron=Briar;reprise.unlocked|=(1<<Reprise)|(1<<Orchard);
    assert(reprise.play(0,1,Rain) && reprise.play(0,0,Reprise) && reprise.play(0,0,Orchard));
    assert(reprise.bonds==1 && reprise.play(0,0,Rain) && reprise.bonds==1);
    puts("Three founders, both orders, rest, preview, growth and reset passed");
    int exchanges=0;
    for(int card=0;card<Count;++card)for(int w=0;w<2;++w)
    for(int food:{0,26,31,40})for(int maker=0;maker<3;++maker)
    {
        Duel a;a.longGame=true;a.patron=maker;a.unlocked=(1<<Count)-1;
        a.town[w].food=food;a.town[w].timber=9;a.power[0]=2;
        a.town[0].ideas=95;a.town[1].ideas=96;
        if(card==Reprise)a.used[0]=1<<Rain;
        if(a.pairBit(card))a.pairMask=3-a.pairBit(card);
        auto before=a;
        auto info=a.preview(w,card);
        assert(a.power[0]==2 && a.town[w].food==food && a.used[0]==before.used[0]);
        assert(info.legal==a.play(0,w,card));
        if(!info.legal)continue;
        ++exchanges;
        assert(info==before.changes(a,w) && info.world==w);
        assert(info.initialFood+info.food==a.town[w].food && info.initialTimber+info.timber==a.town[w].timber);
        assert(info.initialPower==2 && info.power==a.power[0] && info.faithAfter==a.faithPercent(0));
        assert(info.myStars==a.stars(0) && info.rivalStars==a.stars(1));
        assert(info.myIdeas==a.town[0].ideas-95 && info.rivalIdeas==a.town[1].ideas-96);
        if(card==Orchard)assert(info.food+info.ideas/2==14);
        if(card==Comet)assert(info.rivalStars==1 && info.rivalIdeas==12);
        if(card==Twins && maker==Lyra)assert(info.myIdeas==16);
    }
    printf("Card outcomes verified for %d legal plays across both worlds\n",exchanges);
    Journal saved;saved.start(18);saved.pick(0);
    saved.record(0,0,Rain);saved.record(0,0,Orchard);saved.record(0,1,Chorus);
    Duel::Forecast history[Count]{};Journey loaded;Duel replay;
    assert(saved.restore(loaded,replay,&history) && history[Chorus].world==1);
    assert(history[Rain].legal && history[Orchard].combo && replay.power[0]==1);
    saved.tick=Period;
    assert(saved.restore(loaded,replay,&history) && !history[Rain].legal && !history[Orchard].legal);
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
    // Check that a builder can win by contesting faith between shields.
    int wins=0;
    for(int sky=0;sky<4;++sky)
    {
        Journey run;run.begin(63);run.sky[0]=sky;Duel trial;run.pick(Aster,trial);
        while(trial.winner<0 && trial.tick<trial.cutoff())
        {
            if(trial.tick%Period==0)
            {
                if(!trial.rest()){trial.play(0,0,Compass);trial.play(0,0,Forge);}
                else
                {
                    trial.play(0,0,Forge);
                    trial.play(0,0,Chorus);
                    trial.play(0,0,Veil);
                }
            }
            if(trial.town[0].burn)trial.play(0,0,Rain);
            trial.step();
        }
        printf("Miri mixed sky %d stars %d:%d seconds %d\n",sky,trial.stars(0),trial.stars(1),trial.tick/20);
        if(trial.winner==0)++wins;
    }
    assert(wins>0);
    printf("Miri mixed wins %d of 4\n",wins);
    assert(Duel().nextRitual()==0 && !Duel().countdown());
    for(int mask=0;mask<NoMask;++mask)
    {
        Duel unguarded;unguarded.longGame=true;unguarded.mask=mask;
        assert(unguarded.nextRitual()==2 && !unguarded.countdown());
        while(unguarded.tick<Period+Warning-1)unguarded.step();
        assert(unguarded.countdown()==1 && unguarded.omen<0 && unguarded.power[1]==3);
        unguarded.town[0].food=16;unguarded.town[0].wet=1;
        for(auto& t:unguarded.town)t.convert(mask==Owl?1:0,100);
        Duel guarded=unguarded;
        int target=mask==Owl?1:0;
        assert(guarded.preview(target,Reply[mask]).legal && guarded.play(0,target,Reply[mask]));
        guarded.step();unguarded.step();
        assert(guarded.power[1]==1 && guarded.rituals==1 && !guarded.countdown() && guarded.nextRitual()==5);
        assert(guarded.pointsFromMask<unguarded.pointsFromMask);
        if(mask==Moth)assert(!guarded.harvest && unguarded.harvest==8 && unguarded.insight==16);
        if(mask==Nightingale)assert(guarded.converts==4 && unguarded.converts==8);
        if(mask==Owl)assert(guarded.insight==guarded.owlIdeas() && guarded.insight<unguarded.insight);
        guarded.ritual();assert(guarded.rituals==1);
        printf("Mask %d unguarded %d guarded %d\n",mask,unguarded.pointsFromMask,guarded.pointsFromMask);
        Duel fullBlock;fullBlock.mask=mask;fullBlock.longGame=true;fullBlock.tick=Period;
        fullBlock.town[0].food=2;fullBlock.town[0].wet=0;
        fullBlock.unlocked|=1<<Eclipse;
        assert(fullBlock.play(0,0,Eclipse));
        for(int n=0;n<Warning;++n)fullBlock.step();
        if(mask==Nightingale)assert(!fullBlock.converts && fullBlock.power[1]==1);
        if(mask==Moth)assert(fullBlock.harvest<=8 && fullBlock.town[0].food>=0);
        for(int i=0;i<3;++i)
        {
            Journey route;route.begin(63);route.masks[0]=mask;
            Duel d2;route.pick(i,d2);
            while(d2.winner<0 && d2.tick<d2.cutoff())
            {
                if(d2.tick%Period==0 && d2.countdown())d2.play(0,mask==Owl,Reply[mask]);
                if(d2.tick%Period==245)
                {
                    int side=d2.town[0].population-d2.town[0].followers(0)>=6?0:1;
                    if(d2.town[side].ready())d2.play(0,side,Fire);
                    d2.play(0,1-side,Chorus);
                }
                if(d2.town[0].burn)d2.play(0,0,Rain);
                d2.step();
                assert(d2.power[1]>=0 && d2.town[0].food>=0 && !(d2.countdown() && d2.omen>=0));
            }
            printf("Mask %d Maker %d outcome %d stars %d:%d turns %d\n",mask,i,d2.winner,d2.stars(0),d2.stars(1),d2.tick/Period);
            assert(d2.rituals==6+int(d2.overtime) && !d2.nextRitual() && !d2.countdown());
        }
    }
    // Rehearse the same draft as the capture with distinct legal responses.
    for(int mode=0;mode<3;++mode)
    {
        Journey trip;trip.begin(63);
        for(int stage=0;stage<3;++stage)
        {
            Duel duel;assert(trip.pick(stage==0?1:stage==1?0:2,duel));
            if(!stage)assert(duel.play(0,0,Twins));
            if(duel.town[0].ready())duel.play(0,0,Fire);
            if(duel.town[1].ready())duel.play(0,1,Fire);
            duel.play(0,1,Chorus);
            while(duel.winner<0 && duel.tick<duel.cutoff())
            {
                if(duel.town[0].burn)duel.play(0,0,Rain);
                if(duel.tick%Period==245)
                {
                    int target=duel.town[0].population-duel.town[0].followers(0)>=6?0:1;
                    if(mode==2 || (mode==1 && duel.ritualRound()))duel.play(0,0,Twins);
                    if(duel.town[target].ready())duel.play(0,target,Fire);
                    duel.play(0,1-target,Chorus);
                }
                duel.step();
            }
            printf("Mask route %d stage %d mask %d stars %d:%d result %d\n",mode,stage,duel.mask,duel.stars(0),duel.stars(1),duel.winner);
            if(mode==1)assert(!duel.winner);
            if(duel.winner || !trip.next(duel))break;
        }
    }
    {
        Journal log;log.start(63);
        Journey game;game.begin(log.seed);Duel active;
        Journey resumed;Duel copy;
        assert(!log.restore(resumed,copy));
        for(int stage=0;stage<3;++stage)
        {
            int slot=stage==0?1:stage==1?0:2;
            log.pick(slot);assert(game.pick(slot,active));
            auto play=[&](int side,int card){
                if(active.play(0,side,card))log.record(active.tick,side,card);
            };
            if(!stage)play(0,Twins);
            if(active.town[0].ready())play(0,Fire);
            if(active.town[1].ready())play(1,Fire);
            play(1,Chorus);
            while(active.winner<0 && active.tick<active.cutoff())
            {
                if(active.town[0].burn)play(0,Rain);
                if(active.tick%Period==245)
                {
                    int target=active.town[0].population-active.town[0].followers(0)>=6?0:1;
                    if(active.ritualRound())play(0,Twins);
                    if(active.town[target].ready())play(target,Fire);
                    play(1-target,Chorus);
                }
                if(active.tick==Period+120 || active.tick==Period*8+245)
                {
                    log.tick=active.tick;
                    assert(log.restore(resumed,copy));
                    assert(resumed.stage==stage && resumed.kept==game.kept && copy.tick==active.tick);
                    assert(copy.bonds==active.bonds && copy.mask==active.mask && copy.pairMask==active.pairMask);
                    assert(copy.countdown()==active.countdown() && copy.visitor==active.visitor);
                    assert(copy.support(0)==active.support(0) && copy.power[0]==active.power[0] && copy.used[0]==active.used[0]);
                    for(int w=0;w<2;++w)
                    {
                        assert(copy.town[w].ideas==active.town[w].ideas && copy.town[w].food==active.town[w].food);
                        assert(copy.town[w].people[0].x==active.town[w].people[0].x);
                    }
                    Journal invalid=log;invalid.size=Journal::Capacity+1;assert(!invalid.restore(resumed,copy));
                    invalid=log;invalid.moves[0]=31;assert(!invalid.restore(resumed,copy));
                    invalid=log;invalid.tick=Journal::LimitTicks+1;assert(!invalid.restore(resumed,copy));
                    invalid=log;invalid.slots[0]=8;assert(!invalid.restore(resumed,copy));
                    invalid=log;invalid.version=0;assert(!invalid.restore(resumed,copy));
                }
                active.step();
            }
            log.tick=active.tick;
            assert(!active.winner && log.restore(resumed,copy)==(stage<2));
            if(stage<2)assert(game.next(active) && resumed.picking && game.bonds==resumed.bonds);
        }
        Journal lost;lost.start(63);lost.pick(0);lost.tick=19*Period;
        assert(!lost.restore(resumed,copy));
        puts("Journal replay, offers, finished runs and malformed records passed");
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
        int seen=0,skies=0,faces=0;
        Duel match;
        for(int i=0;i<Journey::Stops;++i)
        {
            assert(!(skies&(1<<run.sky[i])));
            skies|=1<<run.sky[i];
            for(int c:run.offers[i]){assert(c>=BaseCards && c<Count && !(seen&(1<<c)));seen|=1<<c;}
            assert(!run.pick(-1,match) && !run.pick(3,match));
            assert(run.pick((seed+i)%3,match) && !run.pick(0,match));
            assert(match.mask==run.masks[i] && match.mask>=0 && match.mask<NoMask && !(faces&(1<<match.mask)));
            faces|=1<<match.mask;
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
