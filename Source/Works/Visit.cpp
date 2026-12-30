#include "Visit.h"
#include "Materials/Material.h"
#include "Materials/MaterialExpression.h"
#include "Materials/MaterialExpressionConstant.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "Engine/StaticMesh.h"
#include "Components/StaticMeshComponent.h"
#include "Camera/CameraTypes.h"
#include "Engine/Engine.h"
#include "UnrealClient.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/KismetSystemLibrary.h"

void UWorksStudio::SetRipples(UMaterial* Material,UMaterialExpression* Node){
#if WITH_EDITOR
 if(Material && Node) {Material->Modify(); Material->GetEditorOnlyData()->WorldPositionOffset.Connect(0,Node); Material->PostEditChange();}
#endif
}
void UWorksStudio::SetVarnish(UMaterial* Material){
#if WITH_EDITOR
 if(!Material)return;
 Material->Modify();
 for(int I=0;I<2;++I){
 UMaterialExpressionConstant* Const=NewObject<UMaterialExpressionConstant>(Material);
 Const->R=I==0?.81f:.183f; Const->MaterialExpressionEditorX=-315;Const->MaterialExpressionEditorY=705+I*108;
 Material->GetExpressionCollection().AddExpression(Const);
 if(I==0)Material->GetEditorOnlyData()->ClearCoat.Connect(0,Const);
 else Material->GetEditorOnlyData()->ClearCoatRoughness.Connect(0,Const);
 }
 Material->PostEditChange();
#endif
}
AWorksMode::AWorksMode(){DefaultPawnClass=AVisitor::StaticClass();}
AVisitor::AVisitor(){
 PrimaryActorTick.bCanEverTick=true;
 RootComponent=CreateDefaultSubobject<USceneComponent>(TEXT("VisitorRoot"));
 for(int I=0;I<6;I++){
  UStaticMeshComponent* M=CreateDefaultSubobject<UStaticMeshComponent>(*FString::Printf(TEXT("Car%d"),I));
  M->SetupAttachment(RootComponent);M->SetCollisionEnabled(ECollisionEnabled::NoCollision);
  M->SetVisibility(false);M->SetCanEverAffectNavigation(false);Car.Add(M);
 }
}
void AVisitor::BeginPlay(){
 Super::BeginPlay();
 Testing=FParse::Param(FCommandLine::Get(),TEXT("SteelTest"));
 for(int I=0;I<6;I++){
  auto M=Car[I];FString Path=I==0?TEXT("Coachwork_SUV5"):I==1?TEXT("Details_TrimV12"):TEXT("Fleet_Wheel2");
  M->SetStaticMesh(LoadObject<UStaticMesh>(nullptr,*FString::Printf(TEXT("/Game/Quarter/Mesh/%s.%s"),*Path,*Path)));
  if(I<2)M->SetRelativeLocation(FVector(0,0,I==0?94.2:65.48));
  else{
   M->SetRelativeScale3D(FVector(1.057));M->SetRelativeLocation(FVector(I>3?139.5:-139.5,I%2?82.1:-82.1,35.515));
  }
 }
 JumpStation(0);
 UE_LOG(LogTemp,Display,TEXT("Steel live. Inspection car %d"),Car[0]->GetStaticMesh()!=nullptr);
}
double AVisitor::Ground(FVector P)const{
 double H=-.0016*P.Y+8;
 FHitResult Hit;
 if(GetWorld()->LineTraceSingleByChannel(Hit,FVector(P.X,P.Y,H+100),FVector(P.X,P.Y,H-30),ECC_Visibility,FCollisionQueryParams(NAME_None,true,this)))return Hit.ImpactPoint.Z;
 return H;
}
void AVisitor::Change(int Id){
 Mode=Id;Speed=0;Steer=0;Heading=Az;
 for(auto M:Car)M->SetVisibility(Mode==1);
 FVector P=GetActorLocation();
 if(Mode==2){P.Z=FMath::Max(P.Z+5300.,7700.);Pitch=-32;}
 else{P.Z=Ground(P);Pitch=Mode==1?-12:3;}
 SetActorLocation(P);SetActorRotation(FRotator(0,Heading,0));
 UE_LOG(LogTemp,Display,TEXT("STEEL MODE %d xyz %s"),Mode,*P.ToString());
}
void AVisitor::JumpStation(int Id){
 const FVector V[]={{558,423,0},{666,462.91,0},{-255,464,35},{354,62.25,0},{302,438,0},{678,-453,0},{768,471,0},{700,1110,0},{0,0,0}};
 const float Y[]={-90,180,-119.8f,-146,-115,-153,-171,-134,-90};
 Az=Y[Id];SetActorLocation(V[Id]*100);
 Change(Id==1?1:Id==2||Id>=7?2:0);
 if(Id==0)Pitch=8;
 if(Id==2){SetActorLocation(V[Id]*100);Pitch=-1.5;}
 if(Id==3)Pitch=-1.3;
 if(Id==4)Pitch=0;
 if(Id==5)Pitch=4;
 if(Id==6)Pitch=4;
 if(Id>=7){SetActorLocation(Id==8?FVector(0,0,302000):FVector(98600,124500,49200));Pitch=Id==8?-89.8:-17;Az=Id==8?0:-128;}
}
void AVisitor::Tick(float Dt){
 Super::Tick(Dt);
 APlayerController* PC=Cast<APlayerController>(GetController());if(!PC)return;
 auto K=[PC](FKey A){return PC->IsInputKeyDown(A)?1.f:0.f;};
 auto J=[PC](FKey A){return PC->WasInputKeyJustPressed(A);};
 float X=K(EKeys::W)-K(EKeys::S),Y=K(EKeys::D)-K(EKeys::A),Z=K(EKeys::E)-K(EKeys::Q);
 if(J(EKeys::One)||J(EKeys::R))JumpStation(0);
 if(J(EKeys::Two))JumpStation(1);
 if(J(EKeys::Three))JumpStation(2);
 if(J(EKeys::Four))JumpStation(3);
 if(J(EKeys::Five))JumpStation(4);
 if(J(EKeys::Six))JumpStation(5);
 if(J(EKeys::Seven))JumpStation(6);
 if(J(EKeys::Eight))JumpStation(7);
 if(J(EKeys::Nine))JumpStation(8);
 if(J(EKeys::V)){if(Mode==1)Change(0);else JumpStation(1);}
 if(J(EKeys::F)){if(Mode!=2)Change(2);else Change(0);}
 if(Testing){
  Clock+=Dt;
  if(Clock>=2.5f*(Step+1)&&Step<14){
   UE_LOG(LogTemp,Display,TEXT("STEEL TEST %d mode %d xyz %s speed %.2f"),Step,Mode,*GetActorLocation().ToString(),Speed);
   FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("D:/YuBei/QianSteel/Review/Test%02d.png"),Step),false,false);
   ++Step;
  }
  if(Step==1)X=1;
  if(Clock-2.5f*Step>.22f){
  if(Step==2 && Mode==0)JumpStation(1);
  if(Step==3||Step==4)X=1;
  if(Step>=5 && Step<12){
   static int Prev=-1;
   if(Prev!=Step){Prev=Step;JumpStation(Step-3);}
  }
  if(Step==12 && Mode!=0)JumpStation(3);
  }
  if(Step==14 && Clock>36)UKismetSystemLibrary::QuitGame(this,PC,EQuitPreference::Quit,false);
 }
 Dt=FMath::Min(.066f,Dt);
 float DX,DY;PC->GetInputMouseDelta(DX,DY);
 Pitch=FMath::Clamp(Pitch+DY*.115f,-89.8f,84.f);
 Az+=DX*.115f;
 FVector P=GetActorLocation(),M;
 if(Mode==2){
  const double Sp=K(EKeys::LeftShift)?23500:K(EKeys::LeftControl)?830:4470;
  M=(FRotator(Pitch,Az,0).Vector()*X+FRotator(0,Az+90,0).Vector()*Y+FVector::UpVector*Z)*Sp*Dt;
  P+=M;P.Z=FMath::Clamp(P.Z,Ground(P)+120.,370000.);
 }else{
  if(Mode==1){
   const float Goal=X>0?1560:X<0?-550:0;
   Speed=FMath::FInterpConstantTo(Speed,K(EKeys::SpaceBar)?0:Goal,Dt,K(EKeys::SpaceBar)?1230:X==0?220:Speed*X<0?740:340);
   Steer=FMath::FInterpTo(Steer,Y*(30-FMath::Abs(Speed)*.012f),Dt,6);
   float Turn=FMath::RadiansToDegrees(FMath::Tan(FMath::DegreesToRadians(Steer))*Speed/279)*Dt;
   Heading+=Turn;Az+=Turn;
   if(FMath::Abs(Speed)>12 && FMath::Abs(DX)<.01)Az+=FMath::FindDeltaAngleDegrees(Az,Heading)*FMath::Min(Dt*3.f,1.f);
   M=FRotator(0,Heading,0).Vector()*Speed*Dt;
   for(int I=2;I<6;I++)Car[I]->SetRelativeRotation(FRotator(Travel*(I%2?-1:1),(I%2?180:0)+(I>3?Steer:0),0));
  }else{
   Heading=Az;
   M=(FRotator(0,Az,0).Vector()*X+FRotator(0,Az+90,0).Vector()*Y).GetSafeNormal()*(K(EKeys::LeftShift)?660:250)*Dt;
  }
  FHitResult Hit;auto Params=FCollisionQueryParams(NAME_None,true,this);
  const auto Shape=Mode==1?FCollisionShape::MakeBox(FVector(235,92,57)):FCollisionShape::MakeCapsule(30,66);
  FVector A=P+FVector(0,0,Mode==1?96:107);
  if(M.SizeSquared()>.001 && GetWorld()->SweepSingleByChannel(Hit,A,A+M,FRotator(0,Heading,0).Quaternion(),ECC_Visibility,Shape,Params)){
   if(Mode==1){Speed=0;M=FVector::ZeroVector;}else M*=FMath::Max(0.,double(Hit.Time)-.02);
  }
  FVector Trial=P+M;
  FHitResult Below;
  auto H=-.0016*Trial.Y+8;
  if(GetWorld()->LineTraceSingleByChannel(Below,FVector(Trial.X,Trial.Y,H+100),FVector(Trial.X,Trial.Y,H-39),ECC_Visibility,Params)){
   const double Height=Below.ImpactPoint.Z;
   if(FMath::Abs(Height-P.Z)<=(Mode==0?39.:22.)){P=Trial; P.Z=Height;Travel+=Speed*Dt*1.616;}
   else Speed=0;
  }else Speed=0;
 }
 P.X=FMath::Clamp(P.X,-111000.,111000.);P.Y=FMath::Clamp(P.Y,-145000.,145000.);
 SetActorLocationAndRotation(P,FRotator(0,Heading,0));PC->SetControlRotation(FRotator(Pitch,Az,0));
}
void AVisitor::CalcCamera(float Dt,FMinimalViewInfo& Out){
 Out.Rotation=FRotator(Pitch,Az,0);Out.FOV=Mode==1?76:Mode==2?72:83;
 Out.Location=GetActorLocation()+FVector(0,0,Mode==2?0:Mode==0?164:148);
 if(Mode==1){
  FVector End=Out.Location-Out.Rotation.Vector()*Len;FHitResult Hit;
  if(GetWorld()->LineTraceSingleByChannel(Hit,Out.Location,End,ECC_Visibility,FCollisionQueryParams(NAME_None,true,this)))End=Hit.Location+Out.Rotation.Vector()*23;
  Out.Location=End;
 }
}

