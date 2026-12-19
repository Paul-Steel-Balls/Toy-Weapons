#include "Maker.h"
#include "ProceduralMeshComponent.h"
#include "CanvasItem.h"
#include "Styling/CoreStyle.h"
#include "Glass.h"
#include "AudioMixerBlueprintLibrary.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/StaticMesh.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "Engine/GameViewportClient.h"
#include "GameFramework/PlayerController.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "ImageUtils.h"
#include "Sound/SoundWaveProcedural.h"
#include "Kismet/GameplayStatics.h"
#include "Components/AudioComponent.h"
#include "InputKeyEventArgs.h"
#include "Misc/CommandLine.h"
#include "Misc/FileHelper.h"
#include "HAL/FileManager.h"
#include "HAL/IConsoleManager.h"
#include "UnrealClient.h"
#include "Kismet/KismetSystemLibrary.h"

namespace
{
constexpr uint32 Gold=0xffc36b,Milk=0xffedc8,Ink=0x17233e,Wood=0x81433b,Teal=0x30d6c2,Rose=0xff6579;
constexpr int Ball=0,Block=1,Drum=2,Peak=3;
FLinearColor Dye(uint32 C,float A=1)
{
    auto L=FLinearColor::FromSRGBColor(FColor(C>>16,(C>>8)&255,C&255));
    L.A=A;return L;
}
FVector Ring(double R,double A,double Z=0){return FVector(R*cos(A),R*sin(A),Z);}
FQuat Yaw(double R){return FQuat(FVector::UpVector,R);}
const TCHAR* Resident(int Id,int World)
{
    const TCHAR* List[]={TEXT("Pip"),TEXT("Jun"),TEXT("Miri"),TEXT("Fig"),TEXT("Aster"),TEXT("Rue"),
        TEXT("Sol"),TEXT("Bee"),TEXT("Kit"),TEXT("Zia"),TEXT("Sorrel"),TEXT("Lux"),
        TEXT("Mica"),TEXT("Rio"),TEXT("Wren"),TEXT("Bay"),TEXT("Tavi"),TEXT("Dew"),
        TEXT("Lark"),TEXT("Ori"),TEXT("Lio"),TEXT("May"),TEXT("Tala"),TEXT("Koa")};
    return List[(Id+World*12)%Seed::MaxPeople];
}
const TCHAR* Names[]={TEXT("Luma"),TEXT("Sable")};
const TCHAR* Cards[]={TEXT("First Fire"),TEXT("Sweet Rain"),TEXT("Star Compass"),TEXT("The Chorus"),TEXT("Moon Veil"),
    TEXT("Sunfruit"),TEXT("Grove"),TEXT("Windmill"),TEXT("Feast"),TEXT("Twin Song"),TEXT("Phoenix"),TEXT("Star Forge"),TEXT("Library"),TEXT("Fireflies"),
    TEXT("Reprise"),TEXT("Mirror"),TEXT("Eclipse"),TEXT("Comet")};
const TCHAR* Makers[]={TEXT("Briar"),TEXT("Lyra"),TEXT("Aster")};
constexpr uint32 FounderColors[]={0xbbe55b,0xe4aaff,0xff9650};
const TCHAR* Talents[]={TEXT("+1 power"),TEXT("+16 Luma ideas"),TEXT("Shield Luma this round")};
const TCHAR* Titles[]={TEXT("Keeper of Groves"),TEXT("Voice of the Moons"),TEXT("Smith of the Stars")};
const TCHAR* Blessings[]={TEXT("Rain also gives 4 timber"),TEXT("Chorus wins 1 more follower"),TEXT("Start with 6 extra timber")};
const TCHAR* Signatures[]={TEXT("Sunfruit turns surplus into ideas"),TEXT("Twin Song recruits on both worlds"),TEXT("Star Forge turns timber into ideas")};
const TCHAR* Offers[][2]={
    {TEXT("+14 food and 2 followers"),TEXT("Wet ground boosts it to 5")},
    {TEXT("+9 timber for homes"),TEXT("+12 on wet ground")},
    {TEXT("Trade 8 food for 1 power"),TEXT("Luma only. Max 3 power.")},
    {TEXT("Spend 6 food on Luma"),TEXT("Win up to 6 followers")},
    {TEXT("Win 4 on each world"),TEXT("Shields block the song")},
    {TEXT("Light a hearth safely"),TEXT("Stop fire. Gain 3 followers.")},
    {TEXT("6 timber for 34 ideas"),TEXT("Spend Luma's timber")},
    {TEXT("4 ideas per home"),TEXT("Up to 40 ideas")},
    {TEXT("4 ideas plus 1 per follower"),TEXT("Counts your local followers")},
    {TEXT("Refresh Rain and Chorus"),TEXT("Luma only. Pay to replay.")},
    {TEXT("Gain 8 to 24 ideas"),TEXT("Bigger boost when behind")},
    {TEXT("Shield both worlds"),TEXT("Blocks conversions this round")},
    {TEXT("+4 food and timber on Luma"),TEXT("Vesper gains 12 ideas")}};
const TCHAR* Masks[]={TEXT("Sun Moth"),TEXT("Nightingale"),TEXT("Star Owl")};
constexpr uint32 MaskInks[]={0xffb364,0xff9fc7,0x88e8ff};
const TCHAR* MaskPlans[]={TEXT("Turns your food into ideas"),TEXT("Wins followers on both worlds"),TEXT("Scores ideas for Sable followers")};
const TCHAR* ShortPlans[]={TEXT("Protect food with Rain"),TEXT("Shield with Moon Veil"),TEXT("Win followers on Sable")};
const TCHAR* Answers[]={TEXT("Sweet Rain protects Luma"),TEXT("Moon Veil protects one world"),TEXT("Play The Chorus on Sable")};
const TCHAR* Skies[]={TEXT("Monsoon"),TEXT("Lantern Night"),TEXT("Harvest"),TEXT("Quarry")};
const TCHAR* SkyRules[]={TEXT("Both worlds start wet for 60s"),TEXT("Both hearths start lit"),TEXT("Both worlds start with full food"),TEXT("Both worlds start with 8 timber")};
static_assert(UE_ARRAY_COUNT(Cards)==Seed::Count && UE_ARRAY_COUNT(Offers)==Seed::Count-Seed::BaseCards);
FString GiftChange(int Card,int Food,int Timber,int Ideas,int Followers)
{
    switch(Card)
    {
    case Seed::Orchard:return FString::Printf(TEXT("+%d food  +%d ideas  +%d followers"),Food,Ideas,Followers);
    case Seed::Grove:return FString::Printf(TEXT("+%d timber"),Timber);
    case Seed::Wind:return TEXT("-8 food    +1 power");
    case Seed::Feast:return FString::Printf(TEXT("-6 food    +%d followers"),Followers);
    case Seed::Twins:return FString::Printf(TEXT("+%d followers across both worlds"),Followers);
    case Seed::Phoenix:return FString::Printf(TEXT("Safe hearth    +%d followers"),Followers);
    case Seed::Forge:return TEXT("-6 timber    +34 ideas");
    case Seed::Reprise:return TEXT("Rain and Chorus ready");
    case Seed::Eclipse:return TEXT("Both worlds shielded");
    case Seed::Comet:return FString::Printf(TEXT("+%d food  +4 timber  Rival +12 ideas"),Food);
    default:return FString::Printf(TEXT("+%d ideas"),Ideas);
    }
}
// One sequence drives both the highlighted card and accepted input.
constexpr int LessonCards[]={Seed::Fire,-1,-1,Seed::Chorus,-1,-1,Seed::Compass,Seed::Rain,-1,Seed::Fire,Seed::Veil,-1,-1};
constexpr int LastLesson=UE_ARRAY_COUNT(LessonCards)-1;
constexpr uint32 Hue[]={0xff9853,0x5ce2ce,0xf6c876,0xee9dcc,0xbbaaff,
    0xffce53,0x68f4c0,0x91e9fa,0xff93a3,0xc8aeff,0xff6931,0xf27354,0x82cafa,0xaaff77,0x95f6d3,0x91ebff,0xce8bff,0xff9747};
constexpr int Cues[]={0,1,2,3,7,1,2,4,3,3,0,2,2,4,4,2,7,0};
static_assert(UE_ARRAY_COUNT(Cues)==Seed::Count && UE_ARRAY_COUNT(Hue)==Seed::Count);
}

AMakerGameMode::AMakerGameMode()
{
    HUDClass=AMakerHUD::StaticClass();
    DefaultPawnClass=nullptr;
}
void AMakerHUD::BeginPlay()
{
    Super::BeginPlay();
    Capture=FParse::Param(FCommandLine::Get(),TEXT("ToyCapture"));
    Stability=Capture && FParse::Param(FCommandLine::Get(),TEXT("ToyStability"));
    Reel=Capture && FParse::Param(FCommandLine::Get(),TEXT("ToyReel"));
    QuickReview=Capture && FParse::Param(FCommandLine::Get(),TEXT("ToyQuickReview"));
    Scene=GetWorld()->SpawnActor<AActor>();
    auto* Root=NewObject<USceneComponent>(Scene);
    Scene->SetRootComponent(Root);Root->RegisterComponent();
    Camera=GetWorld()->SpawnActor<ACameraActor>();
    auto* Cam=Camera->GetCameraComponent();
    Cam->SetConstraintAspectRatio(false); Cam->SetFieldOfView(52);
    Cam->PostProcessSettings.bOverride_BloomIntensity=true;
    Cam->PostProcessSettings.BloomIntensity=0.8f;
    Cam->PostProcessSettings.bOverride_VignetteIntensity=true;
    Cam->PostProcessSettings.VignetteIntensity=0.48f;
    PlayerOwner->bAutoManageActiveCameraTarget=false;
    PlayerOwner->SetViewTarget(Camera);
    RecordMix=Capture && FParse::Param(FCommandLine::Get(),TEXT("DeterministicAudio"));
    Muted=(Capture && !RecordMix) || FParse::Param(FCommandLine::Get(),TEXT("NoSound"));
    if(RecordMix)UAudioMixerBlueprintLibrary::StartRecordingOutput(this,60.f);
    PlayerOwner->bShowMouseCursor=true;
    PlayerOwner->SetInputMode(FInputModeGameAndUI().SetHideCursorDuringCapture(false));
    for(int I=0;I<3;++I)
    {
        auto* Light=NewObject<UDirectionalLightComponent>(Scene);
        Light->SetMobility(EComponentMobility::Movable);
        Light->SetWorldRotation(FRotator(I==0?-48:I==1?-22:24,I==0?35:I==1?208:100,0));
        Light->SetLightColor(Dye(I==0?0xffdeb3:I==1?0x99caff:0xd799ff));
        Light->SetIntensity(I==0?5.f:I==1?2.4f:2.4f);
        // Make the warm key authoritative even as its daylight intensity falls.
        Light->SetForwardShadingPriority(3-I);
        Light->SetCastShadows(I==0);Light->RegisterComponent();
        if(I==0)Key=Light;
    }
    for(int W=0;W<2;++W)
    {
        auto* L=NewObject<UPointLightComponent>(Scene);
        L->SetMobility(EComponentMobility::Movable);
        L->SetCastShadows(false); L->SetAttenuationRadius(300);
        L->SetLightColor(Dye(0xff812a));L->RegisterComponent();
        Fires.Add(L);
        BuildRelief(W);
    }
    for(int C=0;C<Seed::Count;++C)
        Art.Add(FImageUtils::ImportFileAsTexture2D(FPaths::ProjectContentDir()/FString::Printf(TEXT("Illuminations/%d.png"),C)));
    Art.Add(FImageUtils::ImportFileAsTexture2D(FPaths::ProjectContentDir()/TEXT("Illuminations/Sky.png")));
    for(const TCHAR* Name:{TEXT("Halo.png"),TEXT("Sun.png")})
        Art.Add(FImageUtils::ImportFileAsTexture2D(FPaths::ProjectContentDir()/TEXT("Illuminations")/Name));
    for(int I=0;I<3;++I)
        Art.Add(FImageUtils::ImportFileAsTexture2D(FPaths::ProjectContentDir()/FString::Printf(TEXT("Illuminations/%d.png"),Seed::Count+I)));
    for(const TCHAR* Name:{TEXT("Moth.png"),TEXT("Nightingale.png"),TEXT("Owl.png")})
        Art.Add(FImageUtils::ImportFileAsTexture2D(FPaths::ProjectContentDir()/TEXT("Illuminations")/Name));
    Title=!Capture;
    if(!Capture)ReadRun();
    if(Title)Focus(1);
    RenderScene();
    UE_LOG(LogTemp,Display,TEXT("Toy Weapons: The Last Seed ready"));
}

void AMakerHUD::Model(int Kind,uint32 Color,FVector Pos,FVector Size,FQuat Rotation,bool Glow)
{
    uint64 Id=Color+(uint64(Kind)<<24)+(uint64(Glow)<<28)+(uint64(BuildingSky)<<29);
    auto& Batch=Batches.FindOrAdd(Id);
    if(!Batch.Component)
    {
        auto* Mesh=NewObject<UInstancedStaticMeshComponent>(Scene);
        const TCHAR* Shapes[]={TEXT("Sphere"),TEXT("Cube"),TEXT("Cylinder"),TEXT("Cone")};
        Mesh->SetStaticMesh(LoadObject<UStaticMesh>(nullptr,*FString::Printf(TEXT("/Engine/BasicShapes/%s.%s"),Shapes[Kind],Shapes[Kind])));
        Mesh->SetMobility(EComponentMobility::Movable);
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->SetCanEverAffectNavigation(false);
        Mesh->SetCastShadow(!Glow);
        auto* Base=LoadObject<UMaterialInterface>(nullptr,(Color==0x010101 || Color==0x010102)?TEXT("/Game/Illuminations/M_Firmament.M_Firmament"):Glow?TEXT("/Game/Illuminations/M_Lantern.M_Lantern"):TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
        auto* M=UMaterialInstanceDynamic::Create(Base,Mesh);
        M->SetVectorParameterValue(TEXT("Color"),Dye(Color)*(Glow?(Color==Gold?2.6f:Color==0xff5214?1.6f:4.f):1.f));
        if(Color==0x010101)
        {
            M->SetTextureParameterValue(TEXT("Panorama"),Art[Seed::Count]);
            M->SetVectorParameterValue(TEXT("Color"),FLinearColor(.52f,.52f,.63f));
        }
        if(Color==0x010102)
        {
            M->SetTextureParameterValue(TEXT("Panorama"),Art[Seed::Count+2]);
            M->SetVectorParameterValue(TEXT("Color"),FLinearColor(3.4f,1.7f,.9f));
        }
        Mesh->SetMaterial(0,M);Mesh->RegisterComponent();
        Batch.Component=Mesh;
    }
    Batch.Transforms.Emplace(Rotation,Pos,Size/100.);
}

void AMakerHUD::Cosmos()
{
    if(!StaticReady)
    {
    BuildingSky=true;
    Model(Ball,0x010101,FVector::ZeroVector,FVector(47000),FQuat(FVector::ForwardVector,PI*.41),true);

    FRandomStream R(315);
    for(int I=0;I<550;++I)
    {
        FVector V=R.VRand();
        if(I%3==0)V.Z=V.Z*0.22+V.X*0.4;
        double S=R.FRandRange(5,23);
        Model(Ball,I%7==0?Gold:0x99baff,V.GetSafeNormal()*12500,FVector(S),FQuat::Identity,true);
    }
    for(int J=0;J<3;++J)
    {
        double Radius=J==0?1730:J==1?2900:950;
        for(int I=0;I<240;++I)
        {
            double Arc=I*2*PI/240;
            Model(Block,J==2?0xae693a:0x465580,Ring(Radius,Arc),FVector(5,Radius*.0263,5),Yaw(Arc),true);
            if(I%10==0)Model(Block,Gold,Ring(Radius,Arc),FVector(I%30?22:44,7,7),Yaw(Arc),true);
        }
    }
    BuildingSky=false;
    }
    Model(Ball,0x010102,FVector::ZeroVector,FVector(756),Yaw(Time*.067),true);
    double A=2*PI*Time/30.;
    Model(Ball,Milk,Ring(950,A),FVector(108),FQuat::Identity,true);
    for(int I=1;I<32;++I)Model(Ball,Gold,Ring(950,A-I*.021),FVector(32-I),FQuat::Identity,true);
    for(int W=0;W<2;++W)
    {
        Centers[W]=Ring(W?2900:1730,(W?3.52:0.5)+Time*(W?.021:.034));
        Spins[W]=Yaw(Time*(W?-.05:.06));
        Village(W);
    }
}

// A continuous, painted height field. Build once per culture, then rotate
// the component as a unit. The inhabited pole stays level for the simulation.
void AMakerHUD::BuildRelief(int W)
{
    auto* Mesh=NewObject<UProceduralMeshComponent>(Scene);
    Mesh->SetMobility(EComponentMobility::Movable);
    Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Mesh->SetCanEverAffectNavigation(false);
    Mesh->RegisterComponent();
    Globes.Add(Mesh);
    constexpr int Columns=384,Rows=212;
    TArray<FVector> Points,Normals;
    TArray<FLinearColor> Paint;
    TArray<int32> Faces;
    auto Mix=[](uint32 A,uint32 B,double T){return FMath::Lerp(Dye(A),Dye(B),float(FMath::Clamp(T,0.,1.)));};
    for(int Row=0;Row<=Rows;++Row)
    {
        double Theta=PI*Row/Rows;
        for(int Col=0;Col<Columns;++Col)
        {
            double A=2*PI*Col/Columns;
            FVector N=Ring(sin(Theta),A,cos(Theta));
            FVector P=N+FVector(4.38+W*8.2,7.6,2.9);
            auto Noise=[&](double F){return double(FMath::PerlinNoise3D(P*F));};
            double Broad=Noise(2.65),Fine=Noise(27.),Grit=Noise(64.);
            double Field=Broad+.53*Noise(5.6)+.25*Noise(12.7)+.105*Fine+.055*Grit+.03;
            double Ridge=FMath::Max(0.,1.-2.5*fabs(Noise(7.25)+.25*Fine));
            double Height=FMath::Max(0.,Field)*(28.+42.*Ridge*Ridge);
            double R=438+Height;
            FLinearColor Color;
            if(Field<0.)
            {
                Color=Mix(W?0x241e57:0x071f4b,W?0x7356a5:0x087e9d,(Field+.56)*1.85);
                Color=FMath::Lerp(Color,Dye(W?0xe49cad:0x45dfcb),float(FMath::SmoothStep(-.145,0.,Field)));
                Color=FMath::Lerp(Color,Dye(0xc1f7eb),float(.7*FMath::SmoothStep(-.032,0.,Field)));
                Color*=float(1.+.18*Grit+.09*Fine);
                Color.A=.26f;
            }
            else
            {
                Color=Mix(W?0x923957:0x145755,W?0xf6ac54:0x85c95b,.48+Noise(9.4)+.36*Fine);
                Color=FMath::Lerp(Dye(0xf2cd8b),Color,float(FMath::SmoothStep(.018,.09,Field)));
                Color=FMath::Lerp(Color,Dye(W?0x76395d:0x40586c),float(FMath::SmoothStep(13.,30.,Height+Fine*8)));
                Color=FMath::Lerp(Color,Dye(0xe6f5ff),float(FMath::SmoothStep(26.,37.,Height+Grit*7)));
                Color*=float(1.+.30*Grit);
                Color.A=.83f;
            }
            double Edge=Theta+.025*Noise(8.)+.014*Fine;
            if(Edge<.99)
            {
                double Ground=443.12+.37*Fine+.18*Grit;
                double Blend=FMath::SmoothStep(.615,.99,Edge);
                double Shelf=FMath::Min(550.,Ground/FMath::Max(.1,N.Z));
                R=FMath::Lerp(Shelf,R,Blend)+Blend*(1-Blend)*(40*Fine+18*Grit+14*sin(Theta*112+Fine*6));
                FLinearColor Meadow=Mix(W?0xa95f43:0x2b875f,W?0xf5c470:0xa4d273,.47+.52*Noise(12.)+.42*Fine+.36*Grit);
                FLinearColor Rock=Mix(W?0x6b374e:0x344560,W?0xd79457:0x899979,.5+Fine+.24*sin(Theta*119+Fine*5));
                FLinearColor Bluff=FMath::Lerp(Meadow,Rock,float(FMath::SmoothStep(.626,.747,Edge)));
                Bluff.A=.84f;
                Color=FMath::Lerp(Bluff,Color,float(FMath::SmoothStep(.909,.99,Edge)));
            }
            Points.Add(N*R);
            Paint.Add(Color);
            if(Row<Rows)
            {
                int I=Row*Columns+Col,J=Row*Columns+(Col+1)%Columns;
                Faces.Append({I,J,I+Columns,J,J+Columns,I+Columns});
            }
        }
    }
    for(int I=0;I<Points.Num();++I)
    {
        int C=I%Columns;
        FVector Along=Points[I+(C==Columns-1?1-Columns:1)]-Points[I+(C==0?Columns-1:-1)];
        FVector Down=Points[FMath::Min(I+Columns,Points.Num()-1)]-Points[FMath::Max(I-Columns,0)];
        FVector Surface=FVector::CrossProduct(Down,Along).GetSafeNormal();
        Normals.Add(I<Columns || I>=Rows*Columns?Points[I].GetSafeNormal():Surface);
    }
    Mesh->CreateMeshSection_LinearColor(0,Points,Faces,Normals,{},Paint,{},false);
    Mesh->SetMaterial(0,LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Illuminations/M_Relief.M_Relief")));
}

void AMakerHUD::Village(int W)
{
    const auto& T=Match.town[W];
    const float Alpha=float(FMath::Clamp(Bank*20.,0.,1.));
    const auto& O=Centers[W];const auto& Q=Spins[W];
    // Portrait cutaway. Keep the path between the lens and the subject
    // clear of tall structures, even when the eased camera crosses a roof.
    auto Obstructs=[&](FVector Base,double Radius,double Height)
    {
        if(W!=WorldIndex || Citizen<0)return false;
        const auto& Subject=T.people[Citizen];
        FVector FacePosition(Subject.drawX(Alpha),Subject.drawY(Alpha),475);
        FVector Ray=Q.UnrotateVector(Eye-O)-FacePosition;
        FVector Offset=Base-FacePosition;
        double Len=FMath::Max(1.,Ray.SizeSquared2D());
        double U=FMath::Clamp((Offset.X*Ray.X+Offset.Y*Ray.Y)/Len,0.,1.);
        double Nearest=FMath::Max(0.,U-Radius/FMath::Sqrt(Len));
        return FVector::Dist2D(Offset,Ray*U)<Radius && FacePosition.Z+Ray.Z*Nearest<Base.Z+Height;
    };
    const uint32 Roof=W?0xbb385c:0x167e90,Leaf=W?0xe98061:0x4cb398,Grass=W?0xd09965:0x77bb83;
    const auto& R=Reactions.side[W];
    auto Envelope=[](double Age,double In,double Hold,double Out)
    {return FMath::SmoothStep(0.,In,Age)*(1.-FMath::SmoothStep(Hold,Out,Age));};
    double Rise=1;
    auto Put=[&](int K,uint32 C,FVector V,FVector S,FQuat D=FQuat::Identity,bool G=false)
    {
        if(Rise!=1){V.Z=445+(V.Z-445)*Rise;S.Z*=Rise;}
        Model(K,C,O+Q.RotateVector(V),S,Q*D,G);
    };;
    Globes[W]->SetWorldLocationAndRotation(O,Q);
    // Wind-sheared banks, with open gaps over the pole.
    FRandomStream Rand(891+W);
    for(int I=0;I<21;++I)
    {
        double B=I*2.4+Time*(.018+.005*sin(I));
        double Latitude=1.16+1.78*Rand.FRand();
        FVector V=Ring(sin(Latitude),B,cos(Latitude));
        FQuat D=Yaw(B)*FQuat(FVector::RightVector,Latitude);
        for(int J=-3;J<=3;++J)
        {
            FVector C=V*498+D.RotateVector(FVector(11*sin(I+J),J*24,5*cos(J)));
            double Width=1.-fabs(J)*.19;
            Put(Ball,I%3?0xcadfeb:0xfdebd4,C,FVector(44*Width,70*Width,22*Width),D);
        }
    }
    // Broken rock outcrops and cataracts at the settlement's rim.
    for(int I=0;I<98;++I)
    {
        double B=I*PI/49;
        if(I%24<2)
        {
            for(int J=0;J<10;++J)
            {
                double Drop=J*20.;
                double Radius=332+46*sin(J*.207);
                Put(Ball,J%2?0x4dbaba:0x55cbd4,Ring(Radius,B,423-Drop),FVector(21,18,39),Yaw(B));
                double U=fmod(J*.19+Time*.56,1.);
                Put(Ball,0xbafaf1,Ring(343+46*sin(U*2.04),B,427-U*186),FVector(3,5,17),Yaw(B));
            }
            Put(Ball,Milk,Ring(380,B,243),FVector(35,45,15),Yaw(B));
        }
        else
        {
            double H=Rand.FRandRange(18,52);
            Put(Ball,W?0xb45c4a:0x446869,Ring(312+7*sin(13*B),B,420-H*.31),FVector(28,31,H),Yaw(B));
            Put(Ball,Leaf,Ring(312,B,428),FVector(36,31,H*.65),Yaw(B));
        }
    }
    Put(Drum,0xdab075,FVector(0,0,443),FVector(260,260,3));
    Put(Drum,0xffda9e,FVector(0,0,444),FVector(193,193,2));
    // The sun compass is inlaid in the village square.
    for(int I=0;I<48;++I)
    {
        double A=I*PI/24;
        Put(Block,I%2?Wood:Gold,Ring(94,A,445.3),FVector(I%6?3:13,10,.6),Yaw(A));
        Put(Block,I%3?0xeabd82:Milk,Ring(112,A,445),FVector(21,13,1.1),Yaw(A));
        if(I%4==0)
            Put(Block,0xc18c58,Ring(54,A,445.2),FVector(34,3,.65),Yaw(A));
    }
    // Meet the outer paving just below the rim. The old paths shared
    // the same depth as the full square over 63 units of their length.
    for(int I=0;I<6;++I)Put(Block,0xeabd82,Ring(202,I*PI/3,443.78),FVector(146,24,1),Yaw(I*PI/3));
    for(int I=0;I<80;++I)
    {
        double A=I*2.4;
        FVector P=Ring(Rand.FRandRange(267,325),A,443);
        double H=Rand.FRandRange(45,109);
        if(Obstructs(P,48,150))continue;
        if(I%4==0 || P.X< -215)
        {
            Put(Ball,Leaf,P,FVector(76,68,34));
            continue;
        }
        if(I%5==1)
        {
            // Small flowering orchards with asymmetric crowns and wind-bent twigs.
            Put(Drum,Wood,P+FVector(0,0,22),FVector(10,10,49));
            for(int J=0;J<5;++J)
            {
                double B=J*2.4+A;
                FVector Branch=Ring(15,B,39+J*3);
                FVector End=Ring(27,B+.04*sin(Time*1.3+I),50+J*4);
                Put(Drum,Wood,P+Branch,FVector(4,4,40),Yaw(B)*FQuat(FVector::RightVector,.89));
                Put(Ball,J%2?(W?0xef6745:0xf79ea5):(W?0xffaa47:0xffc1b4),P+End,FVector(45,38,36),Yaw(B));
                Put(Ball,W?Gold:Milk,P+End+FVector(2,-6,15),FVector(9,13,7));
            }
            continue;
        }
        Put(Drum,Wood,P+FVector(0,0,17),FVector(9,9,39));
        Put(Peak,I%3?Leaf:Roof,P+FVector(0,0,H*.63),FVector(H*.66,H*.66,H));
        Put(Peak,I%3?Grass:Leaf,P+FVector(0,0,H*.94),FVector(H*.47,H*.47,H*.76));
    }
    for(int I=0;I<200;++I)
    {
        FVector P=Ring(Rand.FRandRange(132,300),I*2.4,447);
        Put(Ball,Leaf,P,FVector(5,5,10),FQuat(FVector::ForwardVector,sin(I)*.6));
        if(I%3==0)
        {
            Put(Ball,I%2?Milk:Gold,P+FVector(0,0,6),FVector(8,8,5));
            Put(Ball,W?Rose:0xea8737,P+FVector(0,0,8),FVector(4));
        }
    }
    // The future house has a real address, even when the timber came from a card.
    static const FVector2D Plots[]={
        {155,0},{-60,182},{58,-179},{39,190},{-42,-186},{145,192},
        {-147,-204},{150,-190},{-152,200},{-235,0},{8,270},{0,-265}};
    auto Plot=[](int I){return FVector(Plots[I].X,Plots[I].Y,445);};
    if(T.houses<12 && T.timber && !Obstructs(Plot(T.houses),42,39))
    {
        FVector Home=Plot(T.houses);
        Put(Drum,Wood,Home,FVector(73,73,4));
        Put(Drum,0xe6a252,Home+FVector(0,0,2),FVector(66,66,3));
        for(int J=0;J<FMath::Min(T.timber,6+T.houses);++J)
        {
            double A=J*2*PI/(6+T.houses);
            Put(Block,Wood,Home+Ring(27,A,13),FVector(6,7,22),Yaw(A));
            Put(Block,Gold,Home+Ring(27,A,25),FVector(7,8,3),Yaw(A));
        }
        for(int J=0;J<FMath::Min(6,T.timber);++J)
            Put(Block,Wood,Home+FVector((J%3-1)*9,0,9+(J/3)*9),FVector(8,36,8));
    }
    double WoodAge=ViewTime-R.wood;
    if(WoodAge<1.1 && R.plot>=0 && R.plot<12 && Citizen<0)
    {
        FVector From(170,104,476);
        if(R.woodSource>=0 && R.woodSource<T.population)
        {
            const auto& Worker=T.people[R.woodSource];
            From=FVector(Worker.drawX(Alpha),Worker.drawY(Alpha),473);
        }
        for(int J=0;J<(R.woodSource<0?3:1);++J)
        {
            double U=FMath::SmoothStep(0.,.78,WoodAge-J*.12);
            if(U<=0 || U>=1)continue;
            FVector End=Plot(R.plot)+FVector((J-1)*10,0,18);
            FVector Log=FMath::Lerp(From,End,U)+FVector(0,0,102*sin(U*PI));
            FQuat Axis=Yaw((1-U)*2.3)*FQuat(FVector::ForwardVector,PI*.5);
            Put(Drum,Wood,Log,FVector(12,12,47),Axis);
            for(int Side:{-1,1})
            {
                Put(Drum,Gold,Log+Axis.RotateVector(FVector(0,0,Side*14)),FVector(13,13,3),Axis);
                Put(Drum,0xf7bf75,Log+Axis.RotateVector(FVector(0,0,Side*24)),FVector(10,10,1),Axis);
            }
        }
    }
    for(int I=0;I<T.houses;++I)
    {
        Rise=1;
        double BuildAge=ViewTime-R.raised[I];
        FVector P=Plot(I);
        if(BuildAge<2.25 && !Obstructs(P,50,145))
        {
            // Lay the sill, then raise the walls. Finish with a small shower
            // of sawdust and a spring in the roof.
            Put(Drum,Wood,P,FVector(72,72,8));
            for(int J=0;J<6;++J)
            {
                double U=FMath::SmoothStep(.1,.65,BuildAge-.04*J)*(1.-FMath::SmoothStep(.62,.96,BuildAge));
                Put(Block,0xdf904a,P+Ring(27,J*PI/3,4+17*U),FVector(6,7,4+34*U),Yaw(J*PI/3));
            }
            double U=FMath::SmoothStep(1.15,2.22,BuildAge);
            if(U>0)for(int J=0;J<16;++J)
                Put(Ball,Gold,P+Ring(36+24*U,J*2.4,5+(39+J%5*6)*sin(U*PI)),FVector(5*(1-U)),FQuat::Identity,true);
        }
        if(BuildAge<.62)continue;
        Rise=FMath::SmoothStep(.59,1.5,BuildAge);
        if(BuildAge>1.5 && BuildAge<1.9)Rise+=.048*sin((BuildAge-1.5)*PI/.4);
        double A=atan2(P.Y,P.X);
        FQuat D=Yaw(A);
        auto Part=[&](int K,uint32 C,double X,double Z,FVector Size,bool G=false)
        {Put(K,C,P+D.RotateVector(FVector(X,0,Z)),Size,D,G);};
        bool Hall=I==0 && T.houses>=4;
        int Floors=1+int(T.ideas>70 && I%2==0)+int(T.ideas>170 && I%3==0)+int(Hall);
        if(I==9)Floors=1;
        double H=Floors*42.;
        if(Obstructs(P,Hall?89:64,H+(Hall?136:80)))
        {
            Part(Drum,Wood,0,3,FVector(71,71,6));
            continue;
        }
        // Stacked lantern houses with a covered porch and paired timber columns.
        Part(Block,Wood,-35,3,FVector(18,28,6));
        Part(Block,Roof,-34,29,FVector(19,29,4));
        for(int Side:{-1,1})
            Put(Drum,Wood,P+D.RotateVector(FVector(-40,Side*12,16)),FVector(3,3,26));
        Part(Drum,Wood,0,4,FVector(71,71,9));
        Part(Drum,Milk,0,H/2,FVector(59,59,H));
        Part(Block,Wood,-28,14,FVector(8,17,30));
        for(int F=0;F<Floors;++F)
        {
            Part(Drum,Roof,0,F*42+38,FVector(69,69,5));
            if(F>0)
            {
                Part(Drum,Wood,0,F*42+1,FVector(76,76,3));
                Part(Drum,Gold,0,F*42+11,FVector(76,76,2));
            }
            Part(Drum,Gold,0,F*42+35,FVector(62,62,2));
            for(int J=0;J<7;++J)
            {
                if(!J && !F)continue;
                double B=A+PI+J*2*PI/7;
                Put(Block,Wood,P+Ring(29,B,F*42+20),FVector(5,14,23),Yaw(B));
                Put(Block,T.fire?Gold:Ink,P+Ring(31,B,F*42+20),FVector(3,9,17),Yaw(B),T.fire);
                Put(Block,Wood,P+Ring(33,B,F*42+23),FVector(2,11,1.6),Yaw(B));
                if(F>0)Put(Drum,Wood,P+Ring(37,B,F*42+6),FVector(2,2,11));
            }
        }
        Part(Drum,Wood,0,H-2,FVector(82,82,4));
        Part(Drum,Gold,0,H+1,FVector(85,85,2));
        if(W)
        {
            // Sable's lacquered onion domes and gilded drum.
            Part(Drum,Roof,0,H+7,FVector(74,74,12));
            Part(Ball,Rose,0,H+20,FVector(72,72,58));
            Part(Drum,Gold,0,H+18,FVector(74,74,2));
            Part(Peak,Roof,0,H+40,FVector(49,49,40));
        }
        else
        {
            // Luma's tiered bell roofs with a tiny cupola.
            Part(Peak,Roof,0,H+19,FVector(88,88,39));
            Part(Drum,Leaf,0,H+16,FVector(61,61,4));
            Part(Peak,0x296684,0,H+30,FVector(69,69,30));
            Part(Drum,Milk,0,H+40,FVector(23,23,16));
            Part(Peak,Roof,0,H+50,FVector(36,36,21));
        }
        if(Hall)
        {
            for(int Side:{-1,1})
            {
                FVector Wing=P+FVector(0,Side*41,0);
                Put(Drum,Milk,Wing+FVector(0,0,H*.36),FVector(34,34,H*.72));
                Put(Peak,Roof,Wing+FVector(0,0,H*.72+24),FVector(48,48,55));
                Put(Ball,Gold,Wing+FVector(0,0,H*.72+54),FVector(8),D,true);
            }
            // Armillary crown spins above the observatory.
            for(int Axis=0;Axis<2;++Axis)
            {
                FQuat Tilt=Yaw(Time*.7+Axis*PI*.5)*FQuat(FVector::ForwardVector,1.26);
                for(int J=0;J<32;++J)
                {
                    double Arc=J*PI/16;
                    Put(Block,Gold,P+FVector(0,0,H+97)+Tilt.RotateVector(Ring(27,Arc)),FVector(2,6,2),Tilt*Yaw(Arc),true);
                }
            }
            Part(Ball,Gold,0,H+97,FVector(23),true);
        }
        Part(Drum,Wood,0,H+54,FVector(3,3,28));
        Part(Ball,Gold,0,H+70,FVector(10),T.fire);
        if(Floors>1)
        {
            // Twin pennants move in the same breeze as the grain.
            for(int J=0;J<5;++J)
                Put(Block,W?Rose:Teal,P+FVector(3+J*5,3*sin(Time*3+J),H+62),FVector(6,2,12-J));
        }
    }
    Rise=1;
    // Covered galleries connect neighboring districts as the town grows.
    for(int Side:{-1,1})
    {
        if(T.houses<(Side<0?5:4))continue;
        FVector Span(Side<0?8:-11,Side*184,489);
        if(Obstructs(Span,61,48))continue;
        Put(Block,Wood,Span,FVector(68,21,6));
        Put(Block,Roof,Span+FVector(0,0,32),FVector(69,28,5));
        for(int J=-2;J<=2;++J)
        {
            Put(Block,Wood,Span+FVector(J*13,0,-21),FVector(4,11,46));
            for(int Edge:{-1,1})
                Put(Drum,Gold,Span+FVector(J*13,Edge*9,15),FVector(2,2,33));
        }
        for(int Edge:{-1,1})
        {
            Put(Block,Gold,Span+FVector(0,Edge*10,11),FVector(70,2,2));
            Put(Ball,Gold,Span+FVector(0,Edge*12,23),FVector(7,7,10),FQuat::Identity,T.fire);
        }
    }
    // A wave of leaves follows the drops down each row. Food controls
    // the lasting head height. Sunfruit grows in pairs above the terraces.
    double Shower=ViewTime-R.rain,Fruit=ViewTime-R.fruit;
    for(int J:{-1,1})
    {
        FVector Farm(-178,J*104,446);
        Put(Block,Wood,Farm,FVector(86,70,4));
        for(int I=0;I<5;++I)
        {
            Put(Block,T.wet?0x432d46:0x684038,Farm+FVector(0,I*13-26,2),FVector(81,9,3));
            for(int K=0;K<8;++K)
            {
                FVector Stem=Farm+FVector(K*10-35,I*13-26,4);
                double Ripple=Envelope(Shower-.075*K-.052*I,.47,1.5,2.9);
                double Bloom=Envelope(Fruit-.06*K,.46,1.45,2.65);
                double H=6+T.food*.34+sin(I+K+Time)*1.7+Ripple*22+Bloom*9;
                FVector Tip=Stem+FVector(0,0,H);
                Put(Drum,0x729340,Stem+FVector(0,0,H*.5),FVector(2,2,H));
                Put(Ball,T.wet?0x99ce40:Gold,Tip,FVector(5,5,9));
                if(T.wet || Ripple>0 || Bloom>0)
                    for(int S:{-1,1})
                        Put(Ball,S>0?0x90cd42:0x40ad59,Stem+FVector(S*(3+Ripple*2),0,H*.64),
                            FVector(3,5,9+Ripple*9),FQuat(FVector::RightVector,.85*S));
                if(Bloom>0 && (K%2==0 && I%2==0))
                {
                    FVector Bud=Tip+FVector(0,0,6*Bloom);
                    Put(Ball,0xff9c12,Bud,FVector(16,16,18)*Bloom);
                    Put(Ball,Gold,Bud+FVector(-4,0,4)*Bloom,FVector(8,9,9)*Bloom,FQuat::Identity,true);
                    Put(Ball,Leaf,Bud+FVector(3,0,10)*Bloom,FVector(11,6,4)*Bloom,FQuat(FVector::RightVector,-.55));
                }
            }
        }
        if(Shower<2.7 && Citizen<0)
        {
            for(int K=0;K<19;++K)
            {
                double U=(Shower-K*.075)/.96;
                if(U<=0 || U>1)continue;
                FVector Base=Farm+FVector(K*23%78-39,K*19%64-32,10);
                if(U<.76)
                    Put(Ball,0x42aae2,Base+FVector(0,0,181*(1-U*U/.5776)),FVector(4,4,21),FQuat::Identity,true);
                else for(int N=0;N<4;++N)
                {
                    double V=(U-.76)/.24;
                    Put(Ball,0x74deff,Base+Ring(14*V,N*PI*.5,22*sin(V*PI)),FVector(5*(1-V)),FQuat::Identity,true);
                }
            }
        }
    }
    if(T.houses>=5 && !Obstructs(FVector(249,-14,445),96,211))
    {
        // Flour mill with sails pitched towards the square.
        FVector Mill(249,-14,445);
        Put(Drum,Milk,Mill+FVector(0,0,73),FVector(54,54,148));
        Put(Peak,Roof,Mill+FVector(0,0,170),FVector(81,81,56));
        for(int I=0;I<4;++I)
        {
            FQuat Pitch(FVector::ForwardVector,Time*1.2+PI*.5*I);
            Put(Block,Wood,Mill+FVector(-34,0,126)+Pitch.RotateVector(FVector(0,0,38)),FVector(6,5,78),Pitch);
            Put(Block,Gold,Mill+FVector(-35,0,126)+Pitch.RotateVector(FVector(0,10,48)),FVector(4,19,52),Pitch);
        }
        Put(Ball,Roof,Mill+FVector(-36,0,126),FVector(18));
    }
    // A dark fire bowl, hand-set stone rim and crossed logs hold a smaller flame.
    Put(Drum,0x48323a,FVector(0,0,446),FVector(56,56,3));
    for(int I=0;I<12;++I)
    {
        double A=I*PI/6;
        Put(Ball,I%3?0x715156:0x996956,Ring(28,A,448),FVector(13,16,10+2*cos(7*A)),Yaw(A));
    }
    for(int Tier=0;Tier<2;++Tier)
        for(int Side:{-1,1})
        {
            FQuat D=Yaw(.33+Tier*PI*.5);
            FVector P=D.RotateVector(FVector(0,Side*9,450+Tier*6));
            FQuat Axis=D*FQuat(FVector::RightVector,PI*.5);
            Put(Drum,0x542932,P,FVector(7,7,41),Axis);
            for(int End:{-1,1})
                Put(Drum,0xd28a53,P+D.RotateVector(FVector(End*20.6,0,0)),FVector(5,5,.6),Axis);
        }
    bool Lit=T.fire || T.burn;
    Fires[W]->SetWorldLocation(O+FVector(0,0,490));
    double Kindle=T.hearthAge<0?1.:FMath::SmoothStep(0.,.65,(T.hearthAge+Alpha)*.05);
    Fires[W]->SetIntensity(Lit?Kindle*(T.burn?1660.:840.)*(1+.045*sin(Time*5)+.025*cos(Time*7)):0.);
    if(Lit)
    {
        for(int I=0;I<14;++I)
        {
            double A=I*2.4;
            Put(Ball,I%3?0xa52811:0xff5214,Ring(12+6*sin(A*3),A,452),FVector(7,5,5),Yaw(A),true);
        }
        // Outer red petals shelter a gold heart. Stagger each tip with the updraft.
        for(int I=0;I<8;++I)
        {
            double A=I*2.4, Phase=Time*(6.2+I*.3)+A;
            double H=(I==0?30.:I<4?21.:14.)*(1+.24*sin(Phase)+.12*cos(Phase*1.7))
                *(T.burn?3.6:1.)*(.08+.92*Kindle);
            FVector Foot=Ring(I==0?0.:I<4?7.:14.,A,455);
            uint32 Tint=I==0?Gold:I<4?0xd63f0c:0x862009;
            double Width=(I==0?12.:9.)*(.12+.88*Kindle);
            FQuat Lean=Yaw(A)*FQuat(FVector::RightVector,.28*sin(Phase*.67)-.16);
            Put(Ball,Tint,Foot+FVector(0,0,H*.25),FVector(Width,Width,H*.64),Lean,true);
            Put(Peak,Tint,Foot+Lean.RotateVector(FVector(0,0,H*.64)),FVector(Width,Width,H*.83),Lean,true);
        }
        for(int I=0;I<25;++I)
        {
            double U=fmod(I*.133+Time*.59,1.);
            if(T.hearthAge>=0 && T.hearthAge<34 && U>T.hearthAge*.05*.59)continue;
            Put(Ball,I%3?Gold:0xff5214,Ring(7+U*16,I*2.4+Time*1.5,468+U*(T.burn?120:72)),FVector(1.8-U*1.5,1.8-U*1.5,3.3-U*3),FQuat::Identity,true);
        }
    }
    if(T.houses>=4 && !(W==WorldIndex && Citizen>=0))
    {
        // Copper festival lanterns strung over the two diagonal avenues.
        for(int Side:{-1,1})
        {
            FVector Start(139,Side*36,535),End(60,Side*155,553);
            Put(Drum,Wood,Start-FVector(0,0,45),FVector(3,3,93));
            Put(Drum,Wood,End-FVector(0,0,54),FVector(3,3,110));
            FVector Last=Start;
            for(int J=1;J<=16;++J)
            {
                double U=J/16.;
                FVector Next=FMath::Lerp(Start,End,U)-FVector(0,0,18*sin(PI*U));
                FVector Segment=Next-Last;
                Put(Block,Wood,(Last+Next)*.5,FVector(Segment.Size()+.5,1,1),Segment.Rotation().Quaternion());
                if(J%3==2)
                {
                    FVector Light=Next+FVector(sin(Time*2+J),0,-6);
                    Put(Ball,J%2?Gold:(W?Rose:Teal),Light,FVector(6,6,10),FQuat::Identity,T.fire);
                    Put(Drum,Wood,Light+FVector(0,0,5),FVector(6,6,2));
                }
                Last=Next;
            }
        }
    }
    if(T.veiled)
    {
        for(int J=0;J<80;++J)
        {
            double B=J*PI/40+Time*.15;
            FVector Gem=Ring(307,B,538+25*sin(B*5));
            Put(Ball,0x957aff,Gem,FVector(4,4,J%8?5:22),FQuat::Identity,true);
            if(J%8==0)Put(Ball,Milk,Gem,FVector(13,13,3),FQuat::Identity,true);
        }
    }
    bool Monsoon=Shower>50 && T.wet>600;
    if(T.wet>520 && (Shower<2.5 || Monsoon))
    {
        for(int I=0;I<130;++I)
        {
            double Phase=fmod((Monsoon?Time:Shower)*1.7+I*.1423,1.);
            FVector Rain=Ring(40+I*13%224,I*2.4,450+250*(1-Phase));
            if(Obstructs(Rain,18,10))continue;
            Put(Drum,0x67bfea,Rain,FVector(1,1,13),FQuat::Identity,true);
        }
    }
    if(T.fire)
    {
        for(int I=0;I<12;++I)
        {
            FVector Post=Ring(126,PI/12+I*PI/6,445);
            if(W==WorldIndex && Citizen>=0)
            {
                const auto& Subject=T.people[Citizen];
                double Dist=FVector::Dist2D(Post,FVector(Subject.drawX(Alpha),Subject.drawY(Alpha),445));
                // Telescope lamps into their sockets close to the portrait subject.
                Post.Z-=43*(1-FMath::SmoothStep(20.,68.,Dist));
            }
            Put(Drum,Wood,Post+FVector(0,0,13),FVector(3,3,26));
            Put(Ball,Gold,Post+FVector(0,0,28),FVector(7,7,11),FQuat::Identity,true);
            Put(Peak,Roof,Post+FVector(0,0,35),FVector(13,13,6));
        }
    }
    // Effects use planet-local positions, so they survive camera changes.
    auto Glint=[&](FVector At,double Size,uint32 Tint)
    {
        if(Size<.3)return;
        Put(Ball,Milk,At,FVector(.55*Size),FQuat::Identity,true);
        for(int Axis=0;Axis<3;++Axis)
        {
            FVector Scale(.21*Size);Scale[Axis]=(Axis==2?2.35:1.65)*Size;
            Put(Ball,Tint,At,Scale,FQuat::Identity,true);
        }
    };
    double Insight=ViewTime-R.inspiration,Ascend=ViewTime-R.star;
    double Joy=Envelope(Ascend,.7,2.,3.3);
    FVector Summit=Zoom==1?FVector(0,0,728):Ring(139,Angle+PI-.69,535);
    if(Insight<2.25 && Citizen<0)
    {
        int Count=FMath::Clamp(1+R.sparks/4,1,7);
        for(int J=0;J<Count;++J)
        {
            const auto& Thinker=T.people[(R.source+J)%T.population];
            bool Surplus=R.overflow>0 && R.inspiration==R.fruit;
            FVector From(Thinker.drawX(Alpha),Thinker.drawY(Alpha),497);
            if(Surplus)
            {
                double V=FMath::SmoothStep(.18,.84,Fruit-.055*J);
                if(V>0 && V<1)
                {
                    FVector Tree(-193+(J%3)*20,J%2?104:-104,486);
                    FVector Apple=FMath::Lerp(Tree,From,V)+FVector(0,0,62*sin(PI*V));
                    double K=FMath::Min(1.,6*sin(V*PI));
                    Put(Ball,0xff981a,Apple,FVector(18*K));
                    Put(Ball,0x8fce43,Apple+FVector(3,0,10)*K,FVector(14,6,5)*K);
                    Put(Ball,Gold,Apple+FVector(-5,1,3)*K,FVector(8*K),FQuat::Identity,true);
                }
            }
            double U=FMath::SmoothStep(Surplus?.78:.03,Surplus?1.79:1.52,Insight-.055*J);
            if(U<=0 || U>=1)continue;
            auto Path=[&](double V)
            {
                return FMath::Lerp(From,Summit,V)+Ring(52*sin(V*PI),J*2.4+V*2.7,26*sin(PI*V));
            };
            double Size=(6+5*sin(U*PI))*FMath::Min(1.,sin(U*PI)*5);
            Glint(Path(U),Size,W?Rose:0x46ceff);
            for(int K=1;K<=4 && U>.032*K;++K)
                Put(Ball,W?Rose:0x46ceff,Path(U-.032*K),FVector(Size*(.54-K*.09)),FQuat::Identity,true);
        }
    }
    if(Ascend<3.65 && Citizen<0)
    {
        // Five tapered points with a gold rim, pearl core and an orbital wreath.
        double U=Envelope(Ascend-.98,.63,1.52,2.62);
        double Radius=U*(Zoom==1?92:43);
        if(Radius>.3)
        {
            FVector C=Summit+FVector(0,0,26*U+17*FMath::SmoothStep(1.8,3.5,Ascend));
            FVector N=(Q.UnrotateVector(Eye-O)-C).GetSafeNormal();
            FQuat Face=N.Rotation().Quaternion();
            auto OnFace=[&](double B,double Reach,double Depth)
            {return C+Face.RotateVector(FVector(Depth,Reach*sin(B),Reach*cos(B)));};
            Put(Ball,0xff9914,C,FVector(.48,.94,.94)*Radius,Face,true);
            Put(Ball,Milk,C+N*(Radius*.23),FVector(.15,.51,.51)*Radius,Face,true);
            for(int I=0;I<5;++I)
            {
                double B=I*PI*.4+.23*sin(Ascend*2.4);
                Put(Peak,0xffa31e,OnFace(B,Radius*.65,0),FVector(.37,.65,.85)*Radius,
                    Face*FQuat(FVector::ForwardVector,-B),true);
            }
            for(int I=0;I<30;++I)
            {
                double B=I*PI/15+Ascend*.86;
                FVector Dot=OnFace(B,Radius*1.42,Radius*.22*sin(2*B));
                if(I%6==0)Glint(Dot,Radius*.12,W?Rose:Teal);
                else Put(Ball,Gold,Dot,FVector(.069*Radius),Face,true);
            }
        }
    }
    if(ViewTime-R.hearth<2.4 && Citizen<0)
        for(int I=0;I<13;++I)
        {
            double V=(ViewTime-R.hearth-I*.06)/1.5;
            if(V<=0 || V>=1)continue;
            Glint(Ring(20+V*60,I*2.4,473+95*V),7*sin(V*PI),Gold);
        }
    for(int I=0;I<T.population;++I)
    {
        const auto& P=T.people[I];
        double X=P.drawX(Alpha),Y=P.drawY(Alpha);
        if(W==WorldIndex && Citizen>=0 && Citizen!=I && Travel>.85)
        {
            // Open a narrow sightline in the crowd without changing simulated routes.
            const auto& FocusPerson=T.people[Citizen];
            FVector Offset(X-FocusPerson.drawX(Alpha),Y-FocusPerson.drawY(Alpha),0);
            FVector Forward=Q.UnrotateVector(Eye-Look).GetSafeNormal2D();
            if(FVector::DotProduct(Forward,Offset)>12 && Obstructs(FVector(X,Y,445),25,58))
                continue;
        }
        double Stride=P.walk*.105;
        double Step=P.rest?0:sin(Stride);
        double Glance=0,Attention=0;
        bool Visiting=false;
        double Facing=P.heading;
        if(P.companion>=0)
        {
            const auto& Friend=T.people[P.companion];
            double Dx=Friend.drawX(Alpha)-X,Dy=Friend.drawY(Alpha)-Y;
            Attention=T.burn?0.:1.-FMath::SmoothStep(43.,78.,sqrt(Dx*Dx+Dy*Dy));
            Visiting=Attention>0;
            double Turn=FMath::FindDeltaAngleRadians(Facing,atan2(Dy,Dx));
            if(P.rest)Facing+=Attention*Turn;
            else Glance=Attention*FMath::Clamp(Turn,-.85,.85);
        }
        // The nearest faces notice the first light before the outer ring answers.
        double Delay=.0025*sqrt(X*X+Y*Y)+.07*(I%5);
        double Age=(T.hearthAge+Alpha)*.05-Delay;
        double Wonder=T.fire && !T.burn && T.hearthAge>=0?
            FMath::SmoothStep(0.,.34,Age)*(1.-FMath::SmoothStep(1.7,2.7,Age)):0.;
        if(Wonder>0.)
        {
            double Turn=FMath::FindDeltaAngleRadians(Facing,atan2(-Y,-X));
            Glance=FMath::Lerp(Glance,FMath::Clamp(Turn,-1.1,1.1),Wonder);
            Attention*=1.-Wonder;
        }
        double Breath=sin(Time*4+I);
        double Blink=FMath::Clamp((fabs(sin(Time*.88+I*2.74))-.015)*18,0.,1.);
        bool Discovery=T.hearthAge>=0 && T.hearthAge<80 && !T.burn;
        bool FounderHere=W==0 && Match.patron!=Seed::NoPatron && I==Match.patron;
        double Burst=FounderHere?FMath::Clamp((BloomUntil-ViewTime)/1.4,0.,1.):0.;
        // Only actual converts answer. Keep both hands on a carried load.
        double JoinAge=ViewTime-R.people[I].joined-.038*(I%6);
        double Answer=R.people[I].side==P.faith?Envelope(JoinAge,.28,1.55,2.6):0.;
        double Share=Envelope(ViewTime-R.meal-.04*(I%6),.3,.85,1.7);
        double Shield=Envelope(ViewTime-R.shield-.05*(I%6),.5,1.5,2.65);
        double Excited=T.burn?0.:FMath::Max(FMath::Max(Answer,Joy),Share);
        bool Cheer=Discovery?(Age>.52 && Age<2.5):false;
        if(Burst>0 || Excited>.1)Cheer=true;
        double Hop=Discovery?7*FMath::Max(0.,sin((Age-.52)*PI/.66))*Wonder:0.;
        double Leap=FMath::Clamp((ViewTime-FMath::Max(R.people[I].joined,R.star+.64)-.055*(I%5))/.56,0.,1.);
        if(!P.carrying)Hop+=Excited*15*4*Leap*(1-Leap);
        double Wave=FMath::Max(Discovery && Cheer?.87:P.rest?.5:0.,Excited*(.85+.15*sin(ViewTime*12+I)));
        if(Burst>0)Wave=FMath::Max(Wave,Burst);
        if(Answer>0)
        {
            uint32 Heart=P.faith?Rose:Teal;
            FVector Lift(X,Y,504+17*Answer+4*sin(JoinAge*5));
            double B=Angle+PI;
            for(int S:{-1,1})
                Put(Ball,Heart,Lift+Ring(S*4.6*Answer,B+PI/2,3*Answer),FVector(13*Answer),FQuat::Identity,true);
            Put(Peak,Heart,Lift-FVector(0,0,5*Answer),FVector(21,20,15)*Answer,
                FQuat(FVector::ForwardVector,PI),true);
            for(int J=0;J<4;++J)
                Put(Ball,Heart,FVector(X,Y,466)+Ring(20,JoinAge*3+J*PI*.5,11*sin(J+JoinAge*3)),
                    FVector(4*Answer),FQuat::Identity,true);
        }
        if(Shield>0)for(int J=0;J<13;++J)
            Put(Ball,0xb592ff,FVector(X,Y,499)+Ring(17,J*2*PI/13+ViewTime,0),FVector(4*Shield),FQuat::Identity,true);
        FVector Base(X,Y,445+fabs(Step)*1.65+Hop);
        if(W==WorldIndex && I==Citizen)
        {
            // A route can reverse in one tick. Ease the visible turn so the
            // camera and shoulders travel together, without delaying the trip.
            double Aim=Facing+Glance;
            if(Citizen!=LastCitizen || WorldIndex!=LastWorld)FaceYaw=Aim;
            double Arc=FMath::FindDeltaAngleRadians(FaceYaw,Aim);
            double Limit=4.2*GetWorld()->GetDeltaSeconds();
            if(!Paused && !Guide && Match.winner<0)
                FaceYaw+=FMath::Clamp(Arc,-Limit,Limit);
            Facing=FaceYaw-Glance;
        }
        FQuat D=Yaw(Facing);
        FQuat Head=D*Yaw(Glance+.22*sin(Time*2.2+I))*FQuat(FVector::RightVector,-.12-.08*Breath-Wave*.16);
        if(Visiting && !Cheer)
            Head=Head*FQuat(FVector::RightVector,.17*Attention*sin(10*Time+I));
        auto Face=[&](uint32 C,double X,double Y,double Z,FVector S)
        {
            Put(Ball,C,Base+FVector(0,0,30+Breath*.45)+Head.RotateVector(FVector(X,Y,Z)),S,Head);
        };
        auto Limb=[&](uint32 C,double X,double Y,double Z,FVector S)
        {Put(Ball,C,Base+D.RotateVector(FVector(X,Y,Z)),S,D);};
        uint32 Cloth=P.faith<0?Gold:P.faith?Rose:Teal;
        for(int S:{-1,1})
        {
            double FootLift=P.rest?0:FMath::Max(0.,S*cos(Stride))*3;
            Limb(Ink,Step*S*4,S*3.6,4+FootLift,FVector(6,5,10));
            Limb(Wood,Step*S*5+1,S*3.6,2+FootLift,FVector(8,6,5));
            double Gesture=Wave;
            if(Visiting && !Cheer && S==(Glance<0?-1:1))
                Gesture=FMath::Lerp(Wave,.8+.2*sin(Time*15+I),Attention);
            if(P.carrying)
            {
                // Both hands cup the load. Keep the high cloth collar visible.
                Limb(Cloth,3,S*8,15,FVector(11,6,7));
                Limb(Cloth,8,S*8,12,FVector(11,6,6));
                Limb(Milk,13,S*8,11,FVector(6));
                continue;
            }
            Limb(Cloth,-Step*S*4,S*(8+Gesture*2),16+Gesture*4,FVector(7,7,11));
            Limb(Cloth,-Step*S*4,S*(8+Gesture*4.5),14+Gesture*9,FVector(6));
            Limb(Milk,-Step*S*5+1,S*(9+Gesture*5),12+Gesture*13,FVector(5.5));
        }
        Limb(Cloth,0,0,14,FVector(16,17,19));
        Limb(Milk,0,0,22,FVector(18,18,5));
        Face(Cloth,0,0,1,FVector(25,25,24));
        Face(Milk,5,0,.3,FVector(18,23,19));
        Face(Ink,6.3,0,.2,FVector(17.5,22,18));
        for(int S:{-1,1})
        {
            Face(Milk,14.45,S*4.1+Glance*.68,1,FVector(2.5,3.25,1+(4+Wonder)*Blink));
            Face(0xfa8890,12.72,S*6.6,-2,FVector(2.5,3.5,1.8));
            Face(Milk,13.1,S*4.3,T.burn?5.5:4.8+Breath*.45,FVector(1.7,3.2,.75));
            if(!Cheer) Face(0xffbf8f,14.86,S*1.1,-2.8,FVector(1,1.6,.95));
        }
        Face(0xffbf8f,14.82,0,-3.23,FVector(1,Cheer?2.5:1.6,Cheer?2.5:1.1));
        // Petal ears, glowing eyes and a sprung seed on the hood.
        for(int Side:{-1,1})
        {
            Face(Cloth,-1,Side*(8+.65*Step),9,FVector(7,6,I%3?11:16));
            Face(W?Rose:Gold,1,Side*8.5,10,FVector(3,4,6));
        }
        Face(Gold,-3+Step,0,14,FVector(6));
        if(I%3==1)Face(Leaf,-6+Step,2,16,FVector(7,4,3));
        if(FounderHere)
        {
            // A brass circlet grows into a different silhouette for each founder.
            // The cloth beneath it always follows the person's actual allegiance.
            int Rank=Match.growth();
            uint32 Gem=FounderColors[I];
            FVector Crown=Base+FVector(0,0,30+Breath*.45);
            auto Trim=[&](uint32 C,double U,double V,double Z,FVector Size,double Roll=0.,bool Glow=false)
            {
                Put(Ball,C,Crown+Head.RotateVector(FVector(U,V,Z)),Size,
                    Head*FQuat(FVector::ForwardVector,Roll),Glow);
            };
            Trim(0x723646,0,0,10.6,FVector(21,23,5));
            Trim(Gold,0,0,11.5,FVector(22,24,3));
            Trim(Gold,10,0,10.8,FVector(4,7,7));
            Trim(Gem,11.8,0,10.8,FVector(3,5,5));
            for(int Side:{-1,1})
            {
                double Sway=sin(Time*4+Side)*.09;
                if(I==Seed::Briar)
                {
                    Trim(0x187858,2,Side*11,14,FVector(7,7,17),-Side*.86+Sway);
                    Trim(0xb4e865,4.8,Side*11,14,FVector(3,3,15),-Side*.86+Sway);
                    for(int Petal=0;Petal<5;++Petal)
                    {
                        double B=Petal*2*PI/5;
                        Trim(0xff937e,6,Side*8+sin(B)*3,12+cos(B)*3,FVector(4,4,6),-B);
                    }
                    Trim(Gold,8,Side*8,12,FVector(4),0,true);
                }
                if(I==Seed::Lyra)
                {
                    for(int J=0;J<4;++J)
                        Trim(J%2?0xffe1f3:0xb893ff,3-J,Side*(10+J*1.8),14-J*1.5,
                            FVector(5,4,16-J*2),-Side*(.37+.26*J)+Sway);
                    Trim(Gold,3,Side*12,3,FVector(4,5,5));
                    Trim(Gem,3,Side*13,-1,FVector(3,4,6),Sway,true);
                }
                if(I==Seed::Aster)
                {
                    Trim(0x523149,2,Side*12,6,FVector(9,7,14));
                    Trim(Gold,3,Side*14,7,FVector(8,5,10));
                    Trim(Gem,5,Side*15,7,FVector(5,4,6),0,true);
                    Trim(0xc46736,2,Side*12,14,FVector(7,5,15),-Side*.48);
                    Trim(Gold,2,Side*15,19,FVector(5,4,9),-Side*.73);
                }
                // Spring-mounted fan of feathers, leaves or ember blades.
                if(Rank)
                {
                    for(int J=0;J<(Rank==1?3:5);++J)
                    {
                        double Arc=.38+.31*J+.13*sin(Time*5+J*.35);
                        double Length=(Rank==1?14.:23.)-J*1.6;
                        FVector Anchor(-6-Step,Side*(7+Length*.57*sin(Arc)),20+Length*.57*cos(Arc));
                        FQuat Fan=D*FQuat(FVector::ForwardVector,-Side*Arc);
                        FVector Tip=Base+D.RotateVector(Anchor);
                        Put(Ball,J%2?Milk:Gem,Tip,FVector(5,6,Length),Fan);
                        Put(Ball,Gold,Tip+D.RotateVector(FVector(2.2,0,0)),FVector(1.4,1.4,Length*.82),Fan);
                        if(Rank==2)Put(Ball,Gem,Tip+Fan.RotateVector(FVector(0,0,Length*.5)),FVector(2.2),Fan,true);
                    }
                }
            }
            if(Rank || Burst>0)
            {
                double H=23+1.8*sin(Time*3);
                Trim(Gold,0,0,H,FVector(4,6,11),0,true);
                Trim(Milk,0,0,H,FVector(4,10,3),0,true);
                if(Rank==2)
                {
                    for(int J=0;J<18;++J)
                    {
                        double B=J*PI/9+Time*.55;
                        Trim(J%3?Gold:Gem,0,11*sin(B),H+7*cos(B),FVector(1.8,J%3?3:2.8,J%3?1.4:3.5),-B,J%3==0);
                    }
                }
                if(Burst>0)for(int J=0;J<14;++J)
                    Put(Ball,J%2?Gem:Gold,Base+Ring(22+20*(1-Burst),J*2.4+Burst*2,14+J*3+25*(1-Burst)),
                        FVector(1.8,1.8,5)*Burst,D,true);
            }
        }
        Limb(Wood,0,0,11,FVector(16,17,3));
        Limb(Gold,8,0,11,FVector(3,5,4));
        Limb(Cloth,-8,Step*2,20,FVector(14,16,4));
        Limb(Cloth,-15,Step*3,18,FVector(8,7,3));
        if(P.carrying)
        {
            auto Load=[&](int Shape,uint32 Tint,FVector Pile,FVector Scale,FQuat Rot=FQuat::Identity)
            {
                Put(Shape,Tint,Base+D.RotateVector(Pile),Scale,D*Rot);
            };
            if((P.trips+I)%3==0)
            {
                // Twine around a triangle of billets, with pale end grain.
                FQuat Across(FVector::ForwardVector,PI*.5);
                for(int J=-1;J<=1;++J)
                {
                    FVector Log(15+J*2.7,0,J?11:15);
                    Load(Drum,0x87432b,Log,FVector(5,5,26),Across);
                    for(int Side:{-1,1})
                        Load(Drum,0xf7bf75,Log+FVector(0,Side*13.1,0),FVector(3.8,3.8,.5),Across);
                }
                for(int Side:{-1,1})
                    Load(Drum,Gold,FVector(15,Side*6,12.5),FVector(11.3,11.3,1.8),Across);
            }
            else
            {
                Load(Drum,Wood,FVector(15,0,11),FVector(10,16,7));
                Load(Drum,0xe6a252,FVector(15,0,14),FVector(11,17,2));
                for(int J=-2;J<=2;++J)
                {
                    double Reach=J*3.2;
                    Load(Ball,Gold,FVector(16,Reach,18-abs(J)),FVector(4,4,9),FQuat(FVector::ForwardVector,-J*.29));
                    Load(Ball,Leaf,FVector(18,Reach,15),FVector(2,3,6),FQuat(FVector::RightVector,.6));
                }
            }
        }
    }
}


void AMakerHUD::Focus(int Level)
{
    Citizen=-1;
    Zoom=FMath::Clamp(Level,0,3);
}
void AMakerHUD::RenderScene()
{
    for(auto& Pair:Batches) if(!(Pair.Key>>29)) Pair.Value.Transforms.Reset();
    Cosmos();
    for(auto& Pair:Batches)
    {
        if(StaticReady && (Pair.Key>>29))continue;
        auto& B=Pair.Value;
        if(B.Component->GetInstanceCount()!=B.Transforms.Num())
        {
            B.Component->ClearInstances();
            if(B.Transforms.Num()) B.Component->AddInstances(B.Transforms,false,false,false);
        }
        else if(B.Transforms.Num()) B.Component->BatchUpdateInstancesTransforms(0,B.Transforms,false,true,true);
    }
    StaticReady=true;
    UpdateView();
}
void AMakerHUD::UpdateView()
{
    FVector Center=Centers[WorldIndex];
    FVector Target=Center+FVector(0,0,420),Dest;
    double A=PI+Angle+Time*(WorldIndex?-.05:.06);
    int32 Width=0,Height=0;
    PlayerOwner->GetViewportSize(Width,Height);
    double Margin=FMath::Max(1.,double(Width)/FMath::Max(1,Height)/1.6);
    switch(Zoom)
    {
    case 0:
    {
        double Orbit=Angle+Time*.021+1.95;
        Target=Ring(660,Orbit);
        Dest=Target+Ring(7680,Orbit,4780);
        break;
    }
    case 1:
        Target=Center+FVector(0,0,-74);
        Dest=Center+Ring(2530,A,1510);
        if(Title)
        {
            FVector Slide=Ring(512,A+PI*.5);
            Target+=Slide;
            Dest+=Slide;
        }
        break;
    case 2:
    {
        double Growth=FMath::Clamp((Match.town[WorldIndex].houses-2)/4.,0.,1.);
        Target.Z=403+Growth*93;
        Dest=Center+Ring(785+Growth*114,A+Growth*.39,1020+Growth*125);
        break;
    }
    default:Target.Z=462;Dest=Center+Ring(213,A,537);break;
    }
    if(Citizen>=0)
    {
        const auto& P=Match.town[WorldIndex].people[Citizen];
        const float Alpha=float(FMath::Clamp(Bank*20.,0.,1.));
        const double X=P.drawX(Alpha),Y=P.drawY(Alpha);
        Target=Center+Spins[WorldIndex].RotateVector(FVector(X,Y,469));
        // Bias the portrait toward the open square when near architecture.
        double FromEdge=FMath::SmoothStep(68.,160.,FMath::Sqrt(X*X+Y*Y));
        // Track the rendered gaze including greetings. Favor the square only
        // within a three-quarter view. Manual orbit remains an explicit offset.
        double Inward=FMath::FindDeltaAngleRadians(FaceYaw,atan2(-Y,-X));
        double Desired=FaceYaw+FMath::Lerp(.15,FMath::Clamp(Inward,-.48,.48),FromEdge);
        if(Citizen!=LastCitizen || WorldIndex!=LastWorld)PortraitYaw=Desired;
        double Turn=FMath::FindDeltaAngleRadians(PortraitYaw,Desired);
        PortraitYaw+=FMath::Clamp(Turn,-1.12,1.12)*(1.-exp(-GetWorld()->GetDeltaSeconds()*7.5));
        if(!WorldIndex && Citizen==Match.patron && Match.patron!=Seed::NoPatron)
        {
            Target.Z+=13;
            Dest=Target+Ring(143,A-PI+PortraitYaw,65+FromEdge*55);
        }
        else Dest=Target+Ring(159,A-PI+PortraitYaw,125+FromEdge*44);
    }
    LastCitizen=Citizen;
    Dest=Target+(Dest-Target)*Margin;
    if(FirstView){Eye=Dest;Look=Target;FirstView=false;}
    else if(Zoom!=LastZoom || (Zoom && LastWorld!=WorldIndex))
    {
        TravelEye=Eye;TravelLook=Look;Travel=0;
    }
    LastZoom=Zoom;LastWorld=WorldIndex;
    double Dt=GetWorld()->GetDeltaSeconds();
    if(Travel<1)
    {
        Travel=FMath::Min(1.,Travel+Dt/(Zoom==0?1.38:1.08));
        double U=Travel*Travel*Travel*(10+Travel*(-15+6*Travel));
        double Lift=FMath::Min(1400.,FVector::Dist(TravelLook,Target)*.28)*sin(U*PI);
        Eye=FMath::Lerp(TravelEye,Dest,U)+FVector(0,0,Lift);
        Look=FMath::Lerp(TravelLook,Target,U);
    }
    else
    {
        double Blend=1-exp(-Dt*(Citizen<0?8.:19.));
        Eye=FMath::Lerp(Eye,Dest,Blend);Look=FMath::Lerp(Look,Target,Blend);
    }
    Camera->SetActorLocationAndRotation(Eye,(Look-Eye).Rotation());
    Key->SetIntensity(float(2.35+2.1*cos(Time*.137)));
}
FString AMakerHUD::JournalPath() const
{
    return FPaths::ProjectSavedDir()/TEXT("SaveGames")/
        (Capture?TEXT("Automation16.sav"):TEXT("Starfall16.sav"));
}

void AMakerHUD::ReadRun()
{
    Bookmark={};SaveFailed=false;
    FString File=JournalPath();
    int64 Bytes=IFileManager::Get().FileSize(*File);
    if(Bytes<0)return;
    TArray<uint8> Data;
    if(Bytes!=sizeof(Seed::Journal) || !FFileHelper::LoadFileToArray(Data,*File) || Data.Num()!=sizeof(Seed::Journal))
    {
        SaveFailed=true;return;
    }
    Seed::Journal Candidate;
    FMemory::Memcpy(&Candidate,Data.GetData(),sizeof(Candidate));
    if(!Candidate.version)return; // An ended run has no Continue button.
    Seed::Journey Trip;Seed::Duel Game;
    if(Candidate.restore(Trip,Game))Bookmark=Candidate;
    else SaveFailed=true;
}

void AMakerHUD::SaveRun()
{
    if(!Voyage.active() || Voyage.picking || (Capture && !CheckJournal))return;
    Logbook.tick=Match.tick;Logbook.world=WorldIndex;
    bool Finished=Match.winner==1 || (Match.winner==0 && Voyage.kept==Seed::Journey::Stops);
    Seed::Journal Entry=Finished?Seed::Journal():Logbook;
    if(!Finished && !Entry.valid()){SaveFailed=true;return;}
    FString File=JournalPath(),Pending=File+TEXT(".pending");
    TArray<uint8> Data;
    Data.Append(reinterpret_cast<const uint8*>(&Entry),sizeof(Entry));
    IFileManager& Files=IFileManager::Get();
    // Write a sibling first so partial writes cannot replace the last good run.
    SaveFailed=!Files.MakeDirectory(*FPaths::GetPath(File),true) ||
        !FFileHelper::SaveArrayToFile(Data,*Pending) || !Files.Move(*File,*Pending,true,false);
    if(!SaveFailed)Bookmark=Entry;
    else UE_LOG(LogTemp,Warning,TEXT("Starfall save could not be written"));
}

void AMakerHUD::BeginDuel(bool Guided)
{
    StopMusic();Score={};Match=Seed::Duel();Bank=0;Guide=false;Hide=false;
    Match.longGame=Guided;
    Title=false;Lesson=Guided?0:-1;Paused=Guided;Speed=1;Focus(2);
    WorldIndex=0;Angle=0;WarningTurn=-1;Hover=-1;Pointed=None;StarUntil=0;
    FaithView=false;KeysPage=false;Played=-1;BloomUntil=0;
    for(auto& Play:LastPlays)Play={};
    Reactions=Seed::Reactions();FinishingEffect=false;
    for(float& Lift:CardLift)Lift=0;
}

// Keep the actual change visible even if Vesper immediately plays another card.
bool AMakerHUD::Give(int Card)
{
    const auto& T=Match.town[WorldIndex];
    int Ideas=T.ideas,Food=T.food,OldTimber=T.timber,Followers=Match.support(0),PreviousPower=Match.power[0];
    bool Burning=T.burn>0;
    int Prior=Match.bonds;
    const Seed::Duel Before=Match;
    if(!Match.play(0,WorldIndex,Card))return false;
    LastPlays[Card]=Before.changes(Match,WorldIndex);
    Reactions.observe(Before,Match,ViewTime,Card,WorldIndex);
    if(Voyage.active()){Logbook.record(Match.tick,WorldIndex,Card);SaveRun();}
    PowerAfter=Match.power[0];
    Played=Card;GiftWorld=WorldIndex;PowerBefore=PreviousPower;
    GiftStep=Lesson+1;GiftUntil=ViewTime+5.;
    int Gained=Match.support(0)-Followers;
    switch(Card)
    {
    case Seed::Fire:
        Outcome=T.burn?FString(TEXT("Wildfire! Send rain now")):
            FString::Printf(TEXT("+%d ideas    +%d followers"),T.ideas-Ideas,Gained);
        break;
    case Seed::Compass:
        Outcome=FString::Printf(TEXT("+%d ideas    +%d timber"),T.ideas-Ideas,T.timber-OldTimber);
        break;
    case Seed::Rain:
        Outcome=FString::Printf(TEXT("%s    +%d food"),Burning?TEXT("Fire out"):TEXT("Safe for 30s"),T.food-Food);
        if(T.food==Food)Outcome=Burning?TEXT("Fire out    Food full"):TEXT("Safe for 30s    Food full");
        if(T.timber!=OldTimber)Outcome+=TEXT("    +4 timber");
        break;
    case Seed::Chorus:Outcome=Gained?FString::Printf(TEXT("+%d followers"),Gained):FString(TEXT("Everyone here follows you"));break;
    case Seed::Veil:Outcome=TEXT("Shielded until next round");break;
    default:Outcome=GiftChange(Card,T.food-Food,T.timber-OldTimber,T.ideas-Ideas,Gained);break;
    }
    if(Match.bonds>Prior)
    {
        BloomUntil=ViewTime+1.4;
        Chime(8+Match.patron);
    }
    else Chime(Cues[Card]);
    return true;
}

// Clicks, shortcut keys and the recorded lesson all use the same actions.
void AMakerHUD::Act(Action Tap,int Card)
{
    if(Tap==ExitGame)
    {
        bool Warned=SaveFailed;
        SaveRun();
        if(SaveFailed && !Warned && Voyage.active())return;
        UKismetSystemLibrary::QuitGame(this,PlayerOwner,EQuitPreference::Quit,false);
        return;
    }
    if(Tap==Picture && Guide)
    {
        if(auto* Scale=IConsoleManager::Get().FindConsoleVariable(TEXT("r.ScreenPercentage")))
        {
            FinePicture=!FinePicture;
            Scale->Set(FinePicture?125.f:100.f,ECVF_SetByCode);
        }
        return;
    }
    if(Tap==Audio){Muted=!Muted;if(Muted)StopMusic();return;}
    if(Tap==ContinueRun && Title && Bookmark.valid())
    {
        Seed::Journey Trip;Seed::Duel Game;
        Seed::Duel::Forecast History[Seed::Count]{};
        if(!Bookmark.restore(Trip,Game,&History)){SaveFailed=true;return;}
        BeginDuel(false);Voyage=Trip;Match=Game;Logbook=Bookmark;
        std::copy_n(History,Seed::Count,LastPlays);
        WorldIndex=int(Bookmark.world);Paused=true;Bank=0;FaithView=Match.streak[1]>0;
        Chime(4);return;
    }
    if(Tap==Home)
    {
        SaveRun();
        if(SaveFailed && Voyage.active() && !Voyage.picking && Match.winner<0)return;
        Voyage={};BeginDuel(false);Title=true;Focus(1);return;
    }
    if(Tap==StartRun && (Title || Match.winner>=0))
    {
        BeginDuel(false);Paused=true;Focus(1);
        Logbook.start(Capture?63u:uint32(FPlatformTime::Cycles64()));
        Voyage.begin(Logbook.seed);Chime(4);
        return;
    }
    if(Voyage.picking)
    {
        if(Tap>=PickA && Tap<=PickC)
        {
            BeginDuel(false);
            int Slot=int(Tap)-int(PickA);
            if(Voyage.pick(Slot,Match)){Logbook.pick(Slot);SaveRun();}
            Chime(2);
        }
        return;
    }
    if(Title)
    {
        if(Tap==Learn || Tap==Start || Tap==Quick){BeginDuel(Tap==Learn);Match.longGame=Tap!=Quick;}
        return;
    }
    if(Tap==Help || Tap==Back){SaveRun();Guide=!Guide;KeysPage=false;Hide=false;Hover=-1;return;}
    if(Tap==Restart)
    {
        if(!Voyage.active()){bool Long=Match.longGame;BeginDuel(false);Match.longGame=Long;return;}
        if(Match.winner<0 || Guide)return;
        if(Voyage.next(Match)){Paused=true;Hover=-1;Pointed=None;Chime(4);}
        else Act(StartRun,-1);
        return;
    }
    if(Guide){if(Tap==Shortcuts)KeysPage=!KeysPage;return;}
    if(Match.winner>=0){if(Tap==Learn){Voyage={};BeginDuel(true);}return;}
    if(Tap==Progress){FaithView=!FaithView;return;}
    if(Lesson>=0)
    {
        if(Tap==Skip){Lesson=-1;Paused=false;Focus(2);return;}
        bool Advance=Tap==Next;
        if(Lesson==1 && Tap==Follow){Citizen=0;Zoom=3;++Lesson;}
        else if((Lesson==2 || Lesson==4) && Tap==Switch)
        {WorldIndex=1-WorldIndex;Focus(2);FaithView=WorldIndex==1;++Lesson;}
        else if((Lesson==5 || Lesson==8 || Lesson==11) && Advance)
        {
            // Resolve real rounds so the player sees both a threat and a save.
            int Goal=(Match.tick/Seed::Period+1)*Seed::Period;
            while(Match.tick<Goal && Match.winner<0)Match.step();
            Bank=0;FaithView=Lesson!=5;
            Chime(Match.streak[1]?6:4);++Lesson;
        }
        else if(Lesson==LastLesson && Advance){Lesson=-1;Paused=false;FaithView=false;}
        else
        {
            if(Card>=0 && Card==LessonCards[Lesson] && Give(Card))
            {
                ++Lesson;
                if(Lesson==7)
                {
                    while(Match.tick<Seed::Period+30 && Match.winner<0)Match.step();
                    Bank=0;
                }
            }
        }
        return;
    }
    if(Tap==StopTime){Paused=!Paused;if(Paused)SaveRun();}
    if(Tap==RoundBreak && Match.longGame)
    {
        PauseEachRound=!PauseEachRound;
        if(PauseEachRound){Paused=true;SaveRun();}
    }
    if(Tap==Faster)Speed=Speed==1?3:1;
    if(Tap==Switch){WorldIndex=1-WorldIndex;Citizen=-1;}
    if(Tap==Founder && Match.patron!=Seed::NoPatron)
    {
        WorldIndex=0;Angle=0;
        Citizen=Match.patron;Zoom=3;
    }
    if(Tap==Follow){Citizen=(Citizen+1)%Match.town[WorldIndex].population;Zoom=3;}
    if(Tap>=Sky && Tap<=Street)Focus(int(Tap)-int(Sky));
    if(Card>=0)Give(Card);
}
void AMakerHUD::Controls(float Dt)
{
    auto Press=[&](FKey K){return PlayerOwner->WasInputKeyJustPressed(K);};
    if(Press(EKeys::M))Act(Audio,-1);
    if(Voyage.picking)
    {
        if(Press(EKeys::Escape))Act(Home,-1);
        else if(Press(EKeys::LeftMouseButton))Act(Pointed,-1);
        else if(Press(EKeys::One))Act(PickA,-1);
        else if(Press(EKeys::Two))Act(PickB,-1);
        else if(Press(EKeys::Three))Act(PickC,-1);
        return;
    }
    if(Title)
    {
        if(Press(EKeys::N))Act(StartRun,-1);
        else if(Press(EKeys::C))Act(ContinueRun,-1);
        else if(Press(EKeys::Enter))Act(Learn,-1);
        else if(Press(EKeys::SpaceBar))Act(Start,-1);
        else if(Press(EKeys::Q))Act(Quick,-1);
        else if(Press(EKeys::Escape))Act(ExitGame,-1);
        else if(Press(EKeys::LeftMouseButton))Act(Pointed,-1);
        return;
    }
    if(Press(EKeys::Escape) || Press(EKeys::G)){Act(Help,-1);return;}
    if(Press(EKeys::LeftMouseButton)){Act(Pointed,Pointed==None?(Marker>=0?Marker:Hover):-1);return;}
    if(Guide)return;
    if(Press(EKeys::R))Act(Restart,-1);
    if(Press(EKeys::Enter))Act(Match.winner>=0?Restart:Next,-1);
    if(Press(EKeys::SpaceBar))Act(StopTime,-1);
    if(Press(EKeys::F))Act(Faster,-1);
    if(Press(EKeys::T))Act(RoundBreak,-1);
    if(Press(EKeys::Tab))Act(Switch,-1);
    if(Press(EKeys::C))Act(Follow,-1);
    if(Press(EKeys::J))Act(Founder,-1);
    if(Lesson<0 && Match.winner<0)
    {
        if(Press(EKeys::H)){Hide=!Hide;Hover=-1;Pointed=None;}
        if(Press(EKeys::MouseScrollUp))Focus(Zoom+1);
        if(Press(EKeys::MouseScrollDown))Focus(Zoom-1);
        if(Press(EKeys::O))Focus(0);
        if(Press(EKeys::P))Focus(1);
        if(Press(EKeys::V))Focus(2);
        if(Press(EKeys::B))Focus(3);
        Angle+=Dt*(int(PlayerOwner->IsInputKeyDown(EKeys::D))-int(PlayerOwner->IsInputKeyDown(EKeys::A)));
    }
    const FKey Keys[]={EKeys::One,EKeys::Two,EKeys::Three,EKeys::Four,EKeys::Five,EKeys::Six,EKeys::Seven,EKeys::Eight,EKeys::Nine};
    for(int Slot=0;Slot<HandSize();++Slot)if(Press(Keys[Slot]))Act(None,HandCard(Slot));
}
void AMakerHUD::StopMusic()
{
    if(IsValid(Ensemble))Ensemble->FadeOut(.05f,0.f);
    for(auto& Signal:Signals)if(Signal.IsValid())Signal->FadeOut(.05f,0.f);
    Signals.Reset();
    Ensemble=nullptr;Stream=nullptr;
}

void AMakerHUD::UpdateMusic()
{
    if(Muted)return;
    if(!Stream)
    {
        Stream=NewObject<USoundWaveProcedural>(this);
        Stream->SetSampleRate(Glass::Rate);
        Stream->NumChannels=1;
        Stream->Duration=INDEFINITELY_LOOPING_DURATION;
    }
    const auto& Town=Match.town[WorldIndex];
    SeedSong::Scene Mix{WorldIndex==1,Town.houses>=5,Town.houses>=8,Town.fire || Town.burn>0,
        Town.wet>520,Match.omen>=0 || Match.countdown()>0 || Town.burn>0 || Match.streak[1]>0,
        Zoom==3?1.f:Zoom==2?.58f:Zoom==1?.15f:0.f};
    // Keep about 200 ms buffered. Bound catch-up even if the mixer is behind.
    constexpr int AudioFrames=1200;
    for(int N=0;N<4 && Stream->GetAvailableAudioByteCount()<4*AudioFrames*2;++N)
    {
        int16 PCM[AudioFrames];
        Score.render(Mix,PCM,AudioFrames);
        Stream->QueueAudio(reinterpret_cast<const uint8*>(PCM),sizeof(PCM));
    }
    if(!IsValid(Ensemble))
        Ensemble=UGameplayStatics::SpawnSound2D(this,Stream);
}

void AMakerHUD::Chime(int Phrase)
{
    if(Muted)return;
    TArray<int16> PCM;
    PCM.SetNumUninitialized(Glass::Samples);
    Glass::strike(Phrase,PCM.GetData());
    USoundWaveProcedural* Bell=NewObject<USoundWaveProcedural>();
    Bell->SetSampleRate(Glass::Rate);
    Bell->NumChannels=1;
    Bell->Duration=2.f;
    Bell->QueueAudio(reinterpret_cast<const uint8*>(PCM.GetData()),PCM.Num()*sizeof(int16));
    if(auto* Sound=UGameplayStatics::SpawnSound2D(this,Bell))
    {
        Signals.RemoveAll([](const auto& Signal){return !Signal.IsValid() || !Signal->IsPlaying();});
        Signals.Add(Sound);
        Sound->FadeOut(2.f,0.f);
    }
}
void AMakerHUD::Showcase()
{
    if(Reel)
    {
        // 24 fps review of the real gifts, followed by a live construction
        // tick and a visit to the other world. Never touch a player's save.
        if(Shot==0)
        {
            Act(Home,-1);Act(StartRun,-1);Act(PickA,-1);Paused=true;Hide=true;
            Match.town[0].food=30;Match.town[0].ideas=87;Match.town[0].timber=4;
            Match.town[0].wet=0;
            IFileManager::Get().MakeDirectory(*(FPaths::ProjectDir()/TEXT("Saved/Reel")),true);
        }
        if(Shot==64)Act(None,Seed::Rain);
        if(Shot==104)Act(None,Seed::Orchard);
        if(Shot==191)Act(StopTime,-1);
        if(Shot==252)Act(Switch,-1);
        if(Shot==285)Act(None,Seed::Chorus);
        if(Shot>=48 && Shot<360)
            FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(
                FPaths::ProjectDir()/FString::Printf(TEXT("Saved/Reel/Frame%03d.png"),Shot-48)),false,false);
        if(++Shot>364)UKismetSystemLibrary::QuitGame(this,PlayerOwner,EQuitPreference::Quit,false);
        return;
    }
    if(Stability)
    {
        // Consecutive fixed-step samples after the camera and lighting settle.
        if(Shot==0)
        {
            BeginDuel(false);Hide=true;
            IFileManager::Get().MakeDirectory(*(FPaths::ProjectDir()/TEXT("Saved/Stability")),true);
        }
        if(Shot==140)Paused=true;
        if(Shot==270){Paused=false;Focus(1);Speed=3;}
        if((Shot>=120 && Shot<132) || (Shot>=250 && Shot<262) || (Shot>=400 && Shot<412))
            FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/
                FString::Printf(TEXT("Saved/Stability/Frame%03d.png"),Shot)),false,false);
        if(++Shot>415)UKismetSystemLibrary::QuitGame(this,PlayerOwner,EQuitPreference::Quit,false);
        return;
    }
    if(ViewTime<ShotTime())return;
    const TCHAR* Shots[]={TEXT("Village"),TEXT("Hearth"),TEXT("Planet"),TEXT("System"),TEXT("City")};
    if(RecordMix && (Shot==5 || Shot==6))
        for(EInputEvent E:{IE_Pressed,IE_Released})
            PlayerOwner->InputKey(FInputKeyEventArgs(GetWorld()->GetGameViewport()->Viewport,
                FInputDeviceId::CreateFromInternalId(0),EKeys::M,E,FPlatformTime::Cycles64()));
    if(RecordMix && Shot==24)
        UAudioMixerBlueprintLibrary::StopRecordingOutputToAnyPath(this,EAudioRecordingExportType::WavFile,
            TEXT("ToyMix"),FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("Saved")));
    if(Shot==19){WorldIndex=1;Paused=true;}
    if(Shot==20)
    {
        if(Hover!=Seed::Chorus || !Match.town[0].veiled || !Match.town[1].veiled ||
           Match.preview(1,Seed::Chorus).legal || Match.power[0]!=2)
        {UE_LOG(LogTemp,Error,TEXT("Double veil failed"));}
        else UE_LOG(LogTemp,Display,TEXT("Double veil passed"));
        FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("Saved/DoubleVeil.png")),false,false);
    }
    if(Shot==21)
    {
        while(Match.tick%Seed::Period && Match.winner<0)Match.step();
    }
    if(Shot==22)
    {
        if(Match.winner!=1 || Match.route!=1 || Match.town[0].veiled || Match.town[1].veiled ||
           Match.preview(1,Seed::Chorus).legal)
        {UE_LOG(LogTemp,Error,TEXT("Concord ending failed"));}
        else UE_LOG(LogTemp,Display,TEXT("Concord ending passed"));
        FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("Saved/Concord.png")),false,false);
    }
    if(Shot==23)
    {
        for(FKey K:{EKeys::R,EKeys::Tab,EKeys::SpaceBar})
            for(EInputEvent E:{IE_Pressed,IE_Released})
                PlayerOwner->InputKey(FInputKeyEventArgs(GetWorld()->GetGameViewport()->Viewport,
                    FInputDeviceId::CreateFromInternalId(0),K,E,FPlatformTime::Cycles64()));
    }
    if(Shot==24)
    {
        const auto Readout=Match.preview(WorldIndex,Seed::Chorus);
        if(Hover!=Seed::Chorus || !Readout.legal || Match.power[0]!=3 || Readout.power!=2 ||
           WorldIndex!=1 || !Paused || Match.tick!=0 || Readout.gained!=3 || Readout.displaced!=0)
        {UE_LOG(LogTemp,Error,TEXT("Forecast failed"));}
        else UE_LOG(LogTemp,Display,TEXT("Forecast passed"));
        FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("Saved/Forecast.png")),false,false);
    }
    // Extend coverage after the recorded mix. Keep the original duel unchanged.
    if(Shot==25)
    {
        Played=-1;
        WorldIndex=0;
        Match=Seed::Duel();
        Match.play(0,0,Seed::Fire);
        while(Match.tick<630)Match.step();
        Match.play(0,1,Seed::Rain);
        Focus(2);
    }
    auto Still=[&](const TCHAR* Name)
    {
        FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(
            FPaths::ProjectDir()/TEXT("Saved")/FString(Name))+TEXT(".png"),false,false);
    };
    if(Shot==26)
    {
        if(Match.omen!=Seed::Fire || Match.available(0,Seed::Rain))
        {UE_LOG(LogTemp,Error,TEXT("Spent rain omen failed"));}
        Still(TEXT("SpentRain"));
    }
    if(Shot==27)
    {
        Match=Seed::Duel();
        Match.play(0,0,Seed::Fire);
        while(Match.tick<629)Match.step();
        Paused=false;Bank=0;Speed=3;
    }
    if(Shot==28)
    {
        if(!Paused || !Match.fireThreat() || Match.tick!=630)
        {UE_LOG(LogTemp,Error,TEXT("Automatic fire pause failed"));}
        else UE_LOG(LogTemp,Display,TEXT("Automatic fire pause passed"));
        Speed=1;
        while(Match.tick<708)Match.step();
        if(!Match.town[0].burn || !Match.available(0,Seed::Rain))
        {UE_LOG(LogTemp,Error,TEXT("Wildfire advice failed"));}
        Still(TEXT("Wildfire"));
    }
    if(Shot==29 || Shot==31)
    {
        if(Shot==29)
        {
            Match.play(0,0,Seed::Rain);
            while(Match.tick<2210)Match.step();
        }
        // Find a real worker away from the square on each route.
        auto& Town=Match.town[0];
        Citizen=-1;
        for(int I=0;I<Town.population;++I)
        {
            const auto& P=Town.people[I];
            if((Shot==29 && P.x<-120) || (Shot==31 && P.x>120))
            {Citizen=I;break;}
        }
        if(Citizen<0){UE_LOG(LogTemp,Error,TEXT("No route worker found"));}
        Zoom=3;
    }
    if(Shot==30)Still(TEXT("Grain"));
    if(Shot==32)Still(TEXT("Timber"));
    if(Shot==33){Guide=true;Hover=-1;}
    if(Shot==34)Still(TEXT("Guide"));
    if(Shot==35)Act(Home,-1);
    if(Shot==36)Still(TEXT("Title"));
    auto Click=[&](){Act(Pointed,Pointed==None?Hover:-1);};
    if(Shot==37)Click();
    if(Shot==38){Still(TEXT("Lesson"));Act(None,Seed::Compass);}
    if(Shot==39)
    {
        if(Lesson!=0 || Match.tick!=0 || Match.power[0]!=3)
        {UE_LOG(LogTemp,Error,TEXT("Lesson safety failed"));}
        Click();
    }
    if(Shot==39)Still(TEXT("LessonSpent"));
    if(Shot==40 || Shot==41)Click();
    if(Shot==42)Still(TEXT("LessonSable"));
    if(Shot>=43 && Shot<=46)Click();
    if(Shot==47)Still(TEXT("LessonRain"));
    if(Shot==48)Still(TEXT("LessonSafe"));
    if(Shot==48 || Shot==49)Click();
    if(Shot==50)
    {
        if(Lesson!=9 || Match.tick!=2*Seed::Period || Match.streak[1]!=1 || !FaithView ||
           Match.town[0].burn || Match.power[0]!=3 || WorldIndex!=0)
        {UE_LOG(LogTemp,Error,TEXT("Lesson threat failed"));}
        Still(TEXT("LessonFaith"));
    }
    if(Shot==51 || Shot==53 || Shot==54 || Shot==56)Click();
    if(Shot==52)Still(TEXT("LessonVeil"));
    if(Shot==55)Still(TEXT("LessonSaved"));
    if(Shot==57)
    {
        if(Lesson!=-1 || Paused || Match.tick<3*Seed::Period || !Match.town[0].fire ||
            Match.streak[1] || Match.winner>=0 || Match.town[0].veiled)
        {UE_LOG(LogTemp,Error,TEXT("Lesson failed"));}
        else UE_LOG(LogTemp,Display,TEXT("Lesson passed"));
        Still(TEXT("Duel"));
    }
    if(Shot==58)
    {
        while(Match.winner<0 && Match.tick<Match.cutoff())
        {
            if(Match.tick%Seed::Period==0)
            {
                Match.play(0,0,Seed::Compass);Match.play(0,1,Seed::Chorus);
            }
            Match.step();
        }
        Paused=true;
        if(Match.winner<0){UE_LOG(LogTemp,Error,TEXT("No result after guided match"));}
        else UE_LOG(LogTemp,Display,TEXT("Guided finish %d route %d"),Match.winner,Match.route);
    }
    if(Shot==59)Still(TEXT("Finish"));
    if(Shot==60){Act(Restart,-1);Paused=true;}
    if(Shot==61)
    {
        if(Match.tick!=0 || Match.winner!=-1 || Title || Guide || Lesson>=0)
        {UE_LOG(LogTemp,Error,TEXT("Replay failed"));}
        else UE_LOG(LogTemp,Display,TEXT("Replay passed"));
    }
    if(Shot==62)Act(Home,-1);
    if(Shot==63 || Shot==70 || Shot==75 || Shot==80)Click();
    if(Shot==64)Still(TEXT("Draft"));
    if(Shot==65 || Shot==72 || Shot==77)
    {
        Click();Paused=true;
        if(Voyage.picking || Voyage.kept!=(Shot==65?1:Shot==72?2:3))
        {UE_LOG(LogTemp,Error,TEXT("Draft click failed"));}
    }
    if(Shot==66)Still(TEXT("GiftPreview"));
    if(Shot==67)
    {
        Click();
        if(Played!=Seed::Twins || Match.power[0]!=1 || Match.support(0)!=13)
        {UE_LOG(LogTemp,Error,TEXT("Twin Song click failed"));}
    }
    if(Shot==68)Still(TEXT("TwinSong"));
    if(Shot==69 || Shot==74 || Shot==78 || Shot==79)
    {
        // Use the same legal timed festival plan as the standalone policy tests.
        if(Shot!=79)
        {
            if(Match.town[0].ready())Match.play(0,0,Seed::Fire);
            if(Match.town[1].ready())Match.play(0,1,Seed::Fire);
            Match.play(0,1,Seed::Chorus);
        }
        int Until=Shot==78?Seed::Period*2:Match.cutoff();
        while(Match.winner<0 && Match.tick<Until)
        {
            if(Match.town[0].burn)Match.play(0,0,Seed::Rain);
            if(Match.tick%Seed::Period==245)
            {
                if(Match.ritualRound())Match.play(0,0,Seed::Twins);
                int Target=Match.town[0].population-Match.town[0].followers(0)>=6?0:1;
                if(Match.town[Target].ready())Match.play(0,Target,Seed::Fire);
                Match.play(0,1-Target,Seed::Chorus);
            }
            Match.step();
        }
        FirstView=true;Travel=1;
        if(Shot==78)
        {
            if(HandSize()!=9 || HandCard(8)<Seed::Reprise){UE_LOG(LogTemp,Error,TEXT("Visitor failed"));}
        }
        else if(Match.winner!=0){UE_LOG(LogTemp,Error,TEXT("Run test lost at %d"),Shot);}
        if(Shot==79)Still(TEXT("RunWon"));
    }
    if(Shot==71)Still(TEXT("SecondDraft"));
    if(Shot==73 && !Match.available(0,Seed::Twins)){UE_LOG(LogTemp,Error,TEXT("Lost reward"));}
    if(Shot==76)Still(TEXT("LastDraft"));
    if(Shot==77)Still(TEXT("EightCards"));
    if(Shot==78)Still(TEXT("Visitor"));
    if(Shot==81)
    {
        if(!Voyage.picking || Voyage.kept || Voyage.stage!=0){UE_LOG(LogTemp,Error,TEXT("Run reset failed"));}
        Act(PickA,-1);Paused=true;
        while(Match.winner<0 && Match.tick<Match.cutoff())Match.step();
        if(Match.winner!=1){UE_LOG(LogTemp,Error,TEXT("Idle run failed"));}
        Still(TEXT("RunLost"));
    }
    if(Shot==82)
    {
        Act(Restart,-1);
        if(!Voyage.picking || Voyage.kept || Voyage.stage!=0){UE_LOG(LogTemp,Error,TEXT("Loss reset failed"));}
        else UE_LOG(LogTemp,Display,TEXT("Starfall run passed"));
        Act(Home,-1);
    }
    if(Shot==83)
    {
        Act(StartRun,-1);Act(PickA,-1);Paused=true;
        Give(Seed::Rain);
    }
    if(Shot==84)Still(TEXT("PairReady"));
    if(Shot==85)
    {
        Click();
        if(Match.bonds!=1 || Match.power[0]!=2 || Played!=Seed::Orchard)
        {UE_LOG(LogTemp,Error,TEXT("Pair click failed"));}
    }
    if(Shot==86)Still(TEXT("PipPower"));
    if(Shot==87)Click();
    if(Shot==88)
    {
        if(Citizen!=Seed::Briar || Zoom!=3 || WorldIndex)
        {UE_LOG(LogTemp,Error,TEXT("Follow founder failed"));}
        Still(TEXT("Pip"));
    }
    if(Shot==91){Hide=true;Still(TEXT("StarWings"));}
    if(Shot==89 || Shot==92 || Shot==94)
    {
        int Id=Shot==89?0:(Shot-90)/2;
        Act(Home,-1);Act(StartRun,-1);Act(Action(int(PickA)+Id),-1);Paused=true;
        for(int N=0;N<3;++N)
        {
            while(Match.winner<0 && (Match.tick<N*Seed::Period*3 || Match.rest() ||
                (Id==Seed::Aster && Match.town[0].timber<2)))Match.step();
            if(!Give(Seed::Partner[Id]) || !Give(Seed::Signature[Id]))
            {UE_LOG(LogTemp,Error,TEXT("Founder pair failed %d at %d"),Id,N);}
        }
        if(Match.bonds!=3 || Match.growth()!=2)
        {UE_LOG(LogTemp,Error,TEXT("Growth failed %d"),Id);}
        Act(Founder,-1);
    }
    if(Shot==90)Still(TEXT("PipBloom"));
    if(Shot==93)Still(TEXT("JunBloom"));
    if(Shot==95)
    {
        Still(TEXT("MiriBloom"));
        UE_LOG(LogTemp,Display,TEXT("Founder sequence passed"));
    }
    if(Shot==96 || Shot==100 || Shot==104)
    {
        int Index=(Shot-96)/4;
        Act(Home,-1);Act(StartRun,-1);
        const uint32 Seeds[]={63,60,66};
        Voyage.begin(Seeds[Index]);Act(PickB,-1);Paused=true;
        while(Match.tick<Seed::Period+60)Match.step();
        if(Match.mask!=Index || Match.countdown()!=180)
        {UE_LOG(LogTemp,Error,TEXT("Mask warning failed %d"),Index);}
    }
    if(Shot==97)Still(TEXT("SunMoth"));
    if(Shot==101)Still(TEXT("BirdSong"));
    if(Shot==105)Still(TEXT("StarOwl"));
    if(Shot==98 || Shot==102 || Shot==106)
    {
        if(Shot==106)
        {
            Click();
            if(WorldIndex!=1){UE_LOG(LogTemp,Error,TEXT("Switch response failed"));}
        }
        else Click();
    }
    if(Shot==107)Click();
    if(Shot==99 || Shot==103 || Shot==108)
    {
        int Index=(Shot-99)/4;
        if(Played!=Seed::Reply[Index] || Match.power[0]!=2)
        {UE_LOG(LogTemp,Error,TEXT("Reply input failed %d"),Index);}
        while(Match.countdown())Match.step();
        FirstView=true;Travel=1; // Skip only the artificial jump of nine simulated seconds.
        if(Match.rituals!=1 || Match.power[1]!=1 || (Index==0 && Match.harvest) ||
           (Index==1 && Match.converts>4) || (Index==2 && Match.insight!=Match.owlIdeas()))
        {UE_LOG(LogTemp,Error,TEXT("Mask resolution failed %d"),Index);}
        if(Shot==99)Still(TEXT("FoodSafe"));
        if(Shot==103)Still(TEXT("SongShield"));
        if(Shot==108){Still(TEXT("OwlReply"));UE_LOG(LogTemp,Display,TEXT("Three masks passed"));}
    }
    if(Shot==109)
    {
        Act(Home,-1);CheckJournal=true;Act(StartRun,-1);Act(PickA,-1);Paused=true;
        Give(Seed::Rain);Give(Seed::Orchard);
        while(Match.tick<Seed::Period+60)Match.step();
        Act(Switch,-1);Give(Seed::Chorus);Act(Home,-1);
        Logbook={};Bookmark={};ReadRun();
        if(!Bookmark.valid() || SaveFailed){UE_LOG(LogTemp,Error,TEXT("Journal reload failed"));}
    }
    if(Shot==110)Still(TEXT("ContinueRun"));
    if(Shot==111)
    {
        Click();
        if(Title || !Paused || WorldIndex!=1 || Match.bonds!=1 || Match.tick!=Seed::Period+60 ||
            Match.countdown()!=180 || Match.power[0]!=2 || Match.available(0,Seed::Chorus) ||
            LastPlays[Seed::Chorus].world!=1 || LastPlays[Seed::Rain].legal)
        {UE_LOG(LogTemp,Error,TEXT("Journal resume failed"));}
    }
    if(Shot==112)Still(TEXT("Resumed"));
    if(Shot==113)
    {
        while(Match.winner<0 && Match.tick<Match.cutoff())Match.step();
        SaveRun();ReadRun();
        if(Match.winner!=1 || Bookmark.valid() || SaveFailed){UE_LOG(LogTemp,Error,TEXT("Journal end failed"));}
        else UE_LOG(LogTemp,Display,TEXT("Local run replay passed"));
    }
    if(Shot==114)
    {
        Act(Home,-1);CheckJournal=false;Act(StartRun,-1);Act(PickA,-1);
        while(Match.tick<2*Seed::Period-1)Match.step();
        Paused=true;
    }
    if(Shot==115){Click();Act(Faster,-1);Act(StopTime,-1);}
    if(Shot==116)
    {
        if(!PauseEachRound || !Paused || Match.tick!=2*Seed::Period || Match.power[0]!=3 || Match.countdown()!=0)
        {UE_LOG(LogTemp,Error,TEXT("Round stop failed"));}
        Still(TEXT("TurnMode"));
    }
    if(Shot==117)
    {
        Act(None,Seed::Rain);Act(None,Seed::Orchard);Act(Switch,-1);Act(None,Seed::Chorus);Act(Switch,-1);
        if(Match.bonds!=1 || Match.power[0]!=1 || Match.tick!=2*Seed::Period || !Paused)
        {UE_LOG(LogTemp,Error,TEXT("Paused play failed"));}
        Act(RoundBreak,-1);Act(StopTime,-1);
    }
    if(Shot==118)
    {
        if(PauseEachRound || Paused || Match.tick<=2*Seed::Period){UE_LOG(LogTemp,Error,TEXT("Round resume failed"));}
        else UE_LOG(LogTemp,Display,TEXT("Turn mode passed"));
    }
    if(Shot==119){Act(Help,-1);}
    if(Shot==120)
    {
        Click();
        if(!FinePicture || !Guide){UE_LOG(LogTemp,Error,TEXT("Picture control failed"));}
        Still(TEXT("PictureMode"));
    }
    if(Shot==121)
    {
        Act(Picture,-1);Act(Back,-1);
        if(FinePicture || Guide){UE_LOG(LogTemp,Error,TEXT("Native return failed"));}
        else UE_LOG(LogTemp,Display,TEXT("Picture mode passed"));
    }
    if(Shot==122)
    {
        Act(Home,-1);Act(StartRun,-1);Act(PickA,-1);Paused=true;
        Match.town[0].food=30;Match.town[0].ideas=87;
        Act(None,Seed::Rain);
    }
    if(Shot==123)Still(TEXT("FoodPreview"));
    if(Shot==124)
    {
        Act(None,Seed::Orchard);
        const auto& Fruit=LastPlays[Seed::Orchard];
        if(!Fruit.legal || Fruit.food!=4 || Fruit.myIdeas!=20 || Fruit.myStars!=1 || !Fruit.combo ||
           Fruit.initialPower!=2 || Fruit.power!=2){UE_LOG(LogTemp,Error,TEXT("Surplus display failed"));}
        Still(TEXT("SunfruitPaid"));
    }
    if(Shot==125)
    {
        Act(Switch,-1);Act(None,Seed::Chorus);Act(Switch,-1);
        if(LastPlays[Seed::Chorus].world!=1 || LastPlays[Seed::Rain].food!=6 ||
           LastPlays[Seed::Orchard].initialFood!=36){UE_LOG(LogTemp,Error,TEXT("Card history failed"));}
        else UE_LOG(LogTemp,Display,TEXT("Card history passed"));
    }
    if(Shot==124 && Hover!=Seed::Orchard){UE_LOG(LogTemp,Error,TEXT("Sunfruit review failed"));}
    if(Shot==126){Still(TEXT("FaithPaid"));}
    if(Shot==127)Still(TEXT("RainHistory"));
    if(Shot==128 && Hover!=Seed::Rain){UE_LOG(LogTemp,Error,TEXT("Rain review failed"));}
    if(Shot==128)
    {
        Act(Home,-1);Act(StartRun,-1);Act(PickA,-1);Paused=true;Hide=true;
        Match.town[0].food=30;Match.town[0].ideas=87;Match.town[0].timber=4;
        Match.town[0].wet=0;
    }
    if(Shot==129)Act(None,Seed::Rain);
    if(Shot==130)Still(TEXT("RainGarden"));
    if(Shot==131)Act(None,Seed::Orchard);
    if(Shot==132)Still(TEXT("SunOrchard"));
    if(Shot==133)Still(TEXT("VillageStar"));
    if(Shot==134)
    {
        Hide=false;Still(TEXT("SkyScore"));
        if(!Paused || Match.tick || Match.stars(0)!=1 || Reactions.side[0].overflow!=10)
            {UE_LOG(LogTemp,Error,TEXT("Paused reaction failed"));}
    }
    if(Shot==135)
    {
        Hide=true;const auto Before=Match;Match.step();
        Reactions.observe(Before,Match,ViewTime);
    }
    if(Shot==136)Still(TEXT("RaisingHome"));
    if(Shot==137)Still(TEXT("NewHome"));
    if(Shot==138)Act(Switch,-1);
    if(Shot==139)Act(None,Seed::Chorus);
    if(Shot==140)
    {
        Still(TEXT("NewFollowers"));
        int Joined=0;
        for(auto& Person:Reactions.side[1].people)if(Person.side==0)++Joined;
        if(Match.town[0].houses!=3 || Joined!=LastPlays[Seed::Chorus].gained || !Joined)
        {UE_LOG(LogTemp,Error,TEXT("World reactions failed"));}
        else UE_LOG(LogTemp,Display,TEXT("World reactions passed"));
    }
    if(Shot==141){Act(Switch,-1);Focus(1);}
    if(Shot>=142)
    {
        if(FrameTimes.Num())
        {
            FrameTimes.Sort();
            UE_LOG(LogTemp,Display,TEXT("Toy frame samples=%d median=%.2fms p95=%.2fms"),FrameTimes.Num(),FrameTimes[FrameTimes.Num()/2],FrameTimes[FrameTimes.Num()*95/100]);
            FrameTimes.Reset();
        }
        UKismetSystemLibrary::QuitGame(this,PlayerOwner,EQuitPreference::Quit,false);return;}
    if(Shot%2==1 && Shot<9)
        FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("Saved")/FString(Shots[Shot/2]))+TEXT(".png"),false,false);
    if(Shot==2)
    {
        // Exercise the same player input path as a physical keyboard.
        for(FKey K:{EKeys::One,EKeys::B})
            for(EInputEvent E:{IE_Pressed,IE_Released})
                PlayerOwner->InputKey(FInputKeyEventArgs(GetWorld()->GetGameViewport()->Viewport,
                    FInputDeviceId::CreateFromInternalId(0),K,E,FPlatformTime::Cycles64()));
    }
    if(Shot==3)
    {
        if(!Match.town[0].fire || Zoom!=3) {UE_LOG(LogTemp,Error,TEXT("Toy input smoke failed"));}
        else UE_LOG(LogTemp,Display,TEXT("Toy input smoke passed: fire and street camera"));
    }
    if(Shot==4)Focus(1);
    if(Shot==6)Focus(0);
    if(Shot==8)
    {
        Focus(2);
        while(Match.tick<720 && Match.winner<0)Match.step();
        if(Match.town[0].burn)
        {
            for(EInputEvent E:{IE_Pressed,IE_Released})
                PlayerOwner->InputKey(FInputKeyEventArgs(GetWorld()->GetGameViewport()->Viewport,
                    FInputDeviceId::CreateFromInternalId(0),EKeys::Two,E,FPlatformTime::Cycles64()));
        }
    }
    if(Shot==9)
    {
        if(!Match.town[0].fire || Match.town[0].burn || !(Match.used[0]&(1<<Seed::Rain))) {UE_LOG(LogTemp,Error,TEXT("Rain rescue failed"));}
        else UE_LOG(LogTemp,Display,TEXT("Rain rescue passed"));
        while(Match.tick<2210 && Match.winner<0)
        {
            if(Match.tick%600==0){Match.play(0,0,Seed::Compass);Match.play(0,1,Seed::Chorus);}
            Match.step();
        }
    }
    if(Shot==10)
        FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("Saved/City.png")),false,false);
    if(Shot==11){Citizen=0;Zoom=3;}
    if(Shot==12)
        FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("Saved/Citizen.png")),false,false);
    if(Shot==13){Focus(2);WorldIndex=1;}
    if(Shot==14)
        FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("Saved/Sable.png")),false,false);
    if(Shot==15){Paused=true;WorldIndex=0;}
    if(Shot==16)
        FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("Saved/Oracle.png")),false,false);
    if(Shot==17)
    {
        for(EInputEvent E:{IE_Pressed,IE_Released})
            PlayerOwner->InputKey(FInputKeyEventArgs(GetWorld()->GetGameViewport()->Viewport,
                FInputDeviceId::CreateFromInternalId(0),EKeys::Five,E,FPlatformTime::Cycles64()));
        Paused=false;
    }
    if(Shot==18)
    {
        if(!Match.town[0].veiled || Match.power[0]!=2 || Match.legal(0,0,Seed::Chorus))
        {UE_LOG(LogTemp,Error,TEXT("Veil smoke failed"));}
        else UE_LOG(LogTemp,Display,TEXT("Moon Veil passed"));
        FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("Saved/Veil.png")),false,false);
    }
    ++Shot;
}
void AMakerHUD::Tick(float Dt)
{
    Super::Tick(Dt);
    if(!Camera)return;
    ViewTime+=FMath::Min(Dt,.1f);
    int BeforeStars[2]={Match.stars(0),Match.stars(1)};
    Controls(Dt);
    UpdateMusic();
    for(int C=0;C<Seed::Count;++C)
        CardLift[C]=FMath::Lerp(CardLift[C],Hover==C?1.f:0.f,1.f-FMath::Exp(-15.f*Dt));
    if(Capture){if(ViewTime>4)FrameTimes.Add(Dt*1000);Showcase();}
    if(Title)
    {
        Time=ViewTime*.33;
        RenderScene();
        return;
    }
    if(Match.winner>=0)Hide=false;
    // Let the little people respond to the first gift. Stop well before danger.
    bool DemoMotion=(Lesson==1 || Lesson==2 || Lesson==3 || Lesson==4) && Match.tick<140;
    if((!Paused || DemoMotion) && !Guide && Match.winner<0)
    {
        Bank+=FMath::Min(.25f,Dt)*Speed;
        while(Bank>=.05 && Match.winner<0)
        {
            const auto Previous=Match;
            Match.step();Bank-=.05;
            bool Gift=Match.lastTime==Match.tick;
            Reactions.observe(Previous,Match,ViewTime,Gift?Match.lastCard:-1,Gift?Match.lastWorld:-1);
            if(Voyage.active() && (Match.tick%100==0 || Match.winner>=0))SaveRun();
            if(Match.tick%Seed::Period==0)
            {
                if(Match.streak[1]==1 && WarningTurn!=Match.tick)
                {
                    Chime(6);WarningTurn=Match.tick;FaithView=true;
                }
                else if(!Match.countdown())Chime(4);
            }
            if(Match.lastTime==Match.tick && Match.lastMaker==1) Chime(5);
            if(Match.tick==Match.ritualTime)Chime((Match.insight || Match.converts)?5:7);
            if(Match.countdown()==Seed::Warning)
            {
                Chime(11+Match.mask);
                if(Speed==3 && !Match.rituals){Paused=true;Hide=false;Bank=0;break;}
            }
            if(PauseEachRound && Match.longGame && Lesson<0 && Match.winner<0 && Match.tick%Seed::Period==0)
            {
                Paused=true;Hide=false;Bank=0;break;
            }
            if(Match.omenAt==Match.tick+60)
            {
                Chime(6);
                // A three-second warning is easy to miss at triple speed.
                if(Match.fireThreat() && Lesson<0)
                {
                    Paused=true;Hide=false;Bank=0;
                    break;
                }
            }
        }
    }
    if(Match.longGame && !Voyage.picking && Match.winner<0 &&
       (Match.stars(0)>BeforeStars[0] || Match.stars(1)>BeforeStars[1]))
    {
        StarMessage=Match.stars(0)>BeforeStars[0]?
            (Match.stars(1)>BeforeStars[1]?TEXT("Both earned a star"):TEXT("You earned a star!")):TEXT("Vesper earned a star");
        StarUntil=ViewTime+3.;
        if(Match.stars(0)>BeforeStars[0])Chime(2);
    }
    bool ActiveEffects=ViewTime<Reactions.until;
    if(!ActiveEffects && !FinishingEffect && (Paused || Guide || Match.winner>=0) && Time==Match.tick*.05+Bank && Citizen<0 && ViewTime>BloomUntil+.2 && LastZoom==Zoom && LastWorld==WorldIndex)
    {
        UpdateView();
        return;
    }
    FinishingEffect=ActiveEffects;
    Time=Match.tick*.05+Bank;
    RenderScene();
}
// Cache the enamel and brass surfaces at design resolution. Only the text
// is rasterized at viewport size, so lettering stays sharp during scaling.
UTexture2D* AMakerHUD::Frame(int W,int H,int Kind)
{
    int32 Id=(Kind<<24)|(W<<12)|H;
    if(auto* Found=Frames.Find(Id))return Found->Get();
    TArray<FColor> Pixels;
    Pixels.Reserve(W*H);
    const double Radius=FMath::Min(20.,H*.45);
    for(int Y=0;Y<H;++Y)
        for(int X=0;X<W;++X)
        {
            double DX=FMath::Max(0.,Radius-FMath::Min(X,W-1-X));
            double DY=FMath::Max(0.,Radius-FMath::Min(Y,H-1-Y));
            double Edge=Radius-sqrt(DX*DX+DY*DY);
            double V=double(Y)/H,U=double(X)/W;
            FLinearColor C=FMath::Lerp(Dye(Kind==1?0xffe7a1:Kind==2?0x266866:0x25334e),
                Dye(Kind==1?0xd6893b:Kind==2?0x123342:0x0b1126),float(V));
            C*=float(.89+.11*sin(PI*U)+.055*cos(PI*V*2));
            if(Edge<1.4)C=Dye(Kind==2?Teal:Kind==1?0xffefbd:0xb49766)*float(.55+.5*(1-V));
            else if(Edge<2.5)C*=.45f;
            else if(Edge<4 && Kind==1)C*=1.28f;
            C.A=float(FMath::Clamp(Edge+.5,0.,1.)*(Kind==0?.97:1.));
            Pixels.Add(C.ToFColor(true));
        }
    UTexture2D* Tex=UTexture2D::CreateTransient(W,H,PF_B8G8R8A8,NAME_None,
        TConstArrayView64<uint8>(reinterpret_cast<const uint8*>(Pixels.GetData()),Pixels.Num()*sizeof(FColor)));
    Tex->SRGB=true;
    Tex->AddressX=Tex->AddressY=TA_Clamp;
    Tex->UpdateResource();
    Frames.Add(Id,Tex);
    return Tex;
}

void AMakerHUD::DrawHUD()
{
    Super::DrawHUD();
    Hover=-1;Marker=-1;Pointed=None;
    if(!Canvas)return;
    if(Art.IsValidIndex(Seed::Count+1) && Art[Seed::Count+1] && Eye.Size()>900)
    {
        auto Flare=[&](FVector At,double Size,uint32 C,float Alpha)
        {
            FVector P=Project(At);
            if(P.Z<=0)return;
            float R=float(Size*Canvas->SizeX/FVector::Dist(Eye,At));
            DrawTexture(Art[Seed::Count+1],float(P.X)-R,float(P.Y)-R,2*R,2*R,0,0,1,1,Dye(C)*Alpha,BLEND_Additive);
        };
        if(Zoom==0 || Zoom==1)
        {
            Flare(FVector::ZeroVector,1740,0xff792b,.38f);
            Flare(Ring(950,Time*2*PI/30.),420,Gold,.58f);
            for(int W=0;W<2;++W)if(Match.town[W].fire)
                Flare(Centers[W]+FVector(0,0,477),226,0xff8632,.38f);
        }
    }
    if(Hide)return;
    float S=FMath::Min(Canvas->SizeX/1440.f,Canvas->SizeY/900.f);
    float X=Canvas->SizeX*.5f,Y=Canvas->SizeY;
    float MX=-1,MY=-1;PlayerOwner->GetMousePosition(MX,MY);
    // Hit-test the actual rendered targets before the recorded lesson clicks.
    bool AimTest=Capture && Shot>=37 && (ViewTime>ShotTime()-.45 || Shot==67 || Shot==85);
    if(Capture){MX=-1;MY=-1;}
    if(AimTest)
    {
        switch(Shot)
        {
        case 63:MX=X-351*S;MY=Y*.5f+210*S;break;
        case 65:case 72:case 77:MX=X+(Shot==65?0:Shot==72?-349:349)*S;MY=Y*.5f;break;
        case 98:case 102:case 107:MX=X+(Shot==98?-1.5f:Shot==102?1.5f:.5f)*137*S;MY=Y-96*S;break;
        case 120:MX=X+325*S;MY=Y*.5f-250*S;break;
        case 115:MX=2*X-218*S;MY=Y-390*S;break;
        case 111:MX=X-351*S;MY=Y*.5f+201*S;break;
        case 106:MX=X;MY=175*S;break;
        case 87:MX=112*S;MY=Y-532*S;break;
        case 84:case 85:case 66:case 67:MX=X+342*S;MY=Y-96*S;break;
        case 70:case 75:case 80:MX=X-206*S;MY=Y*.5f+142*S;break;
        case 37:MX=X-351*S;MY=Y*.5f+67*S;break;
        case 40:MX=144*S;MY=Y-68*S;break;
        case 41:case 44:MX=305*S;MY=52*S;break;
        case 51:case 53:MX=X+(Shot==51?-2:2)*137*S;MY=Y-96*S;break;
        case 45:case 49:case 54:case 56:MX=X*2-180*S;MY=Y-130*S;break;
        case 39:case 43:case 46:case 48:
            MX=X+(Shot==39?-2:Shot==43?1:Shot==46?0:-1)*137*S;MY=Y-96*S;break;
        default:break;
        }
    }
    auto Text=[&](FString Str,float L,float T,float Size,uint32 C=Milk,bool Center=false)
    {
        auto Font=FCoreStyle::GetDefaultFontStyle(Size>=21?TEXT("Bold"):TEXT("Regular"),FMath::Max(9.f,FMath::RoundToFloat(Size*S*.60f)));
        FCanvasTextItem Label(FVector2D(FMath::RoundToFloat(L),FMath::RoundToFloat(T+Size*S*.52f)),FText::FromString(Str),Font,Dye(C));
        Label.Font=GEngine->GetLargeFont();
        Label.bCentreX=Center;Label.bCentreY=true;
        Canvas->DrawItem(Label);
    };
    auto Panel=[&](float L,float T,float W,float H,int Variant=0)
    {
        UTexture2D* Face=Frame(int(W),int(H),Variant);
        DrawTexture(Face,L+1*S,T+4*S,W*S,H*S,0,0,1,1,Dye(0x010308,.43f));
        DrawTexture(Face,L,T,W*S,H*S,0,0,1,1);
    };
    auto Button=[&](Action Id,FString Name,float L,float T,float W,float H,bool Active=false)
    {
        bool Over=MX>=L && MX<L+W*S && MY>=T && MY<T+H*S;
        if(Over)Pointed=Id;
        Panel(L,T,W,H,Over?2:Active?1:0);
        Text(Name,L+W*.5f*S,T+(H-20)*.5f*S,20,Over?Milk:Active?Ink:0xffdea1,true);
    };
    constexpr uint32 Mist=0xc6d7ef;
    auto Jewel=[&](float CX,float CY,float R,uint32 Tint)
    {
        for(int J=-int(R);J<=int(R);++J)
        {
            float Half=(R-float(FMath::Abs(J)))*.82f+.5f;
            DrawRect(Dye(Tint)*(J<0?1.1f:.76f),CX-Half*S,CY+J*S,2*Half*S,S+.25f);
        }
    };
    // Repeat the same silhouettes in the hand, in flight and at the counters.
    enum class Token { Power, Food, Wood, Idea, Faith, Rival };
    auto ColorOf=[](Token Kind)->uint32
    {
        switch(Kind)
        {
        case Token::Food:return 0xb9ed76;
        case Token::Wood:return 0xffac70;
        case Token::Idea:return 0x74deff;
        case Token::Faith:return 0xe1b4ff;
        case Token::Rival:return Rose;
        default:return Gold;
        }
    };
    auto Icon=[&](Token Kind,float CX,float CY,float Size)
    {
        uint32 Tint=ColorOf(Kind);
        float K=S*Size;
        auto Stroke=[&](float A,float B,float C,float D,float Width)
        {DrawLine(CX+A*K,CY+B*K,CX+C*K,CY+D*K,Dye(Tint),Width*K);};
        switch(Kind)
        {
        case Token::Food:
            Stroke(-4,8,3,-8,1.8f);
            for(int J=0;J<3;++J)
            {
                Stroke(-3+2*J,5-5*J,-7+2*J,1-5*J,3.1f);
                Stroke(-2+2*J,6-5*J,4+2*J,5-5*J,3.1f);
            }
            break;
        case Token::Wood:
            Stroke(-8,1,5,-6,5);Stroke(-5,7,8,0,5);break;
        case Token::Idea:case Token::Rival:
            Jewel(CX,CY,6*Size,Tint);
            Stroke(-10,0,10,0,2);Stroke(0,-10,0,10,2);break;
        case Token::Faith:
            Jewel(CX,CY-4*K,4*Size,Tint);
            Stroke(-7,7,-3,2,3);Stroke(-3,2,3,2,3);Stroke(3,2,7,7,3);break;
        default:Jewel(CX,CY,10*Size,Tint);break;
        }
    };
    if(Title)
    {
        float Mid=X-351*S,T=Y*.5f;
        for(int I=0;I<72;++I)
            DrawRect(Dye(0x050d24,.78f*(1-I/72.f)),I*X/56,0,X/56+1,Y);
        for(int I:{-1,1})
        {
            DrawRect(Dye(Gold,.7f),Mid+(I<0?-149:26)*S,T-196*S,123*S,1.5*S);
            Jewel(Mid+I*159*S,T-195*S,4,Gold);
        }
        Jewel(Mid,T-195*S,15,Gold);
        Text(TEXT("TOY WEAPONS"),Mid,T-154*S,73,Milk,true);
        Text(TEXT("T H E    L A S T    S E E D"),Mid,T-61*S,23,Gold,true);
        Button(Learn,TEXT("Learn as you play"),Mid-168*S,T+35*S,336,64,!Bookmark.valid());
        Button(Start,TEXT("Single duel     9m 30s"),Mid-168*S,T+110*S,336,55);
        if(Bookmark.valid())
        {
            Button(ContinueRun,TEXT("Continue"),Mid-168*S,T+176*S,195,55,true);
            Button(StartRun,TEXT("New run"),Mid+37*S,T+176*S,131,55);
            Text(FString::Printf(TEXT("%s     /     %s     /     Duel %d"),Makers[Bookmark.slots[0]],Resident(Bookmark.slots[0],0),int(Bookmark.kept)),Mid,T+238*S,19,Teal,true);
        }
        else
        {
            Button(StartRun,TEXT("Starfall Run     3 duels"),Mid-168*S,T+176*S,336,55);
            Text(SaveFailed?TEXT("Could not open saved run"):TEXT("Choose a Maker. Collect cards."),Mid,T+238*S,19,Gold,true);
        }
        Button(Quick,TEXT("Quick duel     up to 5m"),Mid-168*S,T+276*S,336,48);
        Button(Audio,Muted?TEXT("Sound off"):TEXT("Sound on"),Mid-168*S,T+338*S,161,46);
        Button(ExitGame,TEXT("Quit"),Mid+7*S,T+338*S,161,46);
        return;
    }
    auto Seal=[&](int Id,float CX,float CY,float Radius)
    {
        UTexture2D* Icon=Art[Seed::Count+6+Id];
        if(Icon)DrawTexture(Icon,CX-Radius*S,CY-Radius*S,2*Radius*S,2*Radius*S,0,0,1,1);
    };
    if(SaveFailed && Voyage.active())
    {
        Panel(X-222*S,3*S,444,36);
        Text(TEXT("Save failed. Check free space."),X,10*S,19,Rose,true);
    }
    if(Voyage.picking)
    {
        DrawRect(Dye(0x040820,.76f),0,0,2*X,Y);
        int Stop=Voyage.stage;
        float Top=Y*.5f-385*S;
        int MaskId=Voyage.masks[Stop];
        Text(FString::Printf(TEXT("STARFALL     /     DUEL %d OF 3"),Stop+1),X-501*S,Top+5*S,20,Gold);
        Text(Stop?TEXT("Choose a card to keep"):TEXT("Choose your Maker"),X-502*S,Top+38*S,39,Milk);
        Text(FString::Printf(TEXT("%s    /    %s"),Skies[Voyage.sky[Stop]],SkyRules[Voyage.sky[Stop]]),X-500*S,Top+102*S,19,Teal);
        Panel(X+42*S,Top+5*S,462,121);
        Seal(MaskId,X+104*S,Top+65*S,55);
        Text(FString::Printf(TEXT("Vesper   /   %s"),Masks[MaskId]),X+173*S,Top+17*S,24,MaskInks[MaskId]);
        Text(MaskPlans[MaskId],X+173*S,Top+55*S,18,Milk);
        Text(Answers[MaskId],X+173*S,Top+85*S,18,Teal);
        for(int J=0;J<3;++J)
        {
            int C=Voyage.offers[Stop][J];
            float Mid=X+(J-1)*349*S;
            bool Over=FMath::Abs(MX-Mid)<157*S && MY>=Top+154*S && MY<=Top+629*S;
            Action Pick=Action(int(PickA)+J);
            if(Over)Pointed=Pick;
            float T=Top+(Over?146:154)*S;
            Panel(Mid-157*S,T,314,474,Over?2:0);
            DrawTexture(Art[Stop?C:Seed::Count+3+J],Mid-110*S,T+20*S,220*S,286*S,0,0,1,1);
            if(!Stop)
            {
                DrawTexture(Art[C],Mid-99*S,T+31*S,38*S,38*S,.19f,.12f,.62f,.48f);
                Text(Makers[J],Mid,T+228*S,31,Milk,true);
                Text(Titles[J],Mid,T+266*S,18,Gold,true);
                Text(Signatures[J],Mid,T+310*S,19,Milk,true);
                Text(Blessings[J],Mid,T+338*S,18,Teal,true);
                Text(FString::Printf(TEXT("%s    /    %s"),Resident(J,0),Talents[J]),Mid,T+368*S,17,FounderColors[J],true);
            }
            else
            {
                Text(FString::FromInt(Seed::Cost[C]),Mid-80*S,T+37*S,28,Milk,true);
                Text(Cards[C],Mid,T+228*S,28,Milk,true);
                Text(FString::Printf(TEXT("%d POWER"),Seed::Cost[C]),Mid,T+266*S,17,Hue[C],true);
                Text(Offers[C-Seed::BaseCards][0],Mid,T+324*S,21,Milk,true);
                Text(Offers[C-Seed::BaseCards][1],Mid,T+358*S,19,Hue[C],true);
                if(J==0)Text(FString::Printf(TEXT("%s only"),Makers[Voyage.patron]),Mid,T+383*S,16,Gold,true);
            }
            Button(Pick,FString::Printf(TEXT("%d     Choose"),J+1),Mid-110*S,T+405*S,220,49,Over);
        }
        FString Kept=Bookmark.valid()?TEXT("Choosing a Maker replaces your saved run."):TEXT("Win 3 duels. Lose once and start over.");
        if(Stop>0)
        {
            Kept=FString::Printf(TEXT("Vesper starts with %d ideas     /     Kept"),Stop*15);
            for(int I=0;I<Voyage.kept;++I)Kept+=FString(TEXT("    "))+Cards[Voyage.choices[I]];
        }
        Text(Kept,X,Top+658*S,20,Milk,true);
        Button(Home,TEXT("Main menu"),X-94*S,Top+717*S,188,47);
        return;
    }
    if(Guide)
    {
        DrawRect(Dye(0x030921,.74f),0,0,2*X,Y);
        float Top=Y*.5f-300*S;
        Panel(X-441*S,Top,882,600);
        Button(Picture,FinePicture?TEXT("Picture   Fine"):TEXT("Picture   Native"),X+236*S,Top+28*S,181,45,FinePicture);
        Text(KeysPage?TEXT("Shortcuts"):Match.longGame?TEXT("Most stars wins"):TEXT("Choose either path"),X,Top+29*S,36,Gold,true);
        if(!KeysPage)
        {
        auto Page=[&](int Side,FString Title,FString A,FString B,FString C)
        {
            float Mid=X+Side*205*S;
            Panel(Mid-193*S,Top+128*S,386,146,2);
            Text(Title,Mid,Top+141*S,24,Gold,true);
            Text(A,Mid,Top+179*S,20,Milk,true);
            Text(B,Mid,Top+209*S,20,Milk,true);
            Text(C,Mid,Top+237*S,19,Milk,true);
        };
        if(Match.longGame)
        {
            Page(-1,TEXT("100 ideas = 1 star"),TEXT("Every 100 ideas counts."),TEXT("Give Luma the Star Compass."),TEXT("Your people also invent."));
            Page(1,TEXT("Two rounds = 1 star"),TEXT("Win 70% of all people."),TEXT("Include 4 people on Sable."),TEXT("Hold for two round endings."));
        }
        else
        {
        Page(-1,TEXT("300 ideas"),TEXT("Help Luma invent."),TEXT("Give the Star Compass."),TEXT("Let people work between gifts."));
        Page(1,TEXT("70% of all people"),TEXT("Gain followers on both worlds."),TEXT("Include four people on Sable."),TEXT("Hold for two round endings."));
        }
        Text(FString::Printf(TEXT("You     %d of %d people     /     %d on Sable     /     %d of 2 rounds"),Match.support(0),Match.total(),Match.town[1].followers(0),Match.streak[0]),X,Top+304*S,23,Teal,true);
        Text(FString::Printf(TEXT("Vesper     %d of %d people     /     %d on Luma     /     %d of 2 rounds"),Match.support(1),Match.total(),Match.town[0].followers(1),Match.streak[1]),X,Top+341*S,21,Rose,true);
        Text(Match.longGame?TEXT("19 rounds. Tied stars earn one extra round."):TEXT("Round ten or tied inventions? Legacy decides."),X,Top+397*S,19,Milk,true);
        Text(TEXT("Final tiebreak    Ideas + 5 per home + 3 per follower"),X,Top+428*S,18,Mist,true);
        if(Voyage.active())Text(FString::Printf(TEXT("%s     /     %s"),Makers[Voyage.patron],Blessings[Voyage.patron]),X,Top+465*S,19,Gold,true);
        }
        else
        {
        Text(TEXT("Teal follows you. Rose follows Vesper."),X,Top+135*S,21,Milk,true);
        Text(TEXT("Gold hoods are undecided."),X,Top+175*S,20,Gold,true);
        Text(TEXT("Each round restores cards and power."),X,Top+233*S,21,Milk,true);
        Text(TEXT("Rain prevents fires. Five homes unlock masonry."),X,Top+278*S,20,Milk,true);
        if(Voyage.active())Text(TEXT("Pair both marked cards in one round. Your friend rests for two."),X,Top+320*S,20,Teal,true);
        Text(TEXT("TAB   Switch worlds        Number   Play a card        SPACE   Pause        F   Speed"),X,Top+382*S,18,Mist,true);
        Text(Voyage.active()?TEXT("Wheel   Zoom       C   Follow       J   Find friend       H   Hide interface"):TEXT("Wheel   Zoom        A / D   Orbit        C   Follow        H   Hide interface"),X,Top+415*S,18,Mist,true);
        Text(TEXT("O   Sky        P   Planet        V   Village        B   Hearth        G   Help"),X,Top+448*S,18,Mist,true);
        }
        Button(Audio,Muted?TEXT("Sound off"):TEXT("Sound on"),X-407*S,Top+513*S,144,53);
        Button(Shortcuts,KeysPage?TEXT("Goals"):TEXT("Shortcuts"),X-251*S,Top+513*S,149,53);
        Button(Home,Voyage.active()?TEXT("Save & leave"):TEXT("Main menu"),X-90*S,Top+513*S,157,53);
        Button(ExitGame,SaveFailed && Voyage.active()?TEXT("Quit unsaved"):TEXT("Quit"),X+79*S,Top+513*S,104,53);
        Button(Back,TEXT("Resume"),X+195*S,Top+513*S,212,53,true);
        return;
    }
    const auto& Town=Match.town[WorldIndex];
    Panel(24*S,22*S,340,131);
    Text(Names[WorldIndex],44*S,35*S,29,WorldIndex?Rose:Teal);
    Text(WorldIndex?TEXT("Vesper's world"):TEXT("Your world"),137*S,41*S,17,Mist);
    if(Lesson<0 || Lesson==2 || Lesson==4)
        Button(Switch,TEXT("Switch"),267*S,34*S,84,35,Lesson>=0);
    Text(FString::Printf(TEXT("%d people     %d homes"),Town.population,Town.houses),45*S,68*S,18);
    Icon(Token::Food,49*S,104*S,1);
    Icon(Token::Wood,189*S,104*S,1);
    Text(FString::Printf(TEXT("Food %d/40"),Town.food),64*S,94*S,19,ColorOf(Token::Food));
    Text(Town.houses>=12?FString::Printf(TEXT("Timber %d"),Town.timber):
        FString::Printf(TEXT("Timber %d/%d"),Town.timber,6+Town.houses),204*S,94*S,19,ColorOf(Token::Wood));
    if((Lesson==1 || Lesson==6) && Citizen<0)
    {
        Panel(24*S,161*S,340,61);
        Text(TEXT("Food feeds your people"),43*S,168*S,18,Milk);
        Text(TEXT("Timber builds homes automatically"),43*S,192*S,17,Gold);
    }
    using Response=Seed::Duel::Response;
    auto Counter=[&](int Card,int Ticks)->const TCHAR*
    {
        bool Rain=Card==Seed::Rain;
        switch(Match.response(Card,Ticks))
        {
        case Response::Shielded:return TEXT("Moon Veil will absorb the Chorus.");
        case Response::Spent:return Rain?TEXT("Rain already spent"):TEXT("Moon Veil already spent");
        case Response::NoPower:return TEXT("No power left");
        case Response::AfterReturn:return TEXT("Rain returns before the deadline");
        default:
            if(Rain)return WorldIndex?TEXT("TAB   Luma     2   Rain"):TEXT("2   Send rain");
            return WorldIndex?TEXT("TAB   Luma     5   Moon Veil"):TEXT("5   Moon Veil blocks conversion");
        }
    };
    Text(Town.burn?FString::Printf(TEXT("Wildfire   /   %ds"),(Town.burn+19)/20):Town.wet?FString::Printf(TEXT("Fire safe for %ds"),(Town.wet+19)/20):Town.ready()?TEXT("Stone homes   /   Fire safe"):TEXT("Dry ground   /   Rain first"),45*S,120*S,18,Town.burn?Rose:Gold);
    Panel(X-194*S,22*S,388,80);
    int Left=30-Match.tick%600/20;
    Text(Match.overtime?FString(TEXT("Tiebreak")):FString::Printf(TEXT("Round %d of %d"),FMath::Min(Match.rounds(),Match.tick/600+1),Match.rounds()),X-92*S,32*S,21,Milk,true);
    Text(Paused?TEXT("Paused"):FString::Printf(TEXT("Refill in %ds"),Left),X+90*S,32*S,20,Gold,true);
    Text(FString::Printf(TEXT("Power  %d/3"),Match.power[0]),X-110*S,64*S,20,Gold,true);
    for(int I=0;I<3;++I)Jewel(X+(I*26-24)*S,74*S,10,I<Match.power[0]?Gold:0x506183);
    Text(TEXT("3 each round"),X+112*S,64*S,17,Mist,true);
    DrawRect(Dye(Teal),X-155*S,96*S,310*S*(Match.tick%600)/600.f,2*S);
    float Right=Canvas->SizeX-364*S;
    Panel(Right,22*S,340,Match.longGame?128:119);
    bool Faith=FaithView;
    Text(Match.longGame?TEXT("Win with more stars"):Faith?TEXT("Reach 70% faith"):TEXT("Race to 300 ideas"),Right+20*S,31*S,23,Gold);
    if(Match.longGame)Text(Faith?TEXT("70% twice + 4 abroad"):TEXT("100 ideas = 1 star"),Right+20*S,57*S,17,Milk);
    if(Lesson<0)Button(Progress,FaithView?TEXT("Ideas"):TEXT("Faith"),Right+239*S,32*S,86,34);
    for(int I=0;I<2;++I)
    {
        float T=((Match.longGame?81:73)+I*30)*S;
        uint32 HueBar=I?Rose:Teal;
        Icon(Faith?Token::Faith:I?Token::Rival:Token::Idea,Right+86*S,T+9*S,.78f);
        if(Match.longGame)
        {
            int ProgressValue=Faith?Match.faithPercent(I):Match.town[I].ideas%100;
            Text(I?TEXT("Vesper"):TEXT("You"),Right+18*S,T,18,Milk);
            Text(Faith?FString::Printf(TEXT("%d%%"),ProgressValue):FString::Printf(TEXT("%d/100"),ProgressValue),Right+135*S,T,18,HueBar,true);
            int Stars=Match.stars(I);
            Text(FString::Printf(TEXT("%d %s"),Stars,Stars==1?TEXT("star"):TEXT("stars")),Right+261*S,T,21,Gold,true);
            DrawRect(Dye(0x46536a),Right+98*S,T+21*S,75*S,3*S);
            DrawRect(Dye(HueBar),Right+98*S,T+21*S,75*S*ProgressValue/100.f,3*S);
            continue;
        }
        float Ratio=Faith?Match.support(I)/float(Match.total()):Match.town[I].ideas/300.f;
        Text(I?TEXT("Vesper"):TEXT("You"),Right+20*S,T,18,Milk);
        DrawRect(Dye(0x46536a),Right+100*S,T+7*S,153*S,6*S);
        DrawRect(Dye(HueBar),Right+100*S,T+7*S,153*S*FMath::Min(1.f,Ratio),6*S);
        if(Faith)DrawRect(Dye(Gold),Right+207*S,T+3*S,2*S,14*S);
        Text(Faith?FString::Printf(TEXT("%d%%"),Match.faithPercent(I)):FString::FromInt(Match.town[I].ideas),Right+289*S,T,20,HueBar,true);
    }
    if(Played>=0 && Match.winner<0 && Lesson>=0 && GiftStep==Lesson)
    {
        float Y0=(Match.streak[1]?254:155)*S;
        Panel(Right,Y0,340,98,2);
        Text(FString::Printf(TEXT("%s on %s"),Cards[Played],(Played==Seed::Twins || Played==Seed::Eclipse)?TEXT("both worlds"):Names[GiftWorld]),Right+17*S,Y0+9*S,20,Milk);
        Text(Outcome,Right+17*S,Y0+38*S,Outcome.Len()>27?18:21,Milk);
        bool Refund=PowerAfter==PowerBefore && Seed::Cost[Played]==1;
        Text(Refund?FString::Printf(TEXT("Spent 1    Pip gave 1 back    %d left"),PowerAfter):
            FString::Printf(TEXT("Power   %d to %d    /    Spent %d"),PowerBefore,PowerAfter,Seed::Cost[Played]),Right+17*S,Y0+68*S,17,Gold);
    }
    int TeachCard=Lesson>=0?LessonCards[Lesson]:-1;
    int Slots=HandSize();
    // Keep the first counter in the player's existing hand. The watch
    // doubles as a world switch, never a hidden card play.
    int ResponseCard=-1;
    const int MaskId=Match.mask;
    const int Remaining=Match.countdown();
    bool Report=Match.tick-Match.ritualTime<110;
    bool Alert=(Remaining || Report) && MaskId!=Seed::NoMask && Match.winner<0 && !Match.town[0].burn;
    if(Alert)
    {
        FString Effect,Hint;
        int Side=MaskId==Seed::Owl;
        bool Safe=false;
        if(Remaining)
        {
            if(MaskId==Seed::Moth)
            {
                Safe=Match.town[0].wet>Remaining;
                Effect=Safe?TEXT("Rain protects your food"):TEXT("Steals up to 8 food");
            }
            else if(MaskId==Seed::Nightingale)
            {
                int AtRisk=Match.risk(0)+Match.risk(1);
                Safe=!AtRisk;
                Side=Match.risk(0)?0:1;
                Effect=Safe?TEXT("No followers at risk"):FString::Printf(TEXT("Can gain %d followers"),AtRisk);
            }
            else
            {
                Safe=!Match.owlIdeas();
                Effect=FString::Printf(TEXT("Vesper gains %d ideas"),Match.owlIdeas());
            }
            int Proposed=Seed::Reply[MaskId];
            if(Safe)Hint=TEXT("Safe for now");
            else if(MaskId==Seed::Nightingale && Match.legal(0,0,Seed::Eclipse))
            {
                Proposed=Seed::Eclipse;Side=WorldIndex;Hint=TEXT("Eclipse protects both worlds");
            }
            else if(Match.legal(0,Side,Proposed))
                Hint=FString::Printf(TEXT("%s on %s"),Cards[Proposed],Names[Side]);
            else if(MaskId==Seed::Nightingale && Match.town[0].veiled)Hint=TEXT("Luma is protected");
            else if(MaskId==Seed::Nightingale && Match.town[1].veiled)Hint=TEXT("Sable is protected");
            else if(!Match.power[0])Hint=TEXT("No power left");
            else if(MaskId==Seed::Owl && Match.town[1].veiled)Hint=TEXT("Sable is shielded");
            else Hint=FString::Printf(TEXT("%s already spent"),Cards[Proposed]);
            if(!Safe && Match.legal(0,Side,Proposed))
            {
                if(Side==WorldIndex)ResponseCard=Proposed;
                else
                {
                    bool Over=FMath::Abs(MX-X)<228*S && MY>112*S && MY<210*S;
                    if(Over)Pointed=Switch;
                    Hint=FString::Printf(TEXT("Click to switch to %s    /    %s"),Names[Side],Cards[Proposed]);
                }
            }
        }
        else
        {
            Safe=!(Match.insight || Match.converts);
            if(MaskId==Seed::Moth)
                Effect=Safe?FString(TEXT("Your food is safe")):FString::Printf(TEXT("Lost %d food"),Match.harvest);
            else if(MaskId==Seed::Nightingale)
                Effect=FString::Printf(TEXT("Vesper gained %d followers"),Match.converts);
            else Effect=FString::Printf(TEXT("Vesper earned %d ideas"),Match.insight);
            Hint=Safe?FString(TEXT("Blocked!")):MaskId==Seed::Moth?FString::Printf(TEXT("Vesper earned %d ideas"),Match.insight):
                FString(TEXT("You can still play this round"));
        }
        Panel(X-228*S,112*S,456,98,Safe?2:0);
        Seal(MaskId,X-176*S,161*S,43);
        Text(Remaining?FString::Printf(TEXT("%s     /     %ds"),Masks[MaskId],(Remaining+19)/20):FString(Masks[MaskId]),X-119*S,120*S,22,MaskInks[MaskId]);
        Text(Effect,X-119*S,148*S,19,Milk);
        Text(Hint,X-119*S,174*S,17,Safe?Milk:Gold);
        if(Remaining)DrawRect(Dye(MaskInks[MaskId]),X-118*S,200*S,315*S*Remaining/Seed::Warning,3*S);
    }
    if(MaskId!=Seed::NoMask && !Alert && Match.winner<0 && Match.nextRitual())
    {
        float T=Y-535*S;
        Panel(2*X-320*S,T,294,64);
        Seal(MaskId,2*X-284*S,T+32*S,28);
        Text(FString::Printf(TEXT("%s    /    Round %d"),Masks[MaskId],Match.nextRitual()),2*X-247*S,T+9*S,18,MaskInks[MaskId]);
        Text(ShortPlans[MaskId],2*X-247*S,T+34*S,16,Milk);
    }
    bool Harvest=Lesson<0 && Zoom==2 && Citizen<0 && (Played==Seed::Rain || Played==Seed::Orchard)
        && (Paused || ViewTime<GiftUntil) && LastPlays[Played].round==Match.tick/Seed::Period;
    if(!Harvest && !Alert && ViewTime<StarUntil && Lesson<0 && Match.omen<0 && !Match.town[0].burn && Match.winner<0)
    {
        Panel(X-166*S,111*S,332,45,1);
        Text(StarMessage,X,121*S,23,Ink,true);
    }
    else if(!Harvest && !Alert && Voyage.active() && Match.omen<0 && !Match.town[0].burn && Match.winner<0)
    {
        Panel(X-166*S,111*S,332,38);
        Text(FString::Printf(TEXT("%s    %d / 3     %s"),Makers[Voyage.patron],Voyage.stage+1,Skies[Voyage.sky[Voyage.stage]]),X,119*S,19,Gold,true);
    }
    for(int Slot=0;Slot<Slots;++Slot)
    {
        int C=HandCard(Slot);
        if(Harvest && Played==C && ViewTime<GiftUntil-2.35 && !Capture)continue;
        float L=X+(Slot-(Slots-1)*.5f)*137*S-65.5f*S;
        if(((!Capture || AimTest) && MX>L && MX<L+131*S && MY>Y-(192+CardLift[C]*130)*S && MY<Y-12*S)
            || (Capture && (((Shot==123 || Shot==124) && C==Seed::Orchard) || ((Shot==128 || (Shot==127 && ViewTime>ShotTime()-.7)) && C==Seed::Rain)))
            || (Capture && (Shot==16 || Shot==17) && C==Seed::Veil)
            || (Capture && Shot>=20 && Shot<=25 && C==Seed::Chorus))Hover=C;
    }
    if(Lesson>=0 && Hover!=TeachCard)Hover=-1;
    // Pair the intervention with its destination. Hide the cue on hover so the
    // larger forecast always owns the space above the cards.
    bool Opening=Match.tick<360 && Match.town[0].ready() && !Match.town[0].fire && !Match.town[0].burn && Match.legal(0,0,Seed::Fire);
    bool Rescue=(Match.town[0].burn || Match.fireThreat()) && Match.available(0,Seed::Rain);
    int Suggested=Rescue?Seed::Rain:Opening?Seed::Fire:-1;
    float Pulse=.5f+.5f*sin(float(ViewTime)*4.f);
    if(Lesson>=0)Suggested=TeachCard;
    bool Prompt=Suggested>=0 && Hover<0 && (!WorldIndex || Lesson>=0);
    if(Prompt && (Lesson<=0 || Lesson==7) && Zoom>=2 && Citizen<0 && Travel>=1)
    {
        FVector Point=Project(Centers[0]+FVector(0,0,Rescue?555:479));
        float L=float(Point.X),T=float(Point.Y)-(30+6*Pulse)*S;
        if(Point.Z>0 && T>205*S && T<Y-310*S && L>370*S && L<2*X-370*S && Art[Suggested])
        {
            if(fabs(MX-L)<28*S && fabs(MY-T)<30*S)Marker=Suggested;
            // A framed detail from the very card the player can use.
            DrawRect(Dye(Ink),L-24*S,T-24*S,48*S,48*S);
            DrawRect(Dye(Gold),L-22*S,T-22*S,44*S,44*S);
            DrawTexture(Art[Suggested],L-20*S,T-20*S,40*S,40*S,.19f,.12f,.62f,.48f);
            for(int Sign:{-1,1})
            {
                DrawLine(L+Sign*9*S,T+27*S,L,T+36*S,Dye(Ink),6*S);
                DrawLine(L+Sign*9*S,T+26*S,L,T+35*S,Dye(Gold),3*S);
            }
        }
    }
    int RaisedSlot=-1;
    for(int Pass=0;Pass<=Slots;++Pass)
    {
        if(Pass==Slots && RaisedSlot<0)break;
        int Slot=Pass==Slots?RaisedSlot:Pass;
        int C=HandCard(Slot);
        if(Pass<Slots && C==Hover){RaisedSlot=Slot;continue;}
        float Lift=CardLift[C],K=S*(.85f+Lift*.56f);
        float Mid=X+(Slot-(Slots-1)*.5f)*137*S;
        float L=Mid-77*K,T=Y-(188+Lift*136)*S;
        bool Ok=Match.legal(0,WorldIndex,C) && (Lesson<0 || TeachCard==C);
        DrawRect(Dye(0x080b16,.68f),L+4*S,T+8*S,154*K,200*K);
        if(C==Match.visitor)
        {
            DrawRect(Dye(Teal),L-2*S,T-2*S,154*K+4*S,200*K+4*S);
            if(Lift<.05f)
            {
                Panel(Mid-69*S,T-37*S,138,32,2);
                Text(TEXT("This round"),Mid,T-31*S,17,Milk,true);
            }
        }
        if(Ok && Match.pairBit(C) && !(Match.pairMask & Match.pairBit(C)) && !Rescue)
        {
            bool Finish=Match.completes(C);
            float Edge=(Finish?3+Pulse:1.5)*S;
            DrawRect(Dye(FounderColors[Match.patron],Finish?.96f:.55f),L-Edge,T-Edge,154*K+2*Edge,200*K+2*Edge);
            if(Finish && Lift<.05f && Hover<0 && !Opening)
            {
                Panel(Mid-65*S,T-38*S,130,31,1);
                Text(FString::Printf(TEXT("%s combo"),Resident(Match.patron,0)),Mid,T-32*S,17,Ink,true);
            }
        }
        if(C==ResponseCard && Ok)
        {
            float Rim=(3+Pulse)*S;
            DrawRect(Dye(MaskInks[MaskId]),L-Rim,T-Rim,154*K+2*Rim,200*K+2*Rim);
            if(Lift<.05f && Hover<0 && !Match.completes(C))
            {
                Panel(Mid-61*S,T-38*S,122,31,1);
                Text(TEXT("Counter"),Mid,T-32*S,17,Ink,true);
            }
        }
        if(Prompt && Suggested==C && Lift<.04f)
        {
            float Edge=(2+2*Pulse)*S;
            DrawRect(Dye(Gold,.75f+.25f*Pulse),L-Edge,T-Edge,154*K+2*Edge,200*K+2*Edge);
            if(Opening && Lesson<0)
            {
                float Top=T-(39+3*Pulse)*S;
                Panel(Mid-82*S,Top,164,32);
                Text(TEXT("Light the hearth"),Mid,Top+5*S,19,Milk,true);
            }
        }
        if(Lift>.02f)
        {
            DrawRect(Dye(Hue[C],.68f*Lift),L-2*S,T-2*S,154*K+4*S,200*K+4*S);
            DrawTexture(Art[Seed::Count+1],Mid-190*K,T-90*K,380*K,380*K,0,0,1,1,Dye(Hue[C])*(.42f*Lift),BLEND_Additive);
        }
        FLinearColor Tint=Ok?FLinearColor::White:FMath::Lerp(FLinearColor(.31f,.33f,.42f),FLinearColor::White,Lift);
        if(Art.IsValidIndex(C) && Art[C])DrawTexture(Art[C],L,T,154*K,200*K,0,0,1,1,Tint);
        Jewel(L+21*K,T+23*K,19*K/S,Ink);
        Icon(Token::Power,L+21*K,T+23*K,1.66f*K/S);
        Text(FString::Printf(TEXT("%d"),Seed::Cost[C]),L+21*K,T+11*K,20*K/S,Ink,true);
        Text(Cards[C],Mid,T+145*K,20*K/S,Ok || Lift>.2f?Milk:0xb3bed3,true);
        Text(FString::Printf(TEXT("%d   /   %s"),Slot+1,(Match.used[0]&(1<<C))?TEXT("SPENT"):Ok?TEXT("PLAY"):TEXT("LOCKED")),Mid,T+175*K,13*K/S,Hue[C],true);
    }
    // Freeze paid costs and actual gains until the card returns. A preview
    // always uses the live board, while a spent card remembers its own world.
    int Shown=-1;
    bool Paid=false;
    Seed::Duel::Forecast Change;
    if(Lesson<0 && Match.winner<0)
    {
        if(Hover>=0 && Match.legal(0,WorldIndex,Hover))
        {
            Shown=Hover;Change=Match.preview(WorldIndex,Hover);
        }
        else
        {
            int C=Hover>=0?Hover:Played;
            if(C>=0 && LastPlays[C].legal && LastPlays[C].round==Match.tick/Seed::Period &&
               (Hover>=0?(Match.used[0]&(1<<C))!=0:(Paused || ViewTime<GiftUntil)))
            {Shown=C;Paid=true;Change=LastPlays[C];}
        }
    }
    if(Shown>=0)
    {
        const auto& D=Change;
        FString Note;
        switch(Shown)
        {
        case Seed::Orchard:
            Note=D.ideas?FString::Printf(TEXT("%d extra food x 2 = %d ideas"),D.ideas/2,D.ideas):
                FString(TEXT("Food above 40 earns ideas"));
            break;
        case Seed::Rain:
            Note=FString::Printf(TEXT("%sSafe for %ds"),D.rescue?TEXT("Fire out   "):D.initialFood==40?TEXT("Food full   "):TEXT(""),D.wetSeconds);
            break;
        case Seed::Fire:Note=D.burning?TEXT("Wildfire! Send Rain within 8s"):D.festival?TEXT("Festival"):TEXT("More food per delivery");break;
        case Seed::Compass:Note=D.need>3?TEXT("Reliance slows discovery"):TEXT("Full discovery");break;
        case Seed::Veil:case Seed::Eclipse:Note=TEXT("Blocks conversion this round");break;
        case Seed::Reprise:Note=TEXT("Rain and Chorus ready");break;
        case Seed::Phoenix:Note=TEXT("Safe hearth");break;
        case Seed::Grove:Note=TEXT("Timber builds homes");break;
        case Seed::Comet:Note=TEXT("Vesper gets ideas too");break;
        case Seed::Chorus:case Seed::Twins:case Seed::Feast:
            Note=D.gained?FString::Printf(TEXT("Your faith   %d%% to %d%%"),D.faithBefore,D.faithAfter):TEXT("No new followers");break;
        default:break;
        }
        if(D.combo)
        {
            if(!Note.IsEmpty())Note+=TEXT("    /    ");
            Note+=FString(Resident(Match.patron,0))+TEXT(" ")+Talents[Match.patron];
        }
        if(D.myStars || D.rivalStars)
            Note+=FString(Note.IsEmpty()?TEXT(""):TEXT("   /   "))+(D.myStars?TEXT("+1 star"):TEXT("Vesper +1 star"));
        struct Entry {Token Kind;FString Label,Value;};
        TArray<Entry,TInlineAllocator<6>> Items;
        FString Price=Shown==Seed::Wind?TEXT("Power +1"):Seed::Cost[Shown]?
            FString::Printf(TEXT("Power -%d"),Seed::Cost[Shown]):FString(TEXT("Free"));
        Items.Add(Entry{Token::Power,Price,FString::Printf(TEXT("%d left"),D.power)});
        auto Delta=[&](Token Kind,FString Label,int Value)
        {
            if(Value)Items.Add(Entry{Kind,Label,FString::Printf(TEXT("%+d"),Value)});
        };
        Delta(Token::Food,FString::Printf(TEXT("Food %d/40"),D.initialFood+D.food),D.food);
        Delta(Token::Wood,FString::Printf(TEXT("Timber %d"),D.initialTimber+D.timber),D.timber);
        Delta(Token::Idea,TEXT("Ideas"),D.myIdeas);
        Delta(Token::Rival,TEXT("Vesper ideas"),D.rivalIdeas);
        Delta(Token::Faith,TEXT("Followers"),D.gained);
        float Height=0;
        for(float Lift:CardLift)Height=FMath::Max(Height,Lift);
        bool Fields=Paid && (Shown==Seed::Orchard || Shown==Seed::Rain) && Zoom==2 &&
            !Alert && Match.omen<0 && !Match.town[0].burn && Citizen<0 && Hover<0;
        float Top=Fields?111*S:Y-(332+100*Height)*S;
        float Width=712;
        Panel(X-Width*.5f*S,Top,Width,96);
        bool Both=Shown==Seed::Twins || Shown==Seed::Eclipse;
        FString Tag=FString::Printf(TEXT("%s   %s   /   %s"),Paid?TEXT("Played"):TEXT("Preview"),Cards[Shown],Both?TEXT("Both"):Names[D.world]);
        Text(Tag,X-339*S,Top+9*S,18,Paid?Teal:Milk);
        if(!Note.IsEmpty())Text(Note,X+119*S,Top+9*S,Note.Len()>44?16:18,D.burning?Rose:Gold,true);
        // Underline the same live counters on hover. A historical play
        // is never a forecast of the current stock on the selected world.
        if(!Paid)
        {
            auto Mark=[&](float L,float T,float W,Token Kind)
            {DrawRect(Dye(ColorOf(Kind)),L,T,W*S,2*S);};
            if(D.food)Mark(42*S,116*S,119,Token::Food);
            if(D.timber)Mark(182*S,116*S,157,Token::Wood);
            if(D.myIdeas)Mark(Right+22*S,106*S,150,Token::Idea);
            if(D.rivalIdeas)Mark(Right+22*S,136*S,150,Token::Rival);
            if(D.gained)Mark(Right+250*S,69*S,69,Token::Faith);
            for(int N=0;N<Seed::Cost[Shown];++N)
                Mark(X+((D.initialPower-1-N)*26-33)*S,87*S,18,Token::Power);
        }
        float Span=FMath::Min(189.f,(Width-16)/Items.Num());
        float Age=float(ViewTime-(GiftUntil-5.));
        for(int J=0;J<Items.Num();++J)
        {
            const auto& It=Items[J];
            float CX=X+(J-(Items.Num()-1)*.5f)*Span*S;
            float CY=Top+60*S;
            uint32 HueOf=ColorOf(It.Kind);
            if(J)DrawRect(Dye(0x465973),CX-Span*.5f*S,Top+39*S,S,44*S);
            Icon(It.Kind,CX-39*S,CY,1.12f);
            Text(It.Value,CX+10*S,Top+32*S,26,HueOf,true);
            Text(It.Label,CX+10*S,Top+65*S,17,Milk,true);
            // Avoid flying a local stock change to the wrong planet after Tab.
            bool Local=It.Kind==Token::Food || It.Kind==Token::Wood;
            if(!Paid || Shown!=Played || Age<0 || Age>1.1f || (Local && D.world!=WorldIndex))continue;
            float EndX=X,EndY=74*S;
            switch(It.Kind)
            {
            case Token::Food:EndX=49*S;EndY=104*S;break;
            case Token::Wood:EndX=189*S;EndY=104*S;break;
            case Token::Faith:EndX=Right+279*S;EndY=49*S;break;
            case Token::Idea:case Token::Rival:
                EndX=Right+90*S;EndY=(It.Kind==Token::Idea?91:121)*S;break;
            default:break;
            }
            float U=FMath::SmoothStep(.06f,.84f,Age-J*.045f);
            float A=FMath::Lerp(CX-39*S,EndX,U),B=FMath::Lerp(CY,EndY,U)-74*S*FMath::Sin(PI*U);
            if(U>0 && U<1)
            {
                Jewel(A,B,17,Ink);
                Icon(It.Kind,A,B,1.18f);
            }
        }
    }
    // Carry discoveries from the same world-space point to the score.
    if(Lesson<0 && Match.winner<0 && Zoom>0 && Citizen<0 && Travel>=1)
    {
        int W=WorldIndex;
        const auto& Reaction=Reactions.side[W];
        bool Star=ViewTime-Reaction.star<3.5;
        double Flight=ViewTime-(Star?Reaction.star+2.08:Reaction.inspiration+(Reaction.inspiration==Reaction.fruit?1.75:1.12));
        if(Flight>=0 && Flight<1.24)
        {
            FVector Start=Project(Centers[W]+Spins[W].RotateVector(Zoom==1?FVector(0,0,728+(Star?26:0)):
                Ring(139,Angle+PI-.69,535+(Star?26:0))));
            if(Start.Z>0)
            {
                float EndX=Right+(Star?261:128)*S,EndY=(91+30*W)*S;
                for(int I=0;I<6;++I)
                {
                    float U=FMath::SmoothStep(0.f,.94f,float(Flight)-.045f*I);
                    if(U<=0 || U>=1)continue;
                    float A=FMath::Lerp(float(Start.X),EndX,U);
                    float B=FMath::Lerp(float(Start.Y),EndY,U)-56*S*FMath::Sin(PI*U);
                    float Size=(I==0?12.f:6.f-I*.85f);
                    Jewel(A,B,Size+1,Ink);
                    Jewel(A,B,Size,Star?Gold:W?Rose:0x74deff);
                }
            }
        }
    }
    // Locked cards still explain why they cannot be played.
    bool FirstLight=Town.hearthAge>=0 && Town.hearthAge<100 && Town.lastGift==Seed::Fire && !Town.burn && !Match.town[0].burn;
    bool ShowGift=Lesson<0 && Match.lastMaker==1 && Match.tick-Match.lastTime<80;
    if(Shown<0 && Opening && ShowGift && Match.lastMaker==1 && Hover<0 && !WorldIndex)
    {
        Panel(Right,157*S,322,38);
        Text(FString::Printf(TEXT("Vesper   /   %s   /   %s"),Cards[Match.lastCard],Names[Match.lastWorld]),Right+16*S,165*S,17,Rose);
        ShowGift=false;
    }
    if(Shown<0 && !(Voyage.active() && Citizen>=0 && Town.veiled) && Lesson<0 && Match.winner<0 && Hover<0 && FirstLight && Match.lastWorld==WorldIndex && Match.lastMaker==0)
    {
        float Rise=FMath::Clamp(float(Town.hearthAge)/8.f,0.f,1.f);
        float T=((Citizen<0?160:286)+(Town.veiled?44:0))*S+12*S*(1-Rise);
        Panel(28*S,T,325,43);
        Text(TEXT("+1"),62*S,T+5*S,25+5*(1-Rise),Gold,true);
        Text(TEXT("food per grain delivery"),91*S,T+9*S,19,Milk);
    }
    else if(Shown<0 && Lesson<0 && Match.winner<0 && (Hover>=0 || ShowGift || (Opening && WorldIndex) || Match.town[0].burn))
    {
        FString Message=TEXT("TAB   Return to Luma for fire");
        if(Hover>=0)
        {
            const auto Result=Match.preview(WorldIndex,Hover);
            Message=FString(Names[WorldIndex])+TEXT("   /   ");
            if(!Result.legal)
            {
                if(Match.used[0]&(1<<Hover))Message+=TEXT("Used. Returns next round.");
                else if(Town.veiled && (Hover==Seed::Veil || Hover==Seed::Chorus))
                    Message+=Match.town[1-WorldIndex].veiled?TEXT("Both worlds shielded this round."):
                        TEXT("Shielded. Switch worlds.");
                else if(Match.power[0]<Seed::Cost[Hover])Message+=FString::Printf(TEXT("Needs %d power. Wait for refill."),Seed::Cost[Hover]);
                else if(WorldIndex && (Hover==Seed::Forge || Hover==Seed::Feast || Hover==Seed::Wind || Hover==Seed::Reprise || Hover==Seed::Comet))Message+=TEXT("Switch to Luma.");
                else if(Hover==Seed::Forge)Message+=TEXT("Gather 6 timber first.");
                else if(Hover==Seed::Wind)Message+=Match.power[0]==3?TEXT("Spend power first."):TEXT("Gather 8 food first.");
                else if(Hover==Seed::Feast)Message+=Town.veiled?TEXT("Shielded until next round."):Town.food<6?TEXT("Gather 6 food first."):TEXT("Everyone here follows you.");
                else if(Hover==Seed::Twins || Hover==Seed::Eclipse)Message+=TEXT("Both worlds shielded.");
                else if(Hover==Seed::Reprise)Message+=TEXT("Use Rain or Chorus first.");
                else if(Hover==Seed::Phoenix)Message+=TEXT("Hearth already lit.");
                else Message+=TEXT("Village fully built.");
            }
        }
        else if(ShowGift)Message=FString::Printf(TEXT("%s gave %s to %s"),Match.lastMaker?TEXT("Vesper"):TEXT("You"),Cards[Match.lastCard],Names[Match.lastWorld]);
        if(Match.town[0].burn && !(Hover==Seed::Rain && WorldIndex==0 && Match.available(0,Seed::Rain)))
        {
            Message=FString::Printf(TEXT("Luma burns   /   %s   /   %ds"),Counter(Seed::Rain,Match.town[0].burn),(Match.town[0].burn+19)/20);
        }
        float PeakLift=0;
        for(float Lift:CardLift)PeakLift=FMath::Max(PeakLift,Lift);
        float Top=Y-(Hover>=0?373:FMath::Max(258.f,242.f+PeakLift*136.f))*S;
        Panel(X-325*S,Top,650,38);
        Text(Message,X,Top+8*S,18,Milk,true);
    }
    if(Town.veiled)
    {
        Panel(28*S, Citizen<0?160*S:286*S,325,36);
        Text(TEXT("Moon Veil   /   Faith protected"),44*S,Citizen<0?167*S:293*S,18,0xbbaaff);
    }
    if(Lesson<0 && Match.omen>=0 && !Match.fireThreat() && !Match.town[0].burn && Match.winner<0)
    {
        Panel(X-208*S,113*S,416,64);
        Text(FString::Printf(TEXT("Vesper   /   %s   /   Luma   /   %ds"),Cards[Match.omen],(Match.omenAt-Match.tick+19)/20),X,121*S,19,Rose,true);
        const TCHAR* Hint=Counter(Match.omen==Seed::Fire?Seed::Rain:Seed::Veil,Match.omenAt-Match.tick);
        if(Match.omen==Seed::Fire)
            Hint=Paused?TEXT("Luma is safe. Choose Resume."):Match.town[0].veiled?TEXT("Safe fire. Faith is protected."):TEXT("Vesper may win followers.");
        Text(Hint,X,149*S,16,Milk,true);
    }
    if(Match.streak[1] && Match.winner<0 && Lesson<0)
    {
        int BreakCount=Match.concordMargin(1);
        Panel(Right,157*S,340,70);
        Text(Match.longGame?TEXT("Vesper could earn a faith star"):TEXT("Vesper could win this round"),Right+16*S,167*S,17,Rose);
        Text(Match.town[0].veiled && Match.town[1].veiled && BreakCount>0?
            FString(TEXT("Both worlds resist conversion.")):BreakCount>0?FString::Printf(TEXT("Convert %d Vesper followers on Luma"),BreakCount):FString(TEXT("Threat stopped. Hold until refill.")),Right+16*S,194*S,16);
    }
    if((Match.fireThreat() || Match.town[0].burn) && Match.winner<0)
    {
        const bool Active=Match.town[0].burn>0;
        int Ticks=Active?Match.town[0].burn:Match.omenAt-Match.tick;
        float T=(Lesson==7?214:115)*S;
        Panel(X-226*S,T,452,82);
        DrawTexture(Art[Seed::Fire],X-212*S,T+10*S,58*S,58*S,.19f,.12f,.62f,.48f);
        Text(Active?FString::Printf(TEXT("Luma burns!  %ds left"),(Ticks+19)/20):FString::Printf(TEXT("Wildfire on Luma in %ds"),(Ticks+19)/20),X+30*S,T+8*S,25,0xff9668,true);
        FString ActionHint=Lesson==7?TEXT("Time stopped. You can act."):
            Match.available(0,Seed::Rain)?(WorldIndex?TEXT("Switch to Luma for rain"):TEXT("Play Sweet Rain")):Counter(Seed::Rain,Ticks);
        Text(ActionHint,X+30*S,T+41*S,20,Milk,true);
        DrawRect(Dye(0xff7937),X-190*S,T+71*S,380*S*float(Ticks)/(Active?160:60),4*S);
    }
    float West=26*S,East=2*X-320*S;
    if(Lesson>=0)
    {
        const TCHAR* Steps[]={
            TEXT("Light the hearth"),TEXT("Your hearth feeds the village"),TEXT("Visit Vesper's world"),
            TEXT("Win followers on Sable"),TEXT("Teal hoods follow you"),TEXT("Refill your power"),
            TEXT("100 ideas earn one star"),TEXT("Protect Luma from fire"),TEXT("Rain made fire safe"),
            TEXT("Stop Vesper earning a star"),TEXT("Protect your followers"),TEXT("Your shield lasts one round"),
            TEXT("Most stars wins in 19 rounds")};
        const TCHAR* Hints[]={
            TEXT("Play First Fire"),TEXT("Choose Follow"),TEXT("Choose Switch"),
            TEXT("Play The Chorus"),TEXT("Switch back to Luma"),TEXT("Each round restores three power"),
            TEXT("Play Star Compass"),TEXT("Play Sweet Rain"),TEXT("Next, watch Vesper's followers"),
            TEXT("Play First Fire again"),TEXT("Play Moon Veil"),TEXT("Check the new faith scores"),
            TEXT("Use Star Compass for ideas")};
        static_assert(UE_ARRAY_COUNT(Steps)==UE_ARRAY_COUNT(LessonCards) && UE_ARRAY_COUNT(Hints)==UE_ARRAY_COUNT(LessonCards));
        Panel(X-226*S,116*S,452,86);
        Text(Steps[Lesson],X,128*S,25,Lesson==9?Rose:Gold,true);
        Text(Hints[Lesson],X,162*S,21,Milk,true);
        for(int I=0;I<=LastLesson;++I)
            DrawRect(Dye(I<=Lesson?Teal:0x52637f),X+(I*18-115)*S,192*S,14*S,3*S);
        if(TeachCard>=0)
        {
            // Show the real immediate change, including caps and reliance.
            auto Result=Match.preview(WorldIndex,TeachCard);
            FString Why;
            switch(TeachCard)
            {
            case Seed::Fire:
                Why=Town.fire?FString::Printf(TEXT("Festival wins back %d followers"),Result.displaced):
                    FString::Printf(TEXT("+%d ideas and more food per delivery"),Result.ideas);
                break;
            case Seed::Chorus:Why=FString::Printf(TEXT("%d people join your side"),Result.gained);break;
            case Seed::Compass:Why=FString::Printf(TEXT("+%d ideas and +%d timber"),Result.ideas,Result.timber);break;
            case Seed::Rain:Why=TEXT("Wet ground stops fires for 30s");break;
            case Seed::Veil:Why=TEXT("Blocks both sides' conversion cards");break;
            }
            float Lift=0;
            for(float Height:CardLift)Lift=FMath::Max(Lift,Height);
            float Top=Y-(257+Lift*136)*S;
            Panel(X-321*S,Top,642,53);
            Text(Why,X-105*S,Top+15*S,21,Milk,true);
            Text(FString::Printf(TEXT("Spend %d power    /    %d left"),Seed::Cost[TeachCard],Result.power),X+208*S,Top+15*S,19,Gold,true);
        }
        if(Lesson==9 || Lesson==10 || Lesson==11)
        {
            Panel(Right,154*S,340,89);
            Text(TEXT("70% twice earns one star"),Right+16*S,164*S,20,Gold);
            Text(TEXT("Include 4 on the other world"),Right+16*S,191*S,17,Milk);
            Text(FString::Printf(TEXT("Vesper     %d of 2 rounds"),Match.streak[1]),Right+16*S,214*S,18,Rose);
        }
        if(Lesson==1)Button(Follow,TEXT("Follow"),West,Y-100*S,242,62,true);
        if(Lesson==5 || Lesson==8 || Lesson==11 || Lesson==LastLesson)
            Button(Next,Lesson==LastLesson?TEXT("Keep playing"):TEXT("Next round"),East,Y-159*S,294,60,true);
        if(Lesson!=LastLesson)Button(Skip,TEXT("Skip lesson"),East,Y-78*S,294,48);
    }
    else
    {
    float Base=Voyage.active()?Y-343*S:Y;
    if(Match.patron!=Seed::NoPatron)
    {
        int Id=Match.patron;
        float T=Base-223*S;
        bool Over=MX>=West && MX<West+294*S && MY>=T && MY<T+91*S;
        bool Watching=!WorldIndex && Citizen==Id;
        if(Over)Pointed=Watching?Follow:Founder;
        bool Celebrating=ViewTime<BloomUntil+3.4 && BloomUntil>0;
        Panel(West,T,294,91,(Over || Celebrating)?2:0);
        FString Name=FString::Printf(TEXT("%s %s"),Watching?TEXT("With"):TEXT("Follow"),Resident(Id,0));
        if(Over && Watching)Name=TEXT("Next citizen");
        Text(Name,West+14*S,T+9*S,21,Milk);
        for(int N=0;N<3;++N)Jewel(West+(164+16*N)*S,T+20*S,7,N<Match.bonds?Gold:0x54627c);
        for(int N=0;N<2;++N)
        {
            int C=N?Seed::Signature[Id]:Seed::Partner[Id];
            bool Done=Celebrating || (Match.pairMask&(1<<N));
            float L=West+(215+35*N)*S;
            DrawRect(Dye(Done?Gold:0x526480),L,T+8*S,31*S,31*S);
            DrawTexture(Art[C],L+2*S,T+10*S,27*S,27*S,.19f,.12f,.62f,.48f);
        }
        FString Pair=FString::Printf(TEXT("%s + %s"),Cards[Seed::Partner[Id]],Cards[Seed::Signature[Id]]);
        if(Match.pairMask)
        {
            int NextCard=Match.pairMask==1?Seed::Signature[Id]:Seed::Partner[Id];
            Pair=FString::Printf(TEXT("%s this round"),Cards[NextCard]);
        }
        if(Match.rest())
            Pair=Celebrating?FString::Printf(TEXT("%s %s"),Resident(Id,0),Match.bonds==1?TEXT("grew wings!"):Match.bonds==3?TEXT("grew a halo!"):TEXT("combo!")):
                Match.readyRound>=Match.rounds()?FString(TEXT("Resting")):
                FString::Printf(TEXT("Ready in round %d"),Match.readyRound+1);
        if(!Match.rest() && !Match.pairMask && Id==Seed::Aster && Match.town[0].timber<2)
            Pair=TEXT("Gather 2 timber for the pair");
        Text(Pair,West+14*S,T+38*S,18,Match.rest() && !Celebrating?Mist:Gold);
        Text(Talents[Id],West+14*S,T+62*S,18,FounderColors[Id]);
    }
    else Button(Follow,Citizen<0?TEXT("Follow someone"):TEXT("Next citizen"),West,Base-178*S,294,46);
    Button(Planet,TEXT("Planet"),West,Base-124*S,143,45,Zoom==1);
    Button(VillageView,TEXT("Village"),West+151*S,Base-124*S,143,45,Zoom==2);
    Button(Sky,TEXT("Sky"),West,Base-71*S,143,45,Zoom==0);
    Button(Street,TEXT("Hearth"),West+151*S,Base-71*S,143,45,Zoom==3 && Citizen<0);
    Button(StopTime,Paused?TEXT("Resume"):TEXT("Pause"),East,Base-124*S,143,45,Paused);
    Button(Faster,Speed==1?TEXT("Speed  1x"):TEXT("Speed  3x"),East+151*S,Base-124*S,143,45,Speed==3);
    if(Match.longGame)
    {
        Button(RoundBreak,PauseEachRound?TEXT("Auto-pause   On"):TEXT("Pause each round"),East,Base-71*S,197,45,PauseEachRound);
        Button(Help,TEXT("Help"),East+205*S,Base-71*S,89,45);
    }
    else Button(Help,TEXT("Help & options"),East,Base-71*S,294,45);
    }
    if(Citizen>=0)
    {
        const auto& P=Town.people[Citizen];
        const TCHAR* Duty=P.task==Seed::Task::Forage?TEXT("Gathering grain"):
            P.task==Seed::Task::Raise?TEXT("Gathering timber"):
            P.task==Seed::Task::Pray?TEXT("Visiting the hearth"):P.carrying?((P.trips+Citizen)%3==0?TEXT("Delivering timber"):TEXT("Delivering grain")):TEXT("Returning to the square");
        Panel(28*S,161*S,325,114);
        Text(Resident(Citizen,WorldIndex),44*S,171*S,23,P.faith<0?Gold:P.faith?Rose:Teal);
        Text(FString::Printf(TEXT("%s    /    %s"),Duty,P.faith<0?TEXT("Undecided"):P.faith?TEXT("Vesper"):TEXT("You")),44*S,201*S,16);
        Text(P.companion<0?FString(TEXT("Looking for company")):FString::Printf(TEXT("Friend   %s     %d meetings"),Resident(P.companion,WorldIndex),P.meetings),44*S,225*S,16);
        Text(Lesson>=0?TEXT("Your people work on their own"):TEXT("C   Next citizen     V   Leave"),44*S,248*S,16,Gold);
    }
    if(Zoom==0)
    {
        for(int W=0;W<2;++W)
        {
            FVector Screen=Project(Centers[W]);
            if(Screen.Z>0)
            {
                float L=float(Screen.X)-49*S,T=float(Screen.Y)-157*S;
                Panel(L,T,98,27);
                Text(Names[W],float(Screen.X),T+3*S,18,W==WorldIndex?Gold:Milk,true);
            }
        }
    }
    if(Match.winner>=0)
    {
        Pointed=None;Hover=-1;
        DrawRect(Dye(0x060717,.58f),0,0,X*2,Y);
        const int Won=Match.winner;
        const bool Belief=Match.route==1,Ideas=Match.route==2;
        const float T=Y*.5f-199*S;
        Panel(X-340*S,T,680,398);
        FString Verdict=Won?TEXT("You lost"):TEXT("You won!");
        if(Voyage.active())
            Verdict=Won?FString::Printf(TEXT("Run over    /    %d wins"),Voyage.stage):
                Voyage.kept==3?FString(TEXT("Starfall complete!")):FString::Printf(TEXT("Duel %d won!"),Voyage.kept);
        Text(Verdict,X,T+26*S,44,Won?Rose:Teal,true);
        FString Reason;
        if(Match.route==4)Reason=Match.overtime?TEXT("Most stars after overtime"):TEXT("Most stars after 19 rounds");
        else if(Belief)Reason=Won?TEXT("Vesper held 70% faith for two rounds"):TEXT("You held 70% faith for two rounds");
        else if(Ideas)Reason=Won?TEXT("Vesper reached 300 ideas first"):TEXT("You reached 300 ideas first");
        else if(Match.merit(0)!=Match.merit(1))Reason=Won?TEXT("Vesper earned more legacy points"):TEXT("You earned more legacy points");
        else Reason=Match.town[0].need==Match.town[1].need?TEXT("Exact tie goes to Luma"):TEXT("Lower reliance broke the tie");
        Text(Reason,X,T+89*S,25,Gold,true);
        for(int I=0;I<2;++I)
        {
            float Mid=X+(I?146:-146)*S;
            Panel(Mid-136*S,T+138*S,272,100,I==Won?2:0);
            Text(I?TEXT("Vesper"):TEXT("You"),Mid,T+146*S,20,I?Rose:Teal,true);
            FString Stat=Belief?FString::Printf(TEXT("%d%%    %d of %d people"),Match.faithPercent(I),Match.support(I),Match.total()):
                Ideas?FString::Printf(TEXT("%d ideas"),Match.town[I].ideas):FString::Printf(TEXT("%d points"),Match.merit(I));
            if(Match.longGame)Stat=FString::Printf(TEXT("%d stars"),Match.stars(I));
            Text(Stat,Mid,T+175*S,22,Milk,true);
            FString ScoreDetail=Belief?FString::Printf(TEXT("%d on %s    /    4 needed"),Match.town[1-I].followers(I),Names[1-I]):
                Ideas?TEXT("Goal     300"):FString::Printf(TEXT("%d reliance"),Match.town[I].need);
            if(Match.longGame)ScoreDetail=FString::Printf(TEXT("%d from ideas     %d from faith"),Match.town[I].ideas/100,Match.faithStars[I]);
            Text(ScoreDetail,Mid,T+206*S,17,Mist,true);
        }
        const TCHAR* Tip=Belief?(Won?TEXT("Try The Chorus to win back followers."):TEXT("You kept followers on both worlds.")):
            Ideas?TEXT("Star Compass gives ideas and timber."):TEXT("Ideas + 5 per home + 3 per follower");
        if(Match.route==4)Tip=TEXT("100 ideas or two rounds of faith earn a star.");
        if(Match.longGame && Match.route==3)
        {
            FString Tie=FString::Printf(TEXT("Legacy    You %d     /     Vesper %d"),Match.merit(0),Match.merit(1));
            Text(Tie,X,T+259*S,21,Milk,true);
        }
        else if(Match.mask!=Seed::NoMask)
            Text(FString::Printf(TEXT("%s    /    %d %s this duel"),Masks[Match.mask],Match.pointsFromMask,
                Match.mask==Seed::Nightingale?TEXT("conversions"):TEXT("ideas")),X,T+259*S,20,MaskInks[Match.mask],true);
        else Text(Tip,X,T+259*S,21,Milk,true);
        bool More=Voyage.active() && !Won && Voyage.kept<3;
        Button(Restart,More?TEXT("Pick next card"):Voyage.active()?TEXT("New run"):TEXT("Play again"),X-306*S,T+314*S,200,56,true);
        if(Voyage.active())Text(FString::Printf(TEXT("Duel %d of 3"),Voyage.kept),X,T+330*S,21,Gold,true);
        else Button(Learn,TEXT("Learn cards"),X-96*S,T+314*S,192,56);
        Button(Home,TEXT("Main menu"),X+106*S,T+314*S,200,56);
    }
}
