#pragma once

#include "CoreMinimal.h"
#include "Obstacles/ObstacleBase.h"
#include "ScarecrowObstacle.generated.h"

UCLASS(Blueprintable, BlueprintType)
class WITCHCOVENRUN_API AScarecrowObstacle : public AObstacleBase
{
    GENERATED_BODY()

public:
    AScarecrowObstacle();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;
    virtual void UpdateMovement(float DeltaTime) override;

protected:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scarecrow")
    float SwayAmplitude = 30.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scarecrow")
    float SwayFrequency = 0.8f;

    float SwayPhase = 0.0f;
};