#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BroomComponent.generated.h"

class UPaperFlipbookComponent;
class UNiagaraComponent;
class UAudioComponent;

UENUM(BlueprintType)
enum class EBroomStyle : uint8
{
    Default,
    Swift,
    Golden,
    Phantom,
    Starfall
};

USTRUCT(BlueprintType)
struct FBroomData
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Broom")
    EBroomStyle Style = EBroomStyle::Default;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Broom")
    TObjectPtr<UPaperFlipbook> IdleFlipbook;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Broom")
    TObjectPtr<UPaperFlipbook> FlyFlipbook;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Broom")
    TObjectPtr<UPaperFlipbook> DashFlipbook;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Broom")
    TObjectPtr<UNiagaraComponent> TrailEffect;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Broom")
    TObjectPtr<UAudioComponent> FlySound;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Broom")
    FLinearColor TrailColor = FLinearColor::White;
};

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class WITCHCOVENRUN_API UBroomComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UBroomComponent();

    virtual void BeginPlay() override;

    UFUNCTION(BlueprintCallable, Category = "Broom")
    void SetBroomStyle(int32 StyleIndex);

    UFUNCTION(BlueprintCallable, Category = "Broom")
    void ActivateDashEffect();

    UFUNCTION(BlueprintCallable, Category = "Broom")
    void DeactivateDashEffect();

    UFUNCTION(BlueprintCallable, Category = "Broom")
    void SetFlySpeed(float Speed);

    UFUNCTION(BlueprintPure, Category = "Broom")
    EBroomStyle GetCurrentStyle() const { return CurrentStyle; }

    UFUNCTION(BlueprintPure, Category = "Broom")
    FBroomData GetCurrentBroomData() const;

protected:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Broom")
    TArray<FBroomData> BroomStyles;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Broom")
    EBroomStyle CurrentStyle = EBroomStyle::Default;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Broom")
    TObjectPtr<UPaperFlipbookComponent> BroomFlipbook;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Broom")
    TObjectPtr<UNiagaraComponent> DashTrailEffect;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Broom")
    TObjectPtr<UAudioComponent> BroomAudio;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Broom")
    float DashEffectDuration = 0.3f;
};