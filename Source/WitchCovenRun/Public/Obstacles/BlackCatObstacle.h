#pragma once

#include "CoreMinimal.h"
#include "Obstacles/ObstacleBase.h"
#include "BlackCatObstacle.generated.h"

UCLASS(Blueprintable, BlueprintType)
class WITCHCOVENRUN_API ABlackCatObstacle : public AObstacleBase
{
    GENERATED_BODY()

public:
    ABlackCatObstacle();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;
    virtual void OnPlayerHit_Implementation(AWitchCharacter* Witch) override;

protected:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cat")
    float WakeUpDistance = 300.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cat")
    float JumpForce = 800.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cat")
    float SleepAnimationSpeed = 0.5f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cat")
    bool bIsSleeping = true;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cat")
    bool bHasWoken = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
    TObjectPtr<UPaperFlipbook> SleepFlipbook;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
    TObjectPtr<UPaperFlipbook> WakeFlipbook;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
    TObjectPtr<UPaperFlipbook> JumpFlipbook;
};