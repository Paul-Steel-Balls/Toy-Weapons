#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "Seed.h"
#include "Journal.h"
#include "Reactions.h"
#include "SeedSong.h"
#include "Maker.generated.h"

class UInstancedStaticMeshComponent;
class UPointLightComponent;
class ACameraActor;
class UDirectionalLightComponent;

struct FEnamelBatch
{
    UInstancedStaticMeshComponent* Component=nullptr;
    TArray<FTransform> Transforms;
};

UCLASS()
class AMakerGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    AMakerGameMode();
};

UCLASS()
class AMakerHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void DrawHUD() override;
private:
    Seed::Duel Match;
    Seed::Reactions Reactions;
    bool FinishingEffect=false;
    Seed::Journey Voyage;
    Seed::Journal Logbook,Bookmark;
    bool SaveFailed=false,CheckJournal=false;
    FString JournalPath() const;
    void ReadRun();
    void SaveRun();
    int HandSize() const {return Voyage.handSize()+int(Match.visitor>=0);}
    int HandCard(int Slot) const {return Slot<Voyage.handSize()?Voyage.hand(Slot):Match.visitor;}
    double StarUntil=0;
    FString StarMessage;
    enum Action { None, Sky, Planet, VillageView, Street, Follow, Switch, StopTime, Faster, Help, Audio, Restart, ExitGame, Home, Start, Learn, Next, Skip, Back, Progress, Shortcuts, Quick, StartRun, PickA, PickB, PickC, Founder, ContinueRun, RoundBreak, Picture };
    Action Pointed=None;
    bool Title=true,FaithView=false,KeysPage=false;
    int Lesson=-1,Marker=-1;
    int Played=-1,GiftWorld=0,PowerBefore=0,PowerAfter=0,GiftStep=-1;
    double BloomUntil=0;
    double GiftUntil=0;
    FString Outcome;
    Seed::Duel::Forecast LastPlays[Seed::Count]{};
    bool Give(int Card);
    bool QuickReview=false,Stability=false,Reel=false;
    double ShotTime() const
    {
        // Keep the live interval between the rescue and next refill intact.
        const int Index=FMath::Min(Shot,128);
        double Start=QuickReview?1.5+Index*1.2+FMath::Clamp(Index-9,0,6)*.8:4.+Index*2.;
        if(Shot<128)return Start;
        constexpr double Beats[]={0,1.7,2.9,3.15,4.12,4.78,5.54,7.1,7.98,8.85,9.6,11.,12.,13.3,14.1};
        return Start+Beats[FMath::Clamp(Shot-128,0,14)];
    }
    void BeginDuel(bool Guided);
    void Act(Action Tap,int Card);
    UPROPERTY() TMap<int32,TObjectPtr<UTexture2D>> Frames;
    UTexture2D* Frame(int W,int H,int Kind);
    SeedSong::Player Score;
    UPROPERTY() TObjectPtr<class USoundWaveProcedural> Stream;
    UPROPERTY() TObjectPtr<class UAudioComponent> Ensemble;
    TArray<TWeakObjectPtr<UAudioComponent>> Signals;
    bool RecordMix=false;
    void UpdateMusic();
    void StopMusic();
    int Citizen=-1;
    int WorldIndex=0,Zoom=2,Hover=-1,Shot=0,Speed=1;
    double Bank=0,Angle=0,Time=0,ViewTime=0;
    bool Guide=false,Muted=false,Paused=false,Capture=false,FirstView=true,Hide=false;
    bool PauseEachRound=false,FinePicture=false;
    bool StaticReady=false,BuildingSky=false;
    FVector Eye=FVector::ZeroVector,Look=FVector::ZeroVector,Centers[2];
    FVector TravelEye,TravelLook;
    double Travel=1;
    int LastZoom=-1,LastWorld=-1;
    TArray<float> FrameTimes;
    float CardLift[Seed::Count]={};
    int WarningTurn=-1;
    double PortraitYaw=0,FaceYaw=0;
    int LastCitizen=-1;
    FQuat Spins[2];
    UPROPERTY() TArray<TObjectPtr<UTexture2D>> Art;
    UPROPERTY() TObjectPtr<ACameraActor> Camera;
    UPROPERTY() TObjectPtr<AActor> Scene;
    UPROPERTY() TObjectPtr<UDirectionalLightComponent> Key;
    UPROPERTY() TArray<TObjectPtr<UPointLightComponent>> Fires;
    TMap<uint64,FEnamelBatch> Batches;
    void Model(int Kind,uint32 Ink,FVector Pos,FVector Size,FQuat Rotation=FQuat::Identity,bool Glow=false);
    UPROPERTY() TArray<TObjectPtr<class UProceduralMeshComponent>> Globes;
    void BuildRelief(int W);
    void Village(int W);
    void Cosmos();
    void RenderScene();
    void Controls(float Dt);
    void Showcase();
    void Chime(int Phrase);
    void UpdateView();
    void Focus(int Level);
};
