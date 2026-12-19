#include "Maker.h"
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
const TCHAR* Cards[]={TEXT("First Fire"),TEXT("Sweet Rain"),TEXT("Star Compass"),TEXT("The Chorus"),TEXT("Moon Veil")};
constexpr uint32 Hue[]={0xff9853,0x5ce2ce,0xf6c876,0xee9dcc,0xbbaaff};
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
    }
    for(int C=0;C<Seed::Count;++C)
        Art.Add(FImageUtils::ImportFileAsTexture2D(FPaths::ProjectContentDir()/FString::Printf(TEXT("Illuminations/%d.png"),C)));
    Art.Add(FImageUtils::ImportFileAsTexture2D(FPaths::ProjectContentDir()/TEXT("Illuminations/Sky.png")));
    for(const TCHAR* Name:{TEXT("Halo.png"),TEXT("Sun.png")})
        Art.Add(FImageUtils::ImportFileAsTexture2D(FPaths::ProjectContentDir()/TEXT("Illuminations")/Name));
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
    auto Put=[&](int K,uint32 C,FVector V,FVector S,FQuat D=FQuat::Identity,bool G=false)
    {Model(K,C,O+Q.RotateVector(V),S,Q*D,G);};
    Put(Ball,W?0x573976:0x175683,FVector::ZeroVector,FVector(880));
    FRandomStream Rand(891+W);
    for(int I=0;I<115;++I)
    {
        FVector V=Rand.VRand();
        if(V.Z>.69 || I%4==0)continue;
        FQuat D=FQuat::FindBetweenNormals(FVector::UpVector,V);
        // Low islands sit inside a pale beach. Clouds drift beyond the canopy.
        Put(Ball,0xe8bc85,V*409,FVector(197,167,83),D);
        Put(Ball,I%2?Grass:Leaf,V*422,FVector(164,146,74),D);
        if(I%3==0)
        {
            Put(Peak,W?0x925575:0x3c767d,V*480,FVector(88,88,93),D);
            Put(Peak,Milk,V*512,FVector(31,31,33),D);
        }
        if(I%7==0)
        {
            auto Wind=Yaw(Time*.04);
            for(int J=-1;J<=1;++J)
                Put(Ball,0xd2e6ff,Wind.RotateVector(V*536+D.RotateVector(FVector(37*J,0,0))),FVector(69,47,J?24:47),Wind*D);
        }
    }
    Put(Ball,0x864b42,FVector(0,0,332),FVector(744,744,219));
    for(int I=0;I<44;++I)
    {
        double B=I*PI/22;
        Put(Ball,I%3?0xb36e50:0x974e42,Ring(307,B,337),FVector(70,85,150+42*sin(B*5)),Yaw(B));
        Put(Ball,Leaf,Ring(316,B,402),FVector(63,72,56),Yaw(B));
        if(I%9==0)
        {
            for(int J=0;J<6;++J)
                Put(Ball,J%2?0x63dddc:0x369ece,Ring(332+J*5,B,402-J*27),FVector(27,47,74),Yaw(B));
            Put(Ball,Milk,Ring(365,B,240),FVector(54,79,19),Yaw(B));
        }
    }
    Put(Drum,Grass,FVector(0,0,409),FVector(656,656,68));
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
    for(int I=0;I<6;++I)Put(Block,0xeabd82,Ring(171,I*PI/3,444),FVector(208,24,1),Yaw(I*PI/3));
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
    for(int I=0;I<T.houses;++I)
    {
        // Open the four diagonal farm and lumber lanes and leave a sightline
        // from the western rim to the hearth. The eastern mill has its own plot.
        static const FVector2D Plots[]={
            {155,0},{-60,182},{58,-179},{39,190},{-42,-186},{145,192},
            {-147,-204},{150,-190},{-152,200},{-235,0},{8,270},{0,-265}};
        FVector P(Plots[I].X,Plots[I].Y,445);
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
                    double R=J*PI/16;
                    Put(Block,Gold,P+FVector(0,0,H+97)+Tilt.RotateVector(Ring(27,R)),FVector(2,6,2),Tilt*Yaw(R),true);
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
    // Terraces of millet near the foragers.
    for(int J=-1;J<=1;J+=2)
    {
        FVector Farm(-178,J*104,446);
        Put(Block,Wood,Farm,FVector(86,70,4));
        for(int I=0;I<5;++I)
        {
            Put(Block,0x55343a,Farm+FVector(0,I*13-26,2),FVector(81,9,3));
            for(int K=0;K<8;++K)
            {
                double H=6+(T.food*.28)+sin(I+K+Time)*2;
                FVector Stem=Farm+FVector(K*10-35,I*13-26,4);
                Put(Drum,0x729340,Stem+FVector(0,0,H*.5),FVector(2,2,H));
                Put(Ball,Gold,Stem+FVector(0,0,H),FVector(5,5,8));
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
    Fires[W]->SetIntensity(Lit?Kindle*(T.burn?1660.:840.)*(1+.13*sin(Time*12)+.08*cos(Time*17)):0.);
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
    if(T.wet>520)
    {
        for(int I=0;I<130;++I)
        {
            double Phase=fmod(Time*1.7+I*.1423,1.);
            FVector Rain=Ring(40+I*13%224,I*2.4,450+250*(1-Phase));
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
    if(T.pulse>0)
    {
        // Luminous glyphs expand from a gift's point of arrival.
        if(T.lastGift==Seed::Compass || T.lastGift==Seed::Chorus)
        {
            double Age=1.-T.pulse/80.;
            for(int J=0;J<12;++J)
            {
                double B=J*PI/6+Age*PI*.78;
                FVector Spark=Ring(90+Age*85,B,460+Age*145+sin(B*3)*22);
                double H=(1-Age)*22;
                if(T.lastGift==Seed::Compass)
                {
                    for(int K=0;K<2;++K)
                        Put(Block,Gold,Spark,FVector(2,3,H*(K?1.:2.)),Yaw(B)*FQuat(FVector::ForwardVector,K*PI*.5),true);
                }
                else
                {
                    Put(Ball,Rose,Spark,FVector(H*.66),FQuat::Identity,true);
                    Put(Ball,Milk,Spark+FVector(0,0,H*.6),FVector(H*.22,H*.22,H),FQuat::Identity,true);
                }
            }
        }
        double U=1-T.pulse/80.;
        for(int I=0;I<65;++I)
            Put(Ball,Hue[T.lastGift],Ring(300*U,2*PI*I/65,448+350*(1-U)*(1-U)),FVector(10-8*U),FQuat::Identity,true);
    }
    for(int I=0;I<T.population;++I)
    {
        const auto& P=T.people[I];
        double X=P.drawX(Alpha),Y=P.drawY(Alpha);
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
        bool Cheer=Discovery?(Age>.52 && Age<2.5):T.pulse>20 && T.lastGift!=Seed::Rain && !T.burn;
        double Hop=Cheer?(Discovery?7*FMath::Max(0.,sin((Age-.52)*PI/.66))*Wonder: FMath::Max(0.,sin(Time*9+I))*7):0;
        double Wave=Cheer?.85+.15*sin(Time*13+I):P.rest?.5:0;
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
            double Rise=P.rest?0:FMath::Max(0.,S*cos(Stride))*3;
            Limb(Ink,Step*S*4,S*3.6,4+Rise,FVector(6,5,10));
            Limb(Wood,Step*S*5+1,S*3.6,2+Rise,FVector(8,6,5));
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
    case 1:Target=Center+FVector(0,0,-55);Dest=Center+Ring(2430,A,1870);break;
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
        Dest=Target+Ring(159,A-PI+PortraitYaw,125+FromEdge*44);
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
void AMakerHUD::Controls(float Dt)
{
    auto Press=[&](FKey K){return PlayerOwner->WasInputKeyJustPressed(K);};
    if(Press(EKeys::Escape)){UKismetSystemLibrary::QuitGame(this,PlayerOwner,EQuitPreference::Quit,false);return;}
    if(Press(EKeys::M)){Muted=!Muted;if(Muted)StopMusic();}
    if(Press(EKeys::G)){Guide=!Guide;Hide=false;Hover=-1;}
    if(Guide)return;
    if(Press(EKeys::R)){StopMusic();Score={};Match=Seed::Duel();Bank=0;Paused=false;Speed=1;Focus(2);WorldIndex=0;Angle=0;WarningTurn=-1;}
    if(Press(EKeys::SpaceBar))Paused=!Paused;
    if(Press(EKeys::F))Speed=Speed==1?3:1;
    if(Press(EKeys::H)) {Hide=!Hide;Hover=-1;}
    if(Press(EKeys::Tab)){WorldIndex=1-WorldIndex;Citizen=-1;}
    if(Press(EKeys::C))
    {
        Citizen=(Citizen+1)%Match.town[WorldIndex].population;
        Zoom=3;
    }
    if(Press(EKeys::MouseScrollUp))Focus(Zoom+1);
    if(Press(EKeys::MouseScrollDown))Focus(Zoom-1);
    if(Press(EKeys::O))Focus(0);
    if(Press(EKeys::P))Focus(1);
    if(Press(EKeys::V))Focus(2);
    if(Press(EKeys::B))Focus(3);
    Angle+=Dt*(int(PlayerOwner->IsInputKeyDown(EKeys::D))-int(PlayerOwner->IsInputKeyDown(EKeys::A)));
    const FKey Keys[]={EKeys::One,EKeys::Two,EKeys::Three,EKeys::Four,EKeys::Five};
    for(int C=0;C<Seed::Count;++C)
        if(Press(Keys[C]) || (Hover==C && Press(EKeys::LeftMouseButton)))
            if(Match.play(0,WorldIndex,C))Chime(C==Seed::Veil?7:C);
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
        Town.wet>520,Match.omen>=0 || Town.burn>0 || Match.streak[1]>0,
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
    if(ViewTime<4+Shot*2)return;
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
        while(Match.tick<708)Match.step();
    }
    if(Shot==28)
    {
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
    if(Shot>=33)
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
    Controls(Dt);
    UpdateMusic();
    for(int C=0;C<Seed::Count;++C)
        CardLift[C]=FMath::Lerp(CardLift[C],Hover==C?1.f:0.f,1.f-FMath::Exp(-15.f*Dt));
    if(Capture){if(ViewTime>4)FrameTimes.Add(Dt*1000);Showcase();}
    if(!Paused && !Guide && Match.winner<0)
    {
        Bank+=FMath::Min(.25f,Dt)*Speed;
        while(Bank>=.05 && Match.winner<0)
        {
            Match.step();Bank-=.05;
            if(Match.tick%Seed::Period==0)
            {
                if(Match.streak[1]==1 && WarningTurn!=Match.tick)
                {
                    Chime(6);WarningTurn=Match.tick;
                }
                else Chime(4);
            }
            if(Match.lastTime==Match.tick && Match.lastMaker==1) Chime(5);
            if(Match.omenAt==Match.tick+60)Chime(6);
        }
    }
    if((Paused || Guide || Match.winner>=0) && Time==Match.tick*.05+Bank && Match.lastTime!=Match.tick && Citizen<0 && LastZoom==Zoom && LastWorld==WorldIndex)
    {
        UpdateView();
        return;
    }
    Time=Match.tick*.05+Bank;
    RenderScene();
}
void AMakerHUD::DrawHUD()
{
    Super::DrawHUD();
    Hover=-1;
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
    auto Text=[&](FString Str,float L,float T,float Size,uint32 C=Milk,bool Center=false)
    {
        float W=0,H=0;
        auto* Font=GEngine->GetLargeFont();
        GetTextSize(Str,W,H,Font,1);
        float Scale=Size*S/FMath::Max(H,1.f);
        DrawText(Str,Dye(C),L-(Center?W*Scale*.5f:0.f),T,Font,Scale);
    };
    auto Panel=[&](float L,float T,float W,float H)
    {
        DrawRect(Dye(0x0d1327,.92f),L,T,W*S,H*S);
        DrawRect(Dye(0xe7bb72,.8f),L,T,W*S,1.5f*S);
    };
    if(Guide)
    {
        DrawRect(Dye(0x080c20,.6f),0,0,Canvas->SizeX,Canvas->SizeY);
        float T=Y*.5f-267*S;
        Panel(X-420*S,T,840,534);
        Text(TEXT("The Last Seed"),X,T+24*S,38,Gold,true);
        Text(TEXT("The sun has one seed left. Whose people will grow the next universe?"),X,T+82*S,21,Milk,true);
        const TCHAR* Lines[]={
            TEXT("THE HERALD   /   One orbit takes 30 seconds. Both Makers get 3 power."),
            TEXT("Tab switches worlds. 5 blocks card conversions for both Makers this orbit."),
            TEXT("Dry brush catches fire. Send rain within 8 seconds or lose a home and food."),
            TEXT("Five homes unlock masonry. Relight a safe hearth for a festival."),
            TEXT("A teal hood follows you. Rose follows Vesper. Gold is undecided."),
            TEXT("CONCORD   /   Hold 70% of all people, including 4 abroad, for two returns."),
            TEXT("INVENTION   /   Reach 300 ideas. Let people work without gifts for faster study."),
            TEXT("LEGACY   /   At orbit 10 or simultaneous invention, ideas + 5 per home"),
            TEXT("and 3 per follower decide succession. Both worlds live on.")};
        for(int I=0;I<9;++I) Text(Lines[I],X-381*S,T+(143+I*34)*S,19,I==0 || I==5 || I==6 || I==7?Gold:Milk);
        Text(TEXT("G    Return to the sky             M    Toggle audio"),X,T+481*S,20,Teal,true);
        return;
    }
    const auto& Town=Match.town[WorldIndex];
    Panel(28*S,28*S,325,121);
    Text(FString::Printf(TEXT("%s   /   %s"),Names[WorldIndex],WorldIndex?TEXT("VESPER"):TEXT("YOUR WORLD")),44*S,39*S,24,WorldIndex?Rose:Teal);
    Text(FString::Printf(TEXT("%d people    %d homes    %d food"),Town.population,Town.houses,Town.food),44*S,73*S,18);
    Text(FString::Printf(TEXT("%d ideas / 300     %d follow you"),Town.ideas,Town.followers(0)),44*S,99*S,18);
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
    Text(Town.burn?FString::Printf(TEXT("Wildfire   /   %ds   /   %s"),(Town.burn+19)/20,Match.available(0,Seed::Rain)?TEXT("2   Rain"):TEXT("Rain unavailable")):Town.wet?FString::Printf(TEXT("Damp for %ds   /   Safe for fire"),(Town.wet+19)/20):Town.ready()?TEXT("Masonry   /   Safe for fire"):TEXT("Dry brush   /   Fire will spread"),44*S,122*S,16,Town.burn?Rose:Gold);
    Panel(X-148*S,28*S,296,71);
    Text(FString::Printf(TEXT("HERALD    %02d / 10    +%ds"),FMath::Min(10,Match.tick/600+1),30-Match.tick%600/20),X,40*S,20,Gold,true);
    Text(FString::Printf(TEXT("Power   %d / 3      %s"),Match.power[0],Paused?TEXT("Paused"):Speed==1?TEXT("1x"):TEXT("3x")),X,67*S,18,Milk,true);
    DrawRect(Dye(Teal),X-148*S,97*S,296*S*(Match.tick%600)/600,3*S);
    float Right=Canvas->SizeX-350*S;
    Panel(Right,28*S,322,119);
    Text(TEXT("THE  LAST  SEED"),Right+16*S,40*S,19,Gold);
    Text(FString::Printf(TEXT("Faith    You %d    Vesper %d    / %d"),Match.support(0),Match.support(1),Match.total()),Right+16*S,66*S,18);
    Text(TEXT("Hold 70% twice or reach 300 ideas"),Right+16*S,92*S,16);
    Text(FString::Printf(TEXT("Ideas   %d : %d      Concord   %d : %d"),Match.town[0].ideas,Match.town[1].ideas,Match.streak[0],Match.streak[1]),Right+16*S,116*S,16,Teal);
    for(int C=0;C<Seed::Count;++C)
    {
        float L=X+(C-2)*137*S-65.5f*S;
        if((!Capture && MX>L && MX<L+131*S && MY>Y-(192+CardLift[C]*130)*S && MY<Y-12*S)
            || (Capture && (Shot==16 || Shot==17) && C==Seed::Veil)
            || (Capture && Shot>=20 && Shot<=25 && C==Seed::Chorus))Hover=C;
    }
    // Pair the intervention with its destination. Hide the cue on hover so the
    // larger forecast always owns the space above the cards.
    bool Opening=Match.tick<360 && Match.town[0].ready() && !Match.town[0].fire && !Match.town[0].burn && Match.legal(0,0,Seed::Fire);
    bool Rescue=Match.town[0].burn && Match.available(0,Seed::Rain);
    int Suggested=Rescue?Seed::Rain:Opening?Seed::Fire:-1;
    float Pulse=.5f+.5f*sin(float(ViewTime)*4.f);
    bool Prompt=Suggested>=0 && Hover<0 && !WorldIndex;
    if(Prompt && Zoom>=2 && Citizen<0 && Travel>=1)
    {
        FVector Point=Project(Centers[0]+FVector(0,0,Rescue?555:479));
        float L=float(Point.X),T=float(Point.Y)-(30+6*Pulse)*S;
        if(Point.Z>0 && T>205*S && T<Y-310*S && L>370*S && L<2*X-370*S && Art[Suggested])
        {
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
    for(int Pass=0;Pass<=Seed::Count;++Pass)
    {
        int C=Pass==Seed::Count?Hover:Pass;
        if(C<0 || (Pass<Seed::Count && C==Hover))continue;
        float Lift=CardLift[C],K=S*(.85f+Lift*.56f);
        float Mid=X+(C-2.f)*137*S;
        float L=Mid-77*K,T=Y-(188+Lift*136)*S;
        bool Ok=Match.legal(0,WorldIndex,C);
        DrawRect(Dye(0x080b16,.68f),L+4*S,T+8*S,154*K,200*K);
        if(Prompt && Suggested==C && Lift<.04f)
        {
            float Edge=(2+2*Pulse)*S;
            DrawRect(Dye(Gold,.75f+.25f*Pulse),L-Edge,T-Edge,154*K+2*Edge,200*K+2*Edge);
            if(Opening)
            {
                float Top=T-(39+3*Pulse)*S;
                Panel(Mid-82*S,Top,164,32);
                Text(TEXT("1   Light the hearth"),Mid,Top+5*S,19,Milk,true);
            }
        }
        if(Lift>.02f)
        {
            DrawRect(Dye(Hue[C],.68f*Lift),L-2*S,T-2*S,154*K+4*S,200*K+4*S);
            DrawTexture(Art[Seed::Count+1],Mid-190*K,T-90*K,380*K,380*K,0,0,1,1,Dye(Hue[C])*(.42f*Lift),BLEND_Additive);
        }
        FLinearColor Tint=Ok?FLinearColor::White:FMath::Lerp(FLinearColor(.31f,.33f,.42f),FLinearColor::White,Lift);
        if(Art.IsValidIndex(C) && Art[C])DrawTexture(Art[C],L,T,154*K,200*K,0,0,1,1,Tint);
        Text(FString::Printf(TEXT("%d"),Seed::Cost[C]),L+21*K,T+12*K,22*K/S,Milk,true);
        Text(Cards[C],Mid,T+145*K,20*K/S,Ok || Lift>.2f?Milk:0xb3bed3,true);
        Text(FString::Printf(TEXT("%d   /   %s"),C+1,(Match.used[0]&(1<<C))?TEXT("SPENT"):Ok?TEXT("BESTOW"):TEXT("LOCKED")),Mid,T+175*K,13*K/S,Hue[C],true);
    }
    // Preview only immediate effects. Future social encounters remain uncertain.
    FString Detail;
    bool FirstLight=Town.hearthAge>=0 && Town.hearthAge<100 && Town.lastGift==Seed::Fire && !Town.burn && !Match.town[0].burn;
    bool ShowGift=Match.tick-Match.lastTime<80;
    if(Opening && ShowGift && Match.lastMaker==1 && Hover<0 && !WorldIndex)
    {
        Panel(Right,157*S,322,38);
        Text(FString::Printf(TEXT("Vesper   /   %s   /   %s"),Cards[Match.lastCard],Names[Match.lastWorld]),Right+16*S,165*S,17,Rose);
        ShowGift=false;
    }
    if(Match.winner<0 && Hover<0 && FirstLight && Match.lastWorld==WorldIndex && Match.lastMaker==0)
    {
        float Rise=FMath::Clamp(float(Town.hearthAge)/8.f,0.f,1.f);
        float T=((Citizen<0?160:286)+(Town.veiled?44:0))*S+12*S*(1-Rise);
        Panel(28*S,T,325,43);
        Text(TEXT("+1"),62*S,T+5*S,25+5*(1-Rise),Gold,true);
        Text(TEXT("food per grain delivery"),91*S,T+9*S,19,Milk);
    }
    else if(Match.winner<0 && (Hover>=0 || ShowGift || (Opening && WorldIndex) || Match.town[0].burn))
    {
        FString Message=TEXT("TAB   Return to Luma for fire");
        if(Hover>=0)
        {
            const auto Result=Match.preview(WorldIndex,Hover);
            Message=FString(Names[WorldIndex])+TEXT("   /   ");
            if(!Result.legal)
            {
                if(Match.used[0]&(1<<Hover))Message+=TEXT("Already played. Refreshes at the next return.");
                else if(Town.veiled && (Hover==Seed::Veil || Hover==Seed::Chorus))
                    Message+=Match.town[1-WorldIndex].veiled?TEXT("Both worlds are shielded until the next return."):
                        TEXT("Moon Veil is active here. Try the other world.");
                else Message+=FString::Printf(TEXT("Requires %d power. Wait for the Herald."),Seed::Cost[Hover]);
            }
            else
            {
                switch(Hover)
                {
                case Seed::Fire:
                    if(!Town.ready())Message+=TEXT("Wildfire! Rescue within 8s or lose a home and food.");
                    else Message+=FString::Printf(TEXT("%s    +%d ideas"),Town.fire?TEXT("Festival"):TEXT("First hearth"),Result.ideas);
                    break;
                case Seed::Rain:
                    Message+=FString::Printf(TEXT("%s    +%d food    Damp for 30s"),Town.burn?TEXT("Rescue the hearth"):TEXT("Water the fields"),Result.food);
                    break;
                case Seed::Compass:
                    Message+=FString::Printf(TEXT("+%d ideas    +%d timber    %s"),Result.ideas,Result.timber,
                        Result.need>3?TEXT("Slowed by dependence"):TEXT("Full discovery"));
                    break;
                case Seed::Chorus:
                    Message+=Town.fire?TEXT("Chorus at the hearth"):TEXT("Chorus in the square");
                    break;
                case Seed::Veil:
                    Message+=TEXT("Block both Makers' card conversions until the next return.");
                    break;
                }
                Detail=FString::Printf(TEXT("Power left  %d      Dependence  %d/6"),Result.power,Result.need);
                if(Hover!=Seed::Compass && Hover!=Seed::Veil)
                    Detail+=Town.veiled?FString(TEXT("      Faith protected")):
                        FString::Printf(TEXT("      You  +%d      Vesper  %d"),Result.gained,-Result.displaced);
            }
        }
        else if(ShowGift)Message=FString::Printf(TEXT("%s gave %s to %s"),Match.lastMaker?TEXT("Vesper"):TEXT("You"),Cards[Match.lastCard],Names[Match.lastWorld]);
        if(Match.town[0].burn && !(Hover==Seed::Rain && WorldIndex==0 && Match.available(0,Seed::Rain)))
        {
            Detail.Reset();
            Message=FString::Printf(TEXT("Luma burns   /   %s   /   %ds"),Counter(Seed::Rain,Match.town[0].burn),(Match.town[0].burn+19)/20);
        }
        float PeakLift=0;
        for(float Lift:CardLift)PeakLift=FMath::Max(PeakLift,Lift);
        float Top=Y-(Hover>=0?373:FMath::Max(258.f,242.f+PeakLift*136.f))*S;
        if(!Detail.IsEmpty())Top-=26*S;
        Panel(X-325*S,Top,650,Detail.IsEmpty()?38:64);
        if(!Detail.IsEmpty())Text(Detail,X,Top+34*S,17,Teal,true);
        Text(Message,X,Top+8*S,18,Milk,true);
    }
    if(Town.veiled)
    {
        Panel(28*S, Citizen<0?160*S:286*S,325,36);
        Text(TEXT("Moon Veil   /   Faith protected"),44*S,Citizen<0?167*S:293*S,18,0xbbaaff);
    }
    if(Match.omen>=0 && Match.winner<0)
    {
        Panel(X-208*S,113*S,416,64);
        Text(FString::Printf(TEXT("Vesper   /   %s   /   Luma   /   %ds"),Cards[Match.omen],(Match.omenAt-Match.tick+19)/20),X,121*S,19,Rose,true);
        const TCHAR* Hint=Counter(Match.omen==Seed::Fire?Seed::Rain:Seed::Veil,Match.omenAt-Match.tick);
        if(Match.omen==Seed::Fire)
        {
            if(Match.town[0].houses>=5 || Match.town[0].wet>Match.omenAt-Match.tick)
                Hint=Match.town[0].veiled?TEXT("Safe fire. Faith is protected."):TEXT("Vesper may win followers.");
            else if(!WorldIndex && Match.available(0,Seed::Rain))Hint=TEXT("2   Prepare now or rescue later.");
        }
        Text(Hint,X,149*S,16,Milk,true);
    }
    if(Match.streak[1] && Match.winner<0)
    {
        int BreakCount=Match.concordMargin(1);
        Panel(Right,157*S,322,70);
        Text(TEXT("VESPER   /   Concord watch"),Right+16*S,167*S,17,Rose);
        Text(Match.town[0].veiled && Match.town[1].veiled && BreakCount>0?
            FString(TEXT("Both worlds resist conversion.")):BreakCount>0?FString::Printf(TEXT("Win over %d of Vesper's on Luma"),BreakCount):FString(TEXT("Concord broken. Hold until the bell.")),Right+16*S,194*S,16);
    }
    Panel(19*S,Y-125*S,355,108);
    Panel(Right+42*S,Y-125*S,280,108);
    Text(Muted?TEXT("G   Rules       M   Muted"):TEXT("G   Rules       M   Audio on"),Right+64*S,Y-111*S,18,Gold);
    Text(TEXT("TAB   World      C   Follow citizen"),32*S,Y-111*S,18,Gold);
    Text(TEXT("Wheel    Zoom      A / D    Orbit"),32*S,Y-81*S,16);
    Text(TEXT("O   Sky     P   Planet     V   Village     B   Street"),32*S,Y-52*S,15);
    Text(TEXT("SPACE   Pause       F   Speed"),Right+64*S,Y-81*S,16);
    Text(TEXT("H   Hide UI       R   Restart"),Right+64*S,Y-52*S,16);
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
        Text(TEXT("C   Next citizen     V   Leave"),44*S,248*S,16,Gold);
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
        Panel(X-302*S,Y*.4f,604,130);
        Text(Match.winner?TEXT("Vesper inherits the seed"):TEXT("Your people inherit the seed"),X,Y*.4f+19*S,34,Gold,true);
        Text(Match.route==1?TEXT("Concord"):Match.route==2?TEXT("Invention"):TEXT("Legacy"),X,Y*.4f+66*S,22,Milk,true);
        Text(TEXT("R    Begin another sky"),X,Y*.4f+99*S,16,Teal,true);
    }
}
