#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/GameModeBase.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Visit.generated.h"

UCLASS()
class WORKS_API UWorksStudio : public UBlueprintFunctionLibrary
{
 GENERATED_BODY()
public:
 UFUNCTION(BlueprintCallable,Category="Steel")
 static void SetRipples(class UMaterial* Material,class UMaterialExpression* Node);
 UFUNCTION(BlueprintCallable,Category="Steel")
 static void SetVarnish(class UMaterial* Material);
};

UCLASS()
class WORKS_API AVisitor : public APawn
{
 GENERATED_BODY()
public:
 AVisitor();
 virtual void BeginPlay() override;
 virtual void Tick(float Dt) override;
 virtual void CalcCamera(float Dt, struct FMinimalViewInfo& Out) override;
 UPROPERTY() TArray<TObjectPtr<class UStaticMeshComponent>> Car;
 int Mode=0;
 float Heading=-90,Az=-90,Pitch=6,Speed=0,Steer=0,Travel=0,Clock=0,Len=810;
 bool Testing=false;
 int Step=0;
 void Change(int Id);
 void JumpStation(int Id);
 double Ground(FVector P) const;
};

UCLASS()
class WORKS_API AWorksMode : public AGameModeBase
{
 GENERATED_BODY()
public:
 AWorksMode();
};
