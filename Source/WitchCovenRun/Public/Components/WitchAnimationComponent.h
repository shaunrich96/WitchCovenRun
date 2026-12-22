#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WitchAnimationComponent.generated.h"

class UPaperFlipbookComponent;
class UPaperFlipbook;

UENUM(BlueprintType)
enum class ECoatStyle : uint8
{
    Default,
    WarmCloak,
    FeatherCloak,
    LuckyCoat,
    MysticRobe
};

UENUM(BlueprintType)
enum class EHatStyle : uint8
{
    Default,
    WideBrim,
    Pointy,
    CatEars,
    CrownOfStars
};

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class WITCHCOVENRUN_API UWitchAnimationComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UWitchAnimationComponent();

    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

    UFUNCTION(BlueprintCallable, Category = "Animation")
    void Initialize(class AWitchCharacter* InWitch);

    UFUNCTION(BlueprintCallable, Category = "Animation")
    void UpdateFlightAnimation(float DeltaTime, float VerticalInput);

    UFUNCTION(BlueprintCallable, Category = "Animation")
    void OnStateChanged(EWitchState NewState);

    UFUNCTION(BlueprintCallable, Category = "Customization")
    void SetCoatStyle(int32 StyleIndex);

    UFUNCTION(BlueprintCallable, Category = "Customization")
    void SetHatStyle(int32 StyleIndex);

    UFUNCTION(BlueprintCallable, Category = "Customization")
    void ApplyCustomization(int32 CoatIndex, int32 HatIndex);

protected:
    UPROPERTY()
    TObjectPtr<AWitchCharacter> WitchOwner;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Animation")
    TObjectPtr<UPaperFlipbookComponent> WitchFlipbook;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Animation")
    TObjectPtr<UPaperFlipbookComponent> CoatFlipbook;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Animation")
    TObjectPtr<UPaperFlipbookComponent> HatFlipbook;

    // Animation flipbooks per style
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation|Coats")
    TArray<TObjectPtr<UPaperFlipbook>> CoatIdleFlipbooks;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation|Coats")
    TArray<TObjectPtr<UPaperFlipbook>> CoatFlyFlipbooks;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation|Hats")
    TArray<TObjectPtr<UPaperFlipbook>> HatIdleFlipbooks;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation|Hats")
    TArray<TObjectPtr<UPaperFlipbook>> HatFlyFlipbooks;

    // Jiggle physics
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Jiggle")
    float BreathFrequency = 2.5f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Jiggle")
    float BreathAmplitude = 1.5f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Jiggle")
    float HairFrequency = 3.2f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Jiggle")
    float HairAmplitude = 2.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Jiggle")
    float ClothFrequency = 3.8f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Jiggle")
    float ClothAmplitude = 1.5f;

    float JiggleTime = 0.0f;
    int32 CurrentCoatIndex = 0;
    int32 CurrentHatIndex = 0;

    void UpdateJigglePhysics(float DeltaTime);
    void UpdateCoatAnimation(float DeltaTime);
    void UpdateHatAnimation(float DeltaTime);
};