#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "Seed.h"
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
    void Village(int W);
    void Cosmos();
    void RenderScene();
    void Controls(float Dt);
    void Showcase();
    void Chime(int Phrase);
    void UpdateView();
    void Focus(int Level);
};
