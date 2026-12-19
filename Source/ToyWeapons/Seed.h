#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace Seed
{
constexpr int Period = 600; // 20 simulation steps per second
constexpr int Limit = Period * 10;
constexpr int MaxPeople = 24;
enum Card { Fire, Rain, Compass, Chorus, Veil, Orchard, Grove, Wind, Feast, Twins, Phoenix, Forge, Library, Fireflies, Reprise, Mirror, Eclipse, Comet, Count };
enum Patron { Briar, Lyra, Aster, NoPatron };
enum Mask { Moth, Nightingale, Owl, NoMask };
constexpr int Reply[]={Rain,Veil,Chorus};
constexpr int Warning=240; // Twelve seconds from the refill.
constexpr int BaseCards=5;
constexpr int Partner[] = {Rain,Chorus,Compass};
constexpr int Signature[] = {Orchard,Twins,Forge};
constexpr int Cost[] = {2,1,2,1,1, 1,1,0, 1,2,1, 1,2,1, 1,1,1,0};
static_assert(sizeof(Cost)/sizeof(int)==Count);
enum class Task { Forage, Raise, Pray, Return };
struct Person
{
    float x=0,y=0,tx=0,ty=0,walk=0,heading=0;
    int faith=-1, trips=0, rest=0;
    Task task=Task::Return;
    bool carrying=false;
    int lane=0;
    int companion=-1,meetings=0;
    bool welcomed=false;
    // Presentation follows the route without moving delivery or encounter triggers.
    float bodyX=0,bodyY=0,prevX=0,prevY=0;
    float drawX(float alpha) const {return prevX+alpha*(bodyX-prevX);}
    float drawY(float alpha) const {return prevY+alpha*(bodyY-prevY);}
};

struct Town
{
    Person people[MaxPeople];
    int population=9,houses=2,food=8,timber=0,ideas=0,wet=0,burn=0,need=0;
    int pulse=0,lastGift=-1;
    // Discovery survives another gift, so the town can finish its reaction.
    int hearthAge=-1;
    bool fire=false,veiled=false;
    int followers(int maker) const
    {
        int n=0;
        for(int i=0;i<population;++i) n+=people[i].faith==maker;
        return n;
    }
    bool ready() const {return wet>0 || houses>=5;}
    void convert(int maker,int amount)
    {
        if(veiled)return;
        for(int pass=0;pass<2;++pass)
            for(int i=0;i<population && amount>0;++i)
                if(people[i].faith==(pass==0 ? -1 : 1-maker))
                {
                    people[i].faith=maker;
                    --amount;
                }
    }
    // At the plaza, repeated encounters form a lasting pair. One initial
    // introduction can give an undecided citizen a belief without a card.
    void meet(int i)
    {
        Person& p=people[i];
        for(int j=0;j<population;++j)
        {
            Person& q=people[j];
            if(i==j || (p.companion>=0 && p.companion!=j) ||
               (q.companion>=0 && q.companion!=i)) continue;
            float dx=p.x-q.x,dy=p.y-q.y;
            if(dx*dx+dy*dy>85*85) continue;
            p.companion=j;q.companion=i;
            ++p.meetings;++q.meetings;
            if(p.meetings>=3)
            {
                if(p.faith<0 && q.faith>=0 && !p.welcomed){p.faith=q.faith;p.welcomed=true;}
                if(q.faith<0 && p.faith>=0 && !q.welcomed){q.faith=p.faith;q.welcomed=true;}
            }
            break;
        }
    }
    void spaceCrowd()
    {
        for(int i=0;i<population;++i)
        {
            Person& p=people[i];
            p.prevX=p.bodyX;p.prevY=p.bodyY;
            p.bodyX+=.42f*(p.x-p.bodyX);
            p.bodyY+=.42f*(p.y-p.bodyY);
        }
        // Project neighboring hoods apart, then clear the fire pit. Stable
        // ordering also resolves coincident arrivals without a random source.
        for(int pass=0;pass<6;++pass)
            for(int i=0;i<population;++i)
            {
                Person& p=people[i];
                for(int j=0;j<i;++j)
                {
                    Person& q=people[j];
                    float dx=p.bodyX-q.bodyX,dy=p.bodyY-q.bodyY;
                    float d2=dx*dx+dy*dy;
                    if(d2>=30*30)continue;
                    if(d2<.0001f){dx=1;dy=0;d2=1;}
                    float push=.5f*(30/std::sqrt(d2)-1);
                    p.bodyX+=push*dx;p.bodyY+=push*dy;
                    q.bodyX-=push*dx;q.bodyY-=push*dy;
                }
                float r=std::sqrt(p.bodyX*p.bodyX+p.bodyY*p.bodyY);
                if(r<43)
                {
                    if(r<.01f){p.bodyX=43;p.bodyY=0;}
                    else {p.bodyX*=43/r;p.bodyY*=43/r;}
                }
            }
    }
    void advance(int tick,int home)
    {
        if(wet>0) --wet;
        if(pulse>0) --pulse;
        if(hearthAge>=0 && hearthAge<100) ++hearthAge;
        if(burn>0 && --burn==0)
        {
            houses=std::max(1,houses-1);
            food/=2;
            fire=false;
            hearthAge=-1;
        }
        if(tick%100==0)
        {
            food=std::max(0,food-population/3);
            if(food && !burn) ideas+=std::max(0,2+int(fire)-need/2+int(need==0 && houses>=4));
            if(need>0 && tick%200==0) --need;
            if(!food) people[(tick/100)%population].faith=-1;
        }
        for(int i=0;i<population;++i)
        {
            Person& p=people[i];
            if(p.rest>0){--p.rest;continue;}
            // Enter the timber terraces at the edge of the plaza, keeping
            // supply traffic clear of both wings of the observatory.
            float dx=(p.lane ? 92.f : p.tx)-p.x;
            float dy=(p.lane ? p.lane*(86.f+float(i%4)*4.f) : p.ty)-p.y;
            float d=std::sqrt(dx*dx+dy*dy);
            float stride=(burn?6.f:3.6f)+0.26f*(i%4);
            if(d>stride)
            {
                p.x+=stride*dx/d;p.y+=stride*dy/d;
                p.walk+=stride;
                p.heading=std::atan2(dy,dx);
                continue;
            }
            if(p.lane){p.lane=0;continue;}
            if(p.task==Task::Return)
            {
                if(p.carrying)
                {
                    if((p.trips+i)%3==0) ++timber;
                    else food=std::min(40,food+1+int(fire)+int(wet>0));
                    p.carrying=false;
                }
                if(p.trips>0)meet(i);
                ++p.trips;
                if(burn || (fire && (p.trips+i)%5==0)) p.task=Task::Pray;
                else p.task=(i+p.trips)%3==0 ? Task::Raise : Task::Forage;
                float a=2.4f*i+1.8f*p.trips;
                p.tx=std::cos(a)*48;
                p.ty=std::sin(a)*48;
                if(p.task!=Task::Pray)
                {
                    int side=(i+p.trips)%2 ? 1 : -1;
                    if(p.task==Task::Raise)
                    {
                        p.lane=side;
                        p.tx=176.f+p.tx*.54f;
                        p.ty=side*(108.f+p.ty*.29f);
                    }
                    else
                    {
                        p.tx-=172.f;
                        p.ty+=side*100.f;
                    }
                }
            }
            else
            {
                if(p.task==Task::Pray && p.faith==-1 && !burn) p.faith=home;
                if(p.task==Task::Raise)p.lane=p.y<0?-1:1;
                p.carrying=p.task!=Task::Pray;
                p.task=Task::Return;
                p.tx=std::cos(2.4f*i)*64;
                p.ty=std::sin(2.4f*i)*64;
                p.rest=8+i%9;
            }
        }
        if(!burn && timber>=6+houses && houses<12)
        {
            timber-=6+houses++;
            ideas+=4;
        }
        if(tick%200==0 && food>=8 && population<MaxPeople && population<houses*2+5 && !burn)
        {
            food-=6;
            Person& child=people[population++];
            child.faith=home;
            child.bodyX=64*std::cos(2.4f*population);
            child.bodyY=64*std::sin(2.4f*population);
        }
        spaceCrowd();
    }
};
struct Duel
{
    Town town[2];
    int tick=0,power[2]={3,3},used[2]={},lastMaker=-1,lastWorld=-1,lastCard=-1,lastTime=-1000;
    int winner=-1,route=0;
    int unlocked=(1<<BaseCards)-1;
    int visitor=-1,rotation=0;
    void visit()
    {
        visitor=-1;
        if(patron==NoPatron || winner>=0 || (tick/Period+1)%3)return;
        for(int i=0;i<4;++i)
        {
            int card=Reprise+(rotation++%4);
            if(!(unlocked&(1<<card))){visitor=card;break;}
        }
    }
    int streak[2]={},faithStars[2]={},patron=NoPatron;
    // A founder remembers completed pairs between duels. The two cards
    // may target different worlds, but must be played in the same round.
    int bonds=0,readyRound=0,pairMask=0;
    int growth() const {return int(bonds>0)+int(bonds>=3);}
    int rest() const {return std::max(0,readyRound-tick/Period);}
    int pairBit(int c) const
    {
        if(patron==NoPatron || rest() || winner>=0)return 0;
        return c==Partner[patron]?1:c==Signature[patron]?2:0;
    }
    bool completes(int c) const {return (pairMask|pairBit(c))==3;}
    bool longGame=false,overtime=false;
    int stars(int m) const {return faithStars[m]+town[m].ideas/100;}
    int rounds() const {return !longGame?10:overtime?20:19;}
    int cutoff() const {return longGame?Period*20:Limit;}
    Duel()
    {
        town[0].wet=360;
        for(int w=0;w<2;++w)
            for(int i=0;i<town[w].population;++i)
            {
                Person& p=town[w].people[i];
                p.x=std::cos(i*2.4f)*float(50+18*i);
                p.y=std::sin(i*2.4f)*float(50+16*i);
                p.faith=i<5?w:-1;
                p.prevX=p.bodyX=p.x;p.prevY=p.bodyY=p.y;
            }
    }
    int support(int m) const {return town[0].followers(m)+town[1].followers(m);}
    int total() const {return town[0].population+town[1].population;}
    int faithPercent(int m) const {return 100*support(m)/total();}
    // Removing followers from the foreign world can break either requirement.
    int concordMargin(int m) const
    {
        int global=support(m)-(total()*70+99)/100+1;
        int abroad=town[1-m].followers(m)-3;
        return std::max(0,std::min(global,abroad));
    }
    bool available(int m,int c) const
    {
        return winner<0 && unsigned(m)<2 && c>=0 && c<Count &&
            (c<BaseCards || (m==0 && ((unlocked&(1<<c)) || c==visitor))) && power[m]>=Cost[c] && !(used[m]&(1<<c));
    }
    bool legal(int maker,int world,int c) const
    {
        if(unsigned(world)>1 || !available(maker,c))return false;
        const auto& t=town[world];
        if(c==Reprise)return world==0 && (used[0]&((1<<Rain)|(1<<Chorus)));
        if(c==Comet)return world==0;
        if(c==Eclipse)return !town[0].veiled || !town[1].veiled;
        if(c==Wind)return world==0 && power[maker]<3 && t.food>=8;
        if(c==Feast)return world==0 && !t.veiled && t.food>=6 && t.followers(maker)<t.population;
        if(c==Forge)return world==0 && t.timber>=6;
        if(c==Twins)return !town[0].veiled || !town[1].veiled;
        if(c==Phoenix)return !t.fire || t.burn>0;
        if(c==Grove)return t.houses<12 || (world==0 && (unlocked&(1<<Forge)));
        return !t.veiled || (c!=Chorus && c!=Veil);
    }
    bool play(int maker,int world,int c)
    {
        if(!legal(maker,world,c))return false;
        Town& t=town[world];
        power[maker]-=Cost[c];used[maker]|=1<<c;
        const bool hadFire=t.fire;
        t.pulse=80;t.lastGift=c;
        lastMaker=maker;lastWorld=world;lastCard=c;lastTime=tick;
        if(maker==world) t.need=std::min(6,t.need+Cost[c]);
        switch(c)
        {
        case Fire:
            if(!t.ready()) t.burn=160;
            else
            {
                // Relighting a hearth calls a festival instead of another discovery.
                t.convert(maker,t.fire ? 7 : 2);
                t.ideas+=t.fire ? 2 : 8;
                t.fire=true;t.burn=0;
            }
            break;
        case Rain:
            if(maker==0 && patron==Briar)t.timber+=4;
            t.wet=std::max(t.wet,600);
            t.food=std::min(40,t.food+6);
            if(t.burn){t.burn=0;t.fire=true;t.convert(maker,3);}
            else t.convert(maker,1);
            break;
        case Compass:
            t.ideas+=t.need>3 ? 10 : 22;
            t.timber+=4;
            break;
        case Veil:
            t.veiled=true;
            break;
        case Chorus:
            t.convert(maker,(t.fire ? 5 : 3)+int(maker==0 && patron==Lyra));
            break;
        case Orchard:
            t.ideas+=2*std::max(0,t.food+14-40);
            t.food=std::min(40,t.food+14);t.convert(maker,t.wet?5:2);break;
        case Grove:
            t.timber+=t.wet?12:9;break;
        case Wind:
            t.food-=8;++power[maker];break;
        case Feast:
            t.food-=6;t.convert(maker,6);break;
        case Twins:
            for(auto& side:town){side.convert(maker,4);side.pulse=80;side.lastGift=c;}
            break;
        case Phoenix:
            t.burn=0;t.fire=true;t.convert(maker,3);break;
        case Forge:
            t.timber-=6;t.ideas+=34;break;
        case Library:
            t.ideas+=std::min(40,4*t.houses);break;
        case Fireflies:
            t.ideas+=4+t.followers(maker);break;
        case Reprise:
            used[maker]&=~((1<<Rain)|(1<<Chorus));break;
        case Mirror:
            t.ideas+=8+std::clamp(town[1-world].ideas-t.ideas,0,16);break;
        case Eclipse:
            for(auto& side:town){side.veiled=true;side.lastGift=c;side.pulse=80;}
            break;
        case Comet:
            t.food=std::min(40,t.food+4);t.timber+=4;town[1].ideas+=12;break;
        }
        if(maker==0)
        {
            pairMask|=pairBit(c);
            if(pairMask==3)
            {
                ++bonds;pairMask=0;readyRound=tick/Period+3;
                if(patron==Briar)++power[0];
                if(patron==Lyra)town[0].ideas+=16;
                if(patron==Aster)town[0].veiled=true;
            }
        }
        if(!hadFire && t.fire)t.hearthAge=0;
        return true;
    }

    enum class Response { Ready, AfterReturn, Spent, NoPower, Shielded };
    // Whether the suggested counter is playable before the danger resolves.
    Response response(int card,int ticksLeft) const
    {
        if(card==Veil && town[0].veiled)return Response::Shielded;
        if(legal(0,0,card))return Response::Ready;
        if(tick<rounds()*Period-Period && Period-tick%Period<ticksLeft)return Response::AfterReturn;
        return used[0]&(1<<card)?Response::Spent:Response::NoPower;
    }
    struct Forecast
    {
        bool legal=false;
        int gained=0,displaced=0,ideas=0,food=0,timber=0,need=0,power=0;
        bool combo=false;
        int world=0,round=0,initialPower=0,initialFood=0,initialTimber=0;
        int myIdeas=0,rivalIdeas=0,myStars=0,rivalStars=0;
        int faithBefore=0,faithAfter=0,wetSeconds=0;
        bool burning=false,rescue=false,festival=false,protectedFaith=false;
        bool operator==(const Forecast&) const = default;
    };
    // Read both worlds from the same instant. Include secondary effects such
    // as Jun's ideas on Luma even if the selected world is Sable.
    Forecast changes(const Duel& after,int world) const
    {
        const Town& a=town[world];
        const Town& b=after.town[world];
        return {true,after.support(0)-support(0),support(1)-after.support(1),
            b.ideas-a.ideas,b.food-a.food,b.timber-a.timber,b.need,after.power[0],after.bonds>bonds,
            world,tick/Period,power[0],a.food,a.timber,
            after.town[0].ideas-town[0].ideas,after.town[1].ideas-town[1].ideas,
            longGame?after.stars(0)-stars(0):0,longGame?after.stars(1)-stars(1):0,
            faithPercent(0),after.faithPercent(0),(b.wet+19)/20,
            b.burn>0,a.burn>0 && !b.burn,a.fire,a.veiled};
    }
    Forecast preview(int world,int card) const
    {
        Duel after=*this;
        if(!after.play(0,world,card))return {};
        return changes(after,world);
    }
    // A visible omen commits Vesper to a target before the player responds.
    int omen=-1,omenAt=-1;
    bool fireThreat() const
    {
        return omen==Fire && omenAt>tick && town[0].houses<5 && town[0].wet<=omenAt-tick;
    }
    // Every third round from round two Vesper reserves two power. Commit
    // before the player acts. Count both the forecast and the actual gains.
    int mask=NoMask,ritualTime=-1000,harvest=0,converts=0,insight=0;
    int rituals=0,pointsFromMask=0;
    bool ritualRound() const {return mask!=NoMask && winner<0 && tick/Period%3==1;}
    int countdown() const {return ritualRound()?std::max(0,Warning-tick%Period):0;}
    int nextRitual() const
    {
        if(mask==NoMask || winner>=0)return 0;
        int r=2;
        while(r<=rounds() && (r-1)*Period+Warning<=tick)r+=3;
        return r<=rounds()?r:0;
    }
    int owlIdeas() const {return 2*town[1].followers(1);}
    int risk(int w) const
    {
        const Town& t=town[w];
        return t.veiled?0:std::min(4,t.population-t.followers(1));
    }
    void ritual()
    {
        if(power[1]<2 || !ritualRound() || tick%Period!=Warning || ritualTime==tick)return;
        power[1]-=2;ritualTime=tick;++rituals;
        harvest=converts=insight=0;
        if(mask==Moth)
        {
            if(!town[0].wet)harvest=std::min(8,town[0].food);
            town[0].food-=harvest;
            insight=2*harvest;
        }
        else if(mask==Nightingale)
        {
            int before=support(1);
            for(auto& t:town)t.convert(1,4);
            converts=support(1)-before;
        }
        else insight=owlIdeas();
        town[1].ideas+=insight;
        pointsFromMask+=converts+insight;
    }
    void rival()
    {
        if(winner>=0)return;
        Town& s=town[1];
        if(ritualRound())
        {
            // Resolve even if fully blocked. No follow-up on Luma in this round.
            if(tick%Period==Warning)ritual();
            if(s.burn && tick%20==0)play(1,1,Rain);
            if(tick%Period==440 && power[1])
            {
                if(s.food<6 || !s.ready())play(1,1,Rain);
                else if(!s.veiled && s.followers(1)<s.population)play(1,1,Chorus);
                else play(1,1,Veil);
            }
            return;
        }
        if(s.burn && tick%20==0) play(1,1,Rain);
        if(tick%Period==30)
        {
            if(streak[1] && !s.veiled && s.followers(1)*4>=s.population*3)play(1,1,Veil);
            else if(!s.fire && !s.ready()) play(1,1,Rain);
            else if((tick/Period)%3==1 && !town[0].ready()){omen=Fire;omenAt=tick+60;}
            else if(s.followers(1)*2<s.population) play(1,1,Chorus);
            else if((tick/Period)%3==1 && s.food<20) play(1,1,Rain);
            else if(!town[0].veiled){omen=Chorus;omenAt=tick+60;}
            else if(!s.veiled)play(1,1,Chorus);
        }
        if(tick==omenAt)
        {
            // A revealed Chorus spends its power even if a Veil intercepts it.
            if(!play(1,0,omen) && omen==Chorus && available(1,Chorus))
            {
                power[1]-=Cost[Chorus];used[1]|=1<<Chorus;
            }
            omen=-1;omenAt=-1;
        }
        if(tick%Period==210)
        {
            if(!s.fire && s.ready()) play(1,1,Fire);
            else if(mask==Nightingale && s.fire && !s.veiled && s.followers(1)+5<=s.population)play(1,1,Fire);
            else if(mask==Owl)play(1,1,Compass);
            else if(s.fire && (tick/Period==3 || (support(0)*10>total()*6 && (tick/Period)%3==2))) play(1,1,Fire);
            else play(1,1,Compass);
        }
        if(tick%Period==440 && power[1]>0)
        {
            if(s.food<6 || (used[1]&(1<<Chorus))) play(1,1,Rain);
            else play(1,0,Chorus);
        }
    }
    int merit(int m) const {return town[m].ideas+town[m].houses*5+support(m)*3;}
    void step()
    {
        if(winner>=0)return;
        ++tick;
        for(int w=0;w<2;++w)town[w].advance(tick,w);
        if(tick%Period==0)
        {
            pairMask=0;
            for(int m=0;m<2;++m)
            {
                town[m].veiled=false;
                power[m]=3;used[m]=0;
                streak[m]=concordMargin(m)>0?streak[m]+1:0;
            }
            bool a=town[0].ideas>=300,b=town[1].ideas>=300;
            if(longGame)
            {
                for(int m=0;m<2;++m)
                    if(streak[m]>=2){++faithStars[m];streak[m]=0;}
                if(tick>=rounds()*Period)
                {
                    if(stars(0)!=stars(1)){winner=int(stars(1)>stars(0));route=4;}
                    else if(!overtime)overtime=true;
                    else
                    {
                        winner=merit(0)==merit(1)?int(town[1].need<town[0].need):int(merit(1)>merit(0));
                        route=3;
                    }
                }
            }
            else if(streak[0]>=2 || streak[1]>=2){winner=streak[0]>=2?0:1;route=1;}
            else if(a!=b){winner=a?0:1;route=2;}
            else if(tick>=Limit || (a && b))
            {
                winner=merit(0)==merit(1)?int(town[1].need<town[0].need):int(merit(1)>merit(0));
                route=3;
            }
            visit();
        }
        rival();
    }
};

// First choose a Maker. Each win offers one exclusive and two shared
// rewards without replacement. The other Makers' cards stay out of the pool.
struct Journey
{
    static constexpr int Stops=3;
    enum Sky { Monsoon, Lanterns, Harvest, Quarry };
    int stage=-1,kept=0,choices[Stops]={},sky[4]={};
    int offers[Stops][3]={},patron=NoPatron,bonds=0;
    int flip=0,masks[Stops]={Moth,Nightingale,Owl};
    bool picking=false;
    bool active() const {return stage>=0;}
    int handSize() const {return BaseCards+kept;}
    int hand(int slot) const {return slot<BaseCards?slot:choices[slot-BaseCards];}
    void begin(uint32_t seed)
    {
        *this=Journey();stage=0;picking=true;
        auto draw=[&](int n){
            seed=seed*1664525u+1013904223u;
            return int((seed>>8)%uint32_t(n));
        };
        for(int i=0;i<4;++i){sky[i]=i;std::swap(sky[i],sky[draw(i+1)]);}
        for(int i=0;i<3;++i)offers[0][i]=Signature[i];
        int shared[4]={Reprise,Mirror,Eclipse,Comet};
        for(int i=3;i>0;--i)std::swap(shared[i],shared[draw(i+1)]);
        for(int j=0;j<4;++j)offers[1+j/2][1+j%2]=shared[j];
        flip=draw(2);
        for(int i=Stops-1;i>0;--i)std::swap(masks[i],masks[draw(i+1)]);
    }
    bool pick(int slot,Duel& duel)
    {
        if(!picking || unsigned(slot)>=3 || stage!=kept || kept>=Stops)return false;
        if(!stage)
        {
            patron=slot;
            const int personal[3][2]={{Grove,Wind},{Feast,Phoenix},{Library,Fireflies}};
            for(int i=0;i<2;++i)offers[1+i][0]=personal[patron][i^flip];
        }
        choices[kept++]=offers[stage][slot];
        picking=false;
        duel=Duel();duel.patron=patron;duel.longGame=true;duel.bonds=bonds;
        for(int i=0;i<kept;++i)duel.unlocked|=1<<choices[i];
        for(auto& t:duel.town)
        {
            switch(sky[stage])
            {
            case Monsoon:t.wet=1200;break;
            case Lanterns:t.fire=true;break;
            case Harvest:t.food=40;break;
            case Quarry:t.timber=8;break;
            }
        }
        if(patron==Aster)duel.town[0].timber+=6;
        duel.mask=masks[stage];
        duel.rotation=offers[1][1]-Reprise+stage;
        duel.town[1].ideas=stage*15;
        return true;
    }
    bool next(const Duel& duel)
    {
        if(!active() || picking || duel.winner!=0 || kept>=Stops)return false;
        bonds=duel.bonds;
        ++stage;picking=true;return true;
    }
};
}
