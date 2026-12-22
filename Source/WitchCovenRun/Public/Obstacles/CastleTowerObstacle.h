#pragma once

#include "CoreMinimal.h"
#include "Obstacles/ObstacleBase.h"
#include "CastleTowerObstacle.generated.h"

class UArrowComponent;

UCLASS(Blueprintable, BlueprintType)
class WITCHCOVENRUN_API ACastleTowerObstacle : public AObstacleBase
{
    GENERATED_BODY()

public:
    ACastleTowerObstacle();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable, Category = "Obstacle")
    void SetTowerHeight(int32 Height);

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<UArrowComponent> TopMarker;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tower")
    int32 TowerSegments = 3;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tower")
    bool bHasGap = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tower")
    float GapSize = 200.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tower")
    float GapPosition = 0.0f; // 0.0 to 1.0
};