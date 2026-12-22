#pragma once

#include "CoreMinimal.h"
#include "Obstacles/ObstacleBase.h"
#include "JackOLanternObstacle.generated.h"

UCLASS(Blueprintable, BlueprintType)
class WITCHCOVENRUN_API AJackOLanternObstacle : public AObstacleBase
{
    GENERATED_BODY()

public:
    AJackOLanternObstacle();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

protected:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pumpkin")
    bool bIsGiant = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pumpkin")
    float PulseFrequency = 1.5f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pumpkin")
    float PulseAmplitude = 0.1f;
};