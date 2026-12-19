#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace Seed
{
constexpr int Period = 600; // 20 simulation steps per second
constexpr int Limit = Period * 10;
constexpr int MaxPeople = 24;
enum Card { Fire, Rain, Compass, Chorus, Veil, Count };
constexpr int Cost[] = {2,1,2,1,1};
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
    int streak[2]={};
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
        return winner<0 && unsigned(m)<2 && c>=0 && c<Count && power[m]>=Cost[c] && !(used[m]&(1<<c));
    }
    bool legal(int maker,int world,int c) const
    {
        if(unsigned(world)>1 || !available(maker,c))return false;
        return !town[world].veiled || (c!=Chorus && c!=Veil);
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
            t.wet=600;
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
            t.convert(maker,t.fire ? 5 : 3);
            break;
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
        if(tick<Limit-Period && Period-tick%Period<ticksLeft)return Response::AfterReturn;
        return used[0]&(1<<card)?Response::Spent:Response::NoPower;
    }
    struct Forecast
    {
        bool legal=false;
        int gained=0,displaced=0,ideas=0,food=0,timber=0,need=0,power=0;
    };
    Forecast preview(int world,int card) const
    {
        Duel after=*this;
        if(!after.play(0,world,card))return {};
        const Town& a=town[world];
        const Town& b=after.town[world];
        return {true,b.followers(0)-a.followers(0),a.followers(1)-b.followers(1),
            b.ideas-a.ideas,b.food-a.food,b.timber-a.timber,b.need,after.power[0]};
    }
    // A visible omen commits Vesper to a target before the player responds.
    int omen=-1,omenAt=-1;
    bool fireThreat() const
    {
        return omen==Fire && omenAt>tick && town[0].houses<5 && town[0].wet<=omenAt-tick;
    }
    void rival()
    {
        Town& s=town[1];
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
            for(int m=0;m<2;++m)
            {
                town[m].veiled=false;
                power[m]=3;used[m]=0;
                streak[m]=concordMargin(m)>0?streak[m]+1:0;
            }
            bool a=town[0].ideas>=300,b=town[1].ideas>=300;
            if(streak[0]>=2 || streak[1]>=2){winner=streak[0]>=2?0:1;route=1;}
            else if(a!=b){winner=a?0:1;route=2;}
            else if(tick>=Limit || (a && b))
            {
                winner=merit(0)==merit(1)?int(town[1].need<town[0].need):int(merit(1)>merit(0));
                route=3;
            }
        }
        rival();
    }
};
}
