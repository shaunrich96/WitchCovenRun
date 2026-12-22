#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WitchSaveGame.h"
#include "WitchShopMenu.generated.h"

class UButton;
class UTextBlock;
class UImage;
class UHorizontalBox;
class UVerticalBox;
class UWidgetAnimation;
class AWitchGameMode;
class UWitchSaveGame;

USTRUCT(BlueprintType)
struct FShopItemWidgetData
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Shop")
    FCustomizationItem ItemData;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Shop")
    TObjectPtr<UImage> ItemIcon;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Shop")
    TObjectPtr<UTextBlock> ItemNameText;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Shop")
    TObjectPtr<UTextBlock> ItemCostText;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Shop")
    TObjectPtr<UButton> BuyButton;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Shop")
    TObjectPtr<UButton> EquipButton;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Shop")
    TObjectPtr<UImage> OwnedOverlay;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Shop")
    TObjectPtr<UImage> EquippedOverlay;
};

UCLASS(Blueprintable, BlueprintType)
class WITCHCOVENRUN_API UWitchShopMenu : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual void NativeConstruct() override;

    UFUNCTION(BlueprintCallable, Category = "Shop")
    void Initialize(AWitchGameMode* InGameMode, int32 CurrentCoins);

    UFUNCTION(BlueprintCallable, Category = "Shop")
    void RefreshShop();

protected:
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UButton> CloseButton;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UButton> BroomTabButton;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UButton> CoatTabButton;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UButton> HatTabButton;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> CoinsText;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UVerticalBox> BroomList;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UVerticalBox> CoatList;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UVerticalBox> HatList;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UWidgetAnimation> TabSwitchAnim;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UWidgetAnimation> PurchaseAnim;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Shop")
    TObjectPtr<AWitchGameMode> GameMode;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Shop")
    TObjectPtr<UWitchSaveGame> SaveGame;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shop")
    TSubclassOf<UUserWidget> ShopItemWidgetClass;

    ECustomizationCategory CurrentTab = ECustomizationCategory::Broom;
    int32 CurrentCoins = 0;

    UFUNCTION()
    void OnCloseClicked();

    UFUNCTION()
    void OnBroomTabClicked();

    UFUNCTION()
    void OnCoatTabClicked();

    UFUNCTION()
    void OnHatTabClicked();

    void PopulateCategory(ECustomizationCategory Category);
    void CreateItemWidget(const FCustomizationItem& Item, UVerticalBox* ParentBox);
    void OnBuyItem(int32 ItemID, ECustomizationCategory Category);
    void OnEquipItem(int32 ItemID, ECustomizationCategory Category);
    void UpdateCoinDisplay();
};