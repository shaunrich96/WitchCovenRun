#include "UI/WitchShopMenu.h"
#include "Gameplay/WitchGameMode.h"
#include "Systems/WitchSaveGame.h"
#include "Character/WitchCharacter.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/Image.h"
#include "Animation/WidgetAnimation.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"

void UWitchShopMenu::NativeConstruct()
{
    Super::NativeConstruct();

    if (CloseButton)
    {
        CloseButton->OnClicked.AddDynamic(this, &UWitchShopMenu::OnCloseClicked);
    }
    if (BroomTabButton)
    {
        BroomTabButton->OnClicked.AddDynamic(this, &UWitchShopMenu::OnBroomTabClicked);
    }
    if (CoatTabButton)
    {
        CoatTabButton->OnClicked.AddDynamic(this, &UWitchShopMenu::OnCoatTabClicked);
    }
    if (HatTabButton)
    {
        HatTabButton->OnClicked.AddDynamic(this, &UWitchShopMenu::OnHatTabClicked);
    }

    // Load save game
    SaveGame = Cast<UWitchSaveGame>(UGameplayStatics::LoadGameFromSlot(TEXT("WitchCovenSave"), 0));
    if (!SaveGame)
    {
        SaveGame = Cast<UWitchSaveGame>(UGameplayStatics::CreateSaveGameObject(UWitchSaveGame::StaticClass()));
        // Initialize default items
        InitializeDefaultItems();
    }
}

void UWitchShopMenu::Initialize(AWitchGameMode* InGameMode, int32 InCurrentCoins)
{
    GameMode = InGameMode;
    CurrentCoins = InCurrentCoins;

    UpdateCoinDisplay();
    PopulateCategory(CurrentTab);

    // Set input mode to UI only
    if (APlayerController* PC = GetOwningPlayer())
    {
        FInputModeUIOnly InputMode;
        InputMode.SetWidgetToFocus(TakeWidget());
        PC->SetInputMode(InputMode);
        PC->bShowMouseCursor = true;
    }
}

void UWitchShopMenu::InitializeDefaultItems()
{
    // Default Brooms
    SaveGame->UnlockedBroooms.Empty();
    FCustomizationItem DefaultBroom;
    DefaultBroom.ItemID = 0;
    DefaultBroom.ItemName = TEXT("Classic Broom");
    DefaultBroom.Cost = 0;
    DefaultBroom.bIsUnlocked = true;
    DefaultBroom.Category = ECustomizationCategory::Broom;
    SaveGame->UnlockedBroooms.Add(DefaultBroom);

    FCustomizationItem SwiftBroom;
    SwiftBroom.ItemID = 1;
    SwiftBroom.ItemName = TEXT("Swift Broom");
    SwiftBroom.Cost = 500;
    SwiftBroom.bIsUnlocked = false;
    SwiftBroom.Category = ECustomizationCategory::Broom;
    SaveGame->UnlockedBroooms.Add(SwiftBroom);

    FCustomizationItem GoldenBroom;
    GoldenBroom.ItemID = 2;
    GoldenBroom.ItemName = TEXT("Golden Broom");
    GoldenBroom.Cost = 1500;
    GoldenBroom.bIsUnlocked = false;
    GoldenBroom.Category = ECustomizationCategory::Broom;
    SaveGame->UnlockedBroooms.Add(GoldenBroom);

    FCustomizationItem PhantomBroom;
    PhantomBroom.ItemID = 3;
    PhantomBroom.ItemName = TEXT("Phantom Broom");
    PhantomBroom.Cost = 3000;
    PhantomBroom.bIsUnlocked = false;
    PhantomBroom.Category = ECustomizationCategory::Broom;
    SaveGame->UnlockedBroooms.Add(PhantomBroom);

    FCustomizationItem StarfallBroom;
    StarfallBroom.ItemID = 4;
    StarfallBroom.ItemName = TEXT("Starfall Broom");
    StarfallBroom.Cost = 5000;
    StarfallBroom.bIsUnlocked = false;
    StarfallBroom.Category = ECustomizationCategory::Broom;
    SaveGame->UnlockedBroooms.Add(StarfallBroom);

    // Default Coats
    SaveGame->UnlockedCoats.Empty();
    FCustomizationItem DefaultCoat;
    DefaultCoat.ItemID = 0;
    DefaultCoat.ItemName = TEXT("Classic Coat");
    DefaultCoat.Cost = 0;
    DefaultCoat.bIsUnlocked = true;
    DefaultCoat.Category = ECustomizationCategory::Coat;
    SaveGame->UnlockedCoats.Add(DefaultCoat);

    FCustomizationItem WarmCloak;
    WarmCloak.ItemID = 1;
    WarmCloak.ItemName = TEXT("Warm Cloak");
    WarmCloak.Cost = 800;
    WarmCloak.bIsUnlocked = false;
    WarmCloak.Category = ECustomizationCategory::Coat;
    SaveGame->UnlockedCoats.Add(WarmCloak);

    FCustomizationItem FeatherCloak;
    FeatherCloak.ItemID = 2;
    FeatherCloak.ItemName = TEXT("Feather Cloak");
    FeatherCloak.Cost = 2000;
    FeatherCloak.bIsUnlocked = false;
    FeatherCloak.Category = ECustomizationCategory::Coat;
    SaveGame->UnlockedCoats.Add(FeatherCloak);

    FCustomizationItem LuckyCoat;
    LuckyCoat.ItemID = 3;
    LuckyCoat.ItemName = TEXT("Lucky Coat");
    LuckyCoat.Cost = 3500;
    LuckyCoat.bIsUnlocked = false;
    LuckyCoat.Category = ECustomizationCategory::Coat;
    SaveGame->UnlockedCoats.Add(LuckyCoat);

    FCustomizationItem MysticRobe;
    MysticRobe.ItemID = 4;
    MysticRobe.ItemName = TEXT("Mystic Robe");
    MysticRobe.Cost = 6000;
    MysticRobe.bIsUnlocked = false;
    MysticRobe.Category = ECustomizationCategory::Coat;
    SaveGame->UnlockedCoats.Add(MysticRobe);

    // Default Hats
    SaveGame->UnlockedHats.Empty();
    FCustomizationItem DefaultHat;
    DefaultHat.ItemID = 0;
    DefaultHat.ItemName = TEXT("Classic Hat");
    DefaultHat.Cost = 0;
    DefaultHat.bIsUnlocked = true;
    DefaultHat.Category = ECustomizationCategory::Hat;
    SaveGame->UnlockedHats.Add(DefaultHat);

    FCustomizationItem WideBrim;
    WideBrim.ItemID = 1;
    WideBrim.ItemName = TEXT("Wide Brim Hat");
    WideBrim.Cost = 600;
    WideBrim.bIsUnlocked = false;
    WideBrim.Category = ECustomizationCategory::Hat;
    SaveGame->UnlockedHats.Add(WideBrim);

    FCustomizationItem PointyHat;
    PointyHat.ItemID = 2;
    PointyHat.ItemName = TEXT("Pointy Hat");
    PointyHat.Cost = 1800;
    PointyHat.bIsUnlocked = false;
    PointyHat.Category = ECustomizationCategory::Hat;
    SaveGame->UnlockedHats.Add(PointyHat);

    FCustomizationItem CatEars;
    CatEars.ItemID = 3;
    CatEars.ItemName = TEXT("Cat Ear Hat");
    CatEars.Cost = 2500;
    CatEars.bIsUnlocked = false;
    CatEars.Category = ECustomizationCategory::Hat;
    SaveGame->UnlockedHats.Add(CatEars);

    FCustomizationItem CrownOfStars;
    CrownOfStars.ItemID = 4;
    CrownOfStars.ItemName = TEXT("Crown of Stars");
    CrownOfStars.Cost = 7000;
    CrownOfStars.bIsUnlocked = false;
    CrownOfStars.Category = ECustomizationCategory::Hat;
    SaveGame->UnlockedHats.Add(CrownOfStars);

    UGameplayStatics::SaveGameToSlot(SaveGame, TEXT("WitchCovenSave"), 0);
}

void UWitchShopMenu::RefreshShop()
{
    PopulateCategory(CurrentTab);
    UpdateCoinDisplay();
}

void UWitchShopMenu::UpdateCoinDisplay()
{
    if (CoinsText)
    {
        CoinsText->SetText(FText::FromString(FString::Printf(TEXT("%d"), CurrentCoins)));
    }
}

void UWitchShopMenu::PopulateCategory(ECustomizationCategory Category)
{
    UVerticalBox* TargetList = nullptr;
    TArray<FCustomizationItem>* ItemsArray = nullptr;

    switch (Category)
    {
        case ECustomizationCategory::Broom:
            TargetList = BroomList;
            ItemsArray = &SaveGame->UnlockedBroooms;
            break;
        case ECustomizationCategory::Coat:
            TargetList = CoatList;
            ItemsArray = &SaveGame->UnlockedCoats;
            break;
        case ECustomizationCategory::Hat:
            TargetList = HatList;
            ItemsArray = &SaveGame->UnlockedHats;
            break;
    }

    if (!TargetList || !ItemsArray) return;

    TargetList->ClearChildren();

    for (FCustomizationItem& Item : *ItemsArray)
    {
        CreateItemWidget(Item, TargetList);
    }
}

void UWitchShopMenu::CreateItemWidget(const FCustomizationItem& Item, UVerticalBox* ParentBox)
{
    if (!ShopItemWidgetClass) return;

    UUserWidget* ItemWidget = CreateWidget<UUserWidget>(GetWorld(), ShopItemWidgetClass);
    if (!ItemWidget) return;

    // Set item data on widget (would use BindWidget or custom event)
    // For now, just add to list
    ParentBox->AddChild(ItemWidget);
}

void UWitchShopMenu::OnBuyItem(int32 ItemID, ECustomizationCategory Category)
{
    TArray<FCustomizationItem>* ItemsArray = nullptr;

    switch (Category)
    {
        case ECustomizationCategory::Broom: ItemsArray = &SaveGame->UnlockedBroooms; break;
        case ECustomizationCategory::Coat: ItemsArray = &SaveGame->UnlockedCoats; break;
        case ECustomizationCategory::Hat: ItemsArray = &SaveGame->UnlockedHats; break;
    }

    if (!ItemsArray) return;

    for (FCustomizationItem& Item : *ItemsArray)
    {
        if (Item.ItemID == ItemID && !Item.bIsUnlocked && CurrentCoins >= Item.Cost)
        {
            CurrentCoins -= Item.Cost;
            Item.bIsUnlocked = true;

            // Auto-equip if first purchase
            bool bHasEquipped = false;
            for (const FCustomizationItem& OtherItem : *ItemsArray)
            {
                if (OtherItem.bIsUnlocked && OtherItem.ItemID != ItemID)
                {
                    // Check if any is equipped - simplified
                }
            }

            UpdateCoinDisplay();
            RefreshShop();

            // Save
            SaveGame->TotalCoins = CurrentCoins;
            UGameplayStatics::SaveGameToSlot(SaveGame, TEXT("WitchCovenSave"), 0);

            if (PurchaseAnim)
            {
                PlayAnimation(PurchaseAnim);
            }

            // Apply to character
            if (GameMode && GameMode->GetPlayerWitch())
            {
                AWitchCharacter* Witch = GameMode->GetPlayerWitch();
                switch (Category)
                {
                    case ECustomizationCategory::Broom: Witch->SetBroomIndex(ItemID); break;
                    case ECustomizationCategory::Coat: Witch->SetCoatIndex(ItemID); break;
                    case ECustomizationCategory::Hat: Witch->SetHatIndex(ItemID); break;
                }
            }
            break;
        }
    }
}

void UWitchShopMenu::OnEquipItem(int32 ItemID, ECustomizationCategory Category)
{
    if (GameMode && GameMode->GetPlayerWitch())
    {
        AWitchCharacter* Witch = GameMode->GetPlayerWitch();
        switch (Category)
        {
            case ECustomizationCategory::Broom: Witch->SetBroomIndex(ItemID); break;
            case ECustomizationCategory::Coat: Witch->SetCoatIndex(ItemID); break;
            case ECustomizationCategory::Hat: Witch->SetHatIndex(ItemID); break;
        }

        // Update save game
        FCustomizationData Customization = Witch->GetCustomization();
        switch (Category)
        {
            case ECustomizationCategory::Broom: Customization.BroomIndex = ItemID; break;
            case ECustomizationCategory::Coat: Customization.CoatIndex = ItemID; break;
            case ECustomizationCategory::Hat: Customization.HatIndex = ItemID; break;
        }

        if (SaveGame)
        {
            SaveGame->CurrentCustomization = Customization;
            UGameplayStatics::SaveGameToSlot(SaveGame, TEXT("WitchCovenSave"), 0);
        }

        RefreshShop();
    }
}

void UWitchShopMenu::OnCloseClicked()
{
    // Return to game
    if (APlayerController* PC = GetOwningPlayer())
    {
        FInputModeGameOnly InputMode;
        PC->SetInputMode(InputMode);
        PC->bShowMouseCursor = false;
    }
    RemoveFromParent();
}

void UWitchShopMenu::OnBroomTabClicked()
{
    CurrentTab = ECustomizationCategory::Broom;
    PopulateCategory(CurrentTab);
    if (TabSwitchAnim) PlayAnimation(TabSwitchAnim);
}

void UWitchShopMenu::OnCoatTabClicked()
{
    CurrentTab = ECustomizationCategory::Coat;
    PopulateCategory(CurrentTab);
    if (TabSwitchAnim) PlayAnimation(TabSwitchAnim);
}

void UWitchShopMenu::OnHatTabClicked()
{
    CurrentTab = ECustomizationCategory::Hat;
    PopulateCategory(CurrentTab);
    if (TabSwitchAnim) PlayAnimation(TabSwitchAnim);
}