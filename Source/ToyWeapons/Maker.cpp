#include "Maker.h"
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
const TCHAR* Cards[]={TEXT("First Fire"),TEXT("Sweet Rain"),TEXT("Star Compass"),TEXT("The Chorus")};
constexpr uint32 Hue[]={0xff9853,0x5ce2ce,0xf6c876,0xee9dcc};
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
    Muted=Capture || FParse::Param(FCommandLine::Get(),TEXT("NoSound"));
    PlayerOwner->bShowMouseCursor=true;
    PlayerOwner->SetInputMode(FInputModeGameAndUI().SetHideCursorDuringCapture(false));
    for(int I=0;I<3;++I)
    {
        auto* Light=NewObject<UDirectionalLightComponent>(Scene);
        Light->SetMobility(EComponentMobility::Movable);
        Light->SetWorldRotation(FRotator(I==0?-48:I==1?-22:24,I==0?35:I==1?208:100,0));
        Light->SetLightColor(Dye(I==0?0xffdeb3:I==1?0x99caff:0xd799ff));
        Light->SetIntensity(I==0?5.f:I==1?2.4f:1.5f);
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
    for(int C=0;C<4;++C)
        Art.Add(FImageUtils::ImportFileAsTexture2D(FPaths::ProjectContentDir()/FString::Printf(TEXT("Illuminations/%d.png"),C)));
    Art.Add(FImageUtils::ImportFileAsTexture2D(FPaths::ProjectContentDir()/TEXT("Illuminations/Sky.png")));
    RenderScene();
    UE_LOG(LogTemp,Display,TEXT("Toy Weapons: The Last Seed ready"));
}

void AMakerHUD::Model(int Kind,uint32 Color,FVector Pos,FVector Size,FQuat Rotation,bool Glow)
{
    uint64 Id=Color+(uint64(Kind)<<24)+(uint64(Glow)<<28);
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
        auto* Base=LoadObject<UMaterialInterface>(nullptr,Color==0x010101?TEXT("/Game/Illuminations/M_Firmament.M_Firmament"):Glow?TEXT("/Game/Illuminations/M_Lantern.M_Lantern"):TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
        auto* M=UMaterialInstanceDynamic::Create(Base,Mesh);
        M->SetVectorParameterValue(TEXT("Color"),Dye(Color)*(Glow?(Color==Gold?2.6f:Color==0xff5214?1.6f:4.f):1.f));
        if(Color==0x010101)
        {
            M->SetTextureParameterValue(TEXT("Panorama"),Art[4]);
            M->SetVectorParameterValue(TEXT("Color"),FLinearColor(.52f,.52f,.63f));
        }
        Mesh->SetMaterial(0,M);Mesh->RegisterComponent();
        Batch.Component=Mesh;
    }
    Batch.Transforms.Emplace(Rotation,Pos,Size/100.);
}

void AMakerHUD::Cosmos()
{
    Model(Ball,0x010101,FVector::ZeroVector,FVector(47000),FQuat(FVector::ForwardVector,PI*.41),true);
    Model(Ball,0xffa236,FVector::ZeroVector,FVector(650),FQuat::Identity,true);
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
            Model(Ball,J==2?0xc18650:0x617099,Ring(Radius,I*2*PI/240),FVector(9),FQuat::Identity,true);
    }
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
    const auto& O=Centers[W];const auto& Q=Spins[W];
    const uint32 Roof=W?0xbb385c:0x167e90,Leaf=W?0xe98061:0x4cb398,Grass=W?0xd09965:0x77bb83;
    auto Put=[&](int K,uint32 C,FVector V,FVector S,FQuat D=FQuat::Identity,bool G=false)
    {Model(K,C,O+Q.RotateVector(V),S,Q*D,G);};
    Put(Ball,W?0x573976:0x175683,FVector::ZeroVector,FVector(880));
    FRandomStream Rand(891+W);
    for(int I=0;I<115;++I)
    {
        FVector V=Rand.VRand();
        if(V.Z>.69)continue;
        FQuat D=FQuat::FindBetweenNormals(FVector::UpVector,V);
        Put(Ball,I%2?Grass:Leaf,V*423,FVector(165,136,65),D);
        if(I%3==0)Put(Peak,I%2?Roof:Grass,V*478,FVector(88,88,130),D);
        if(I%7==0)Put(Ball,Milk,V*535,FVector(114,56,28),D);
    }
    Put(Ball,0x855642,FVector(0,0,327),FVector(728,728,220));
    Put(Drum,Grass,FVector(0,0,409),FVector(656,656,68));
    Put(Drum,0xeabd82,FVector(0,0,443),FVector(260,260,3));
    for(int I=0;I<6;++I)Put(Block,0xeabd82,Ring(171,I*PI/3,444),FVector(208,24,1),Yaw(I*PI/3));
    for(int I=0;I<80;++I)
    {
        double A=I*2.4;
        FVector P=Ring(Rand.FRandRange(267,325),A,443);
        double H=Rand.FRandRange(45,109);
        if(I%4==0 || P.X< -215)
        {
            Put(Ball,Leaf,P,FVector(76,68,34));
            continue;
        }
        Put(Drum,Wood,P+FVector(0,0,17),FVector(9,9,39));
        Put(Peak,I%3?Leaf:Roof,P+FVector(0,0,H*.63),FVector(H*.66,H*.66,H));
        Put(Peak,I%3?Grass:Leaf,P+FVector(0,0,H*.94),FVector(H*.47,H*.47,H*.76));
    }
    for(int I=0;I<200;++I)
    {
        FVector P=Ring(Rand.FRandRange(132,300),I*2.4,447);
        Put(Ball,I%4?Leaf:Gold,P,FVector(6,6,12));
    }
    for(int I=0;I<T.houses;++I)
    {
        double A=I*2.4;
        FVector P=Ring(I%2?214:165,A,445);
        FQuat D=Yaw(A);
        auto Part=[&](int K,uint32 C,double X,double Z,FVector Size,bool G=false)
        {Put(K,C,P+D.RotateVector(FVector(X,0,Z)),Size,D,G);};
        int Floors=1+int(T.ideas>70 && I%2==0)+int(T.ideas>170 && I%3==0);
        double H=Floors*42.;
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
            Part(Drum,Roof,0,F*42+38,FVector(65,65,5));
            Part(Drum,Gold,0,F*42+35,FVector(62,62,2));
            for(int J=0;J<7;++J)
            {
                if(!J && !F)continue;
                double B=A+PI+J*2*PI/7;
                Put(Block,T.fire?Gold:Ink,P+Ring(29,B,F*42+22),FVector(5,9,16),Yaw(B),T.fire);
            }
        }
        Part(Peak,Roof,0,H+24,FVector(90,90,56));
        Part(Drum,Gold,0,H+10,FVector(71,71,3));
        Part(Peak,Leaf,0,H+37,FVector(68,68,44));
        Part(Drum,Wood,0,H+54,FVector(3,3,28));
        Part(Ball,Gold,0,H+70,FVector(10),T.fire);
        if(Floors>1)
        {
            // Twin pennants move in the same breeze as the grain.
            for(int J=0;J<5;++J)
                Put(Block,W?Rose:Teal,P+FVector(3+J*5,3*sin(Time*3+J),H+62),FVector(6,2,12-J));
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
    if(T.houses>=5)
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
    for(int I=0;I<12;++I) Put(Ball,Wood,Ring(28,I*PI/6,449),FVector(16,14,12));
    bool Lit=T.fire || T.burn;
    Fires[W]->SetWorldLocation(O+FVector(0,0,490));
    Fires[W]->SetIntensity(Lit?1450+290*sin(Time*12):0);
    if(Lit)
    {
        for(int I=0;I<9;++I)
        {
            double H=(26+13*sin(Time*8+I))*(T.burn?3:1);
            FVector Foot=Ring(11,I*2.4,450);
            Put(Ball,I%2?0xff5214:Gold,Foot+FVector(0,0,H*.3),FVector(16,16,H*.72),FQuat::Identity,true);
            Put(Peak,I%2?0xff5214:Gold,Foot+FVector(0,0,H*.8),FVector(15,15,H),FQuat(FVector::RightVector,.2*sin(Time*4+I)),true);
        }
        for(int I=0;I<25;++I)
        {
            double U=fmod(I*.133+Time*.59,1.);
            Put(Ball,Gold,Ring(9+U*18,I*2.4+Time*3,470+U*106),FVector(4-U*3),FQuat::Identity,true);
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
            Put(Drum,Wood,Post+FVector(0,0,13),FVector(3,3,26));
            Put(Ball,Gold,Post+FVector(0,0,28),FVector(7,7,11),FQuat::Identity,true);
            Put(Peak,Roof,Post+FVector(0,0,35),FVector(13,13,6));
        }
    }
    if(T.pulse>0)
    {
        double U=1-T.pulse/80.;
        for(int I=0;I<65;++I)
            Put(Ball,Hue[T.lastGift],Ring(300*U,2*PI*I/65,448+350*(1-U)*(1-U)),FVector(10-8*U),FQuat::Identity,true);
    }
    for(int I=0;I<T.population;++I)
    {
        const auto& P=T.people[I];
        double Step=P.rest?0:sin(P.walk*.105);
        FVector Base(P.x,P.y,445+fabs(Step)*1.8);
        FQuat D=Yaw(P.heading);
        auto Limb=[&](uint32 C,double X,double Y,double Z,FVector S)
        {Put(Ball,C,Base+D.RotateVector(FVector(X,Y,Z)),S,D);};
        uint32 Cloth=P.faith<0?Gold:P.faith?Rose:Teal;
        for(int S:{-1,1})
        {
            Limb(Ink,Step*S*4,S*3.5,4,FVector(7,5,9));
            Limb(Cloth,-Step*S*4,S*8,15,FVector(6,6,11));
        }
        Limb(Cloth,0,0,14,FVector(16,17,19));
        Limb(Milk,0,0,22,FVector(18,18,5));
        Limb(Cloth,0,0,31,FVector(24,24,24));
        Limb(Ink,6,0,30,FVector(17,22,17));
        for(int S:{-1,1})Limb(Milk,14,S*4.2,31,FVector(3.5,3,5.5));
        // Petal ears, glowing eyes and a sprung seed on the hood.
        for(int Side:{-1,1})
        {
            Limb(Cloth,-1,Side*8,39,FVector(7,6,11));
            Limb(0xfe997f,12,Side*7,28,FVector(2,4,2));
        }
        Limb(Gold,-3+Step,0,44,FVector(6));
        Limb(Cloth,-8,Step*2,20,FVector(14,16,4));
        Limb(Cloth,-15,Step*3,18,FVector(8,7,3));
        if(P.carrying)Limb(Wood,-10,0,16,FVector(9,19,12));
    }
}


void AMakerHUD::Focus(int Level)
{
    Citizen=-1;
    Zoom=FMath::Clamp(Level,0,3);
}
void AMakerHUD::RenderScene()
{
    for(auto& Pair:Batches) Pair.Value.Transforms.Reset();
    Cosmos();
    for(auto& Pair:Batches)
    {
        auto& B=Pair.Value;
        if(B.Component->GetInstanceCount()!=B.Transforms.Num())
        {
            B.Component->ClearInstances();
            if(B.Transforms.Num()) B.Component->AddInstances(B.Transforms,false,false,false);
        }
        else if(B.Transforms.Num()) B.Component->BatchUpdateInstancesTransforms(0,B.Transforms,false,true,true);
    }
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
    case 0:Target=FVector(-450,0,0);Dest=FVector(-3400,0,15000);break;
    case 1:Target=Center+FVector(0,0,-55);Dest=Center+Ring(2430,A,1870);break;
    case 2:Target.Z=397;Dest=Center+Ring(785,A,1020);break;
    default:Target.Z=462;Dest=Center+Ring(213,A,537);break;
    }
    if(Citizen>=0)
    {
        const auto& P=Match.town[WorldIndex].people[Citizen];
        Target=Center+Spins[WorldIndex].RotateVector(FVector(P.x,P.y,460));
        Dest=Target+Ring(120,A,116);
    }
    Dest=Target+(Dest-Target)*Margin;
    double Blend=FirstView?1:1-exp(-4.8*GetWorld()->GetDeltaSeconds());
    FirstView=false;
    Eye=FMath::Lerp(Eye,Dest,Blend);Look=FMath::Lerp(Look,Target,Blend);
    Camera->SetActorLocationAndRotation(Eye,(Look-Eye).Rotation());
    Key->SetIntensity(float(2.35+2.1*cos(Time*.137)));
}
void AMakerHUD::Controls(float Dt)
{
    auto Press=[&](FKey K){return PlayerOwner->WasInputKeyJustPressed(K);};
    if(Press(EKeys::Escape)){UKismetSystemLibrary::QuitGame(this,PlayerOwner,EQuitPreference::Quit,false);return;}
    if(Press(EKeys::M))Muted=!Muted;
    if(Press(EKeys::G)){Guide=!Guide;Hide=false;Hover=-1;}
    if(Guide)return;
    if(Press(EKeys::R)){Match=Seed::Duel();Bank=0;Paused=false;Speed=1;Focus(2);WorldIndex=0;Angle=0;}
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
    const FKey Keys[]={EKeys::One,EKeys::Two,EKeys::Three,EKeys::Four};
    for(int C=0;C<4;++C)
        if(Press(Keys[C]) || (Hover==C && Press(EKeys::LeftMouseButton)))
            if(Match.play(0,WorldIndex,C))Chime(C);
}
void AMakerHUD::Chime(int Phrase)
{
    if(Muted)return;
    // Strike three damped glass partials with a soft attack and a staggered fifth.
    constexpr int Rate=24000;
    constexpr double Notes[]={293.66,392.,440.,523.25,587.33,220.};
    TArray<int16> PCM;
    PCM.SetNumUninitialized(Rate*2);
    for(int I=0;I<PCM.Num();++I)
    {
        double Sample=0;
        for(int J=0;J<3;++J)
        {
            double T=double(I)/Rate-.115*J;
            if(T<=0)continue;
            double Phase=T*2*PI*Notes[Phrase]*(J==0?1.:J==1?1.5:2.);
            Sample+=sin(Phase)*exp(-3*T)*(1-exp(-95*T))+.14*sin(Phase*2.012)*exp(-9*T);
        }
        PCM[I]=int16(Sample*2600);
    }
    USoundWaveProcedural* Bell=NewObject<USoundWaveProcedural>();
    Bell->SetSampleRate(Rate);
    Bell->NumChannels=1;
    Bell->Duration=2.f;
    Bell->QueueAudio(reinterpret_cast<const uint8*>(PCM.GetData()),PCM.Num()*sizeof(int16));
    if(auto* Sound=UGameplayStatics::SpawnSound2D(this,Bell))
        Sound->FadeOut(2.f,0.f);
}
void AMakerHUD::Showcase()
{
    if(ViewTime<4+Shot*2)return;
    const TCHAR* Shots[]={TEXT("Village"),TEXT("Hearth"),TEXT("Planet"),TEXT("System"),TEXT("City")};
    if(Shot>=15){UKismetSystemLibrary::QuitGame(this,PlayerOwner,EQuitPreference::Quit,false);return;}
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
    ++Shot;
}
void AMakerHUD::Tick(float Dt)
{
    Super::Tick(Dt);
    if(!Camera)return;
    ViewTime+=FMath::Min(Dt,.1f);
    Controls(Dt);
    if(Capture)Showcase();
    if(!Paused && !Guide && Match.winner<0)
    {
        Bank+=FMath::Min(.25f,Dt)*Speed;
        while(Bank>=.05 && Match.winner<0)
        {
            Match.step();Bank-=.05;
            if(Match.tick%Seed::Period==0) Chime(4);
            if(Match.lastTime==Match.tick && Match.lastMaker==1) Chime(5);
        }
    }
    if((Paused || Guide || Match.winner>=0) && Time==Match.tick*.05+Bank && Match.lastTime!=Match.tick)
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
    if(Hide || !Canvas)return;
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
            TEXT("Use each card once per orbit. Tab changes the recipient of your gifts."),
            TEXT("Dry brush catches fire. Send rain within 8 seconds or lose a home and food."),
            TEXT("Five homes unlock masonry. Relight a safe hearth for a festival."),
            TEXT("A teal hood follows you. Rose follows Vesper. Gold is undecided."),
            TEXT("CONCORD   /   Hold 70% of all people, including 4 abroad, for two returns."),
            TEXT("INVENTION   /   Reach 300 ideas. Let people work without gifts for faster study."),
            TEXT("LEGACY   /   At orbit 10 or simultaneous invention, ideas + 5 per home"),
            TEXT("and 3 per follower decide succession. Both worlds live on.")};
        for(int I=0;I<9;++I) Text(Lines[I],X-381*S,T+(143+I*34)*S,19,I==0 || I==5 || I==6 || I==7?Gold:Milk);
        Text(TEXT("G    Return to the sky             M    Toggle chimes"),X,T+481*S,20,Teal,true);
        return;
    }
    const auto& Town=Match.town[WorldIndex];
    Panel(28*S,28*S,325,121);
    Text(FString::Printf(TEXT("%s   /   %s"),Names[WorldIndex],WorldIndex?TEXT("VESPER"):TEXT("YOUR WORLD")),44*S,39*S,24,WorldIndex?Rose:Teal);
    Text(FString::Printf(TEXT("%d people    %d homes    %d food"),Town.population,Town.houses,Town.food),44*S,73*S,18);
    Text(FString::Printf(TEXT("%d ideas / 300     %d follow you"),Town.ideas,Town.followers(0)),44*S,99*S,18);
    Text(Town.burn?FString::Printf(TEXT("Wildfire!   Send rain in %ds"),(Town.burn+19)/20):Town.wet?FString::Printf(TEXT("Damp for %ds   /   Safe for fire"),(Town.wet+19)/20):Town.ready()?TEXT("Masonry   /   Safe for fire"):TEXT("Dry brush   /   Fire will spread"),44*S,122*S,16,Town.burn?Rose:Gold);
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
    for(int C=0;C<4;++C)
    {
        float L=X+(C-2)*164*S+5*S;
        bool Over=!Capture && MX>L && MX<L+154*S && MY>Y-222*S && MY<Y-12*S;
        if(Over) Hover=C;
        float T=Y-(Over?241:218)*S;
        bool Ok=Match.available(0,C);
        Panel(L,T,154,200);
        if(Art.IsValidIndex(C) && Art[C])DrawTexture(Art[C],L,T,154*S,200*S,0,0,1,1,Ok?FLinearColor::White:FLinearColor(.26f,.3f,.38f));
        Text(FString::Printf(TEXT("%d"),Seed::Cost[C]),L+21*S,T+12*S,22,Milk,true);
        Text(Cards[C],L+77*S,T+145*S,20,Ok?Milk:0x8991a6,true);
        Text(FString::Printf(TEXT("%d   /   %s"),C+1,(Match.used[0]&(1<<C))?TEXT("SPENT"):Ok?TEXT("BESTOW"):TEXT("LOCKED")),L+77*S,T+175*S,13,Hue[C],true);
    }
    const TCHAR* Hints[]={!Town.ready()?TEXT("Wildfire! Send rain within 8s or lose a home."):Town.fire?TEXT("Festival: win 7 followers and 2 ideas."):TEXT("Warmth, cooking, 2 followers and 8 ideas."),TEXT("Water crops for 30s. Rescue a fire to win 3 followers."),Town.need>1?TEXT("Dependence: 10 ideas and 4 timber. Wait to recover."):TEXT("Gain 4 timber and 22 ideas."),TEXT("Convert 3 people, or 5 around a lit hearth.")};
    if(Hover>=0 || Match.tick-Match.lastTime<80 || Match.tick<160 || Match.town[0].burn)
    {
        FString Message=TEXT("Give Luma fire while the soil is damp.    [1]");
        if(Hover>=0)Message=FString(Names[WorldIndex])+TEXT("   /   ")+Hints[Hover];
        else if(Match.lastMaker>=0)Message=FString::Printf(TEXT("%s gave %s to %s"),Match.lastMaker?TEXT("Vesper"):TEXT("You"),Cards[Match.lastCard],Names[Match.lastWorld]);
        if(Match.town[0].burn)
            Message=FString::Printf(TEXT("Luma burns!   %s    %ds left"),WorldIndex?TEXT("Tab to Luma, then 2 for rain"):Match.available(0,Seed::Rain)?TEXT("Press 2 to save the hearth"):TEXT("Rain unavailable"),(Match.town[0].burn+19)/20);
        Panel(X-321*S,Y-290*S,642,38);
        Text(Message,X,Y-282*S,18,Milk,true);
    }
    Panel(19*S,Y-125*S,355,108);
    Panel(Right+42*S,Y-125*S,280,108);
    Text(TEXT("G   Rules       M   Chimes"),Right+64*S,Y-111*S,18,Gold);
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
            P.task==Seed::Task::Pray?TEXT("Visiting the hearth"):P.carrying?TEXT("Carrying supplies"):TEXT("Returning to the square");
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
                float L=float(Screen.X)-49*S,T=float(Screen.Y)-82*S;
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





