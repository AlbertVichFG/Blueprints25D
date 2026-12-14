#include "WinWidgetCPP.h"

#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/SizeBox.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

void UWinWidgetCPP::NativeOnInitialized()
{
    Super::NativeOnInitialized();

    BuildInterface();
}

void UWinWidgetCPP::ConfigureWinWidget(bool hasNextLevel, FName nextLevel, FName mainMenu)
{
    bHasNextLevel = hasNextLevel;
    nextLevelName = nextLevel;
    mainMenuName = mainMenu;

    if (IsValid(nextLevelButton))
    {
        nextLevelButton->SetVisibility(
            bHasNextLevel ? ESlateVisibility::Visible : ESlateVisibility::Collapsed
        );
    }
}

void UWinWidgetCPP::BuildInterface()
{
    if (!IsValid(WidgetTree) || IsValid(WidgetTree->RootWidget))
        return;

    UVerticalBox* root = WidgetTree->ConstructWidget<UVerticalBox>(
        UVerticalBox::StaticClass(), TEXT("WinRoot")
    );
    WidgetTree->RootWidget = root;

    titleText = WidgetTree->ConstructWidget<UTextBlock>(
        UTextBlock::StaticClass(), TEXT("WinTitle")
    );
    titleText->SetText(FText::FromString(TEXT("LEVEL COMPLETED!")));
    root->AddChildToVerticalBox(titleText);

    nextLevelButton = WidgetTree->ConstructWidget<UButton>(
        UButton::StaticClass(), TEXT("NextLevelButton")
    );

    UTextBlock* nextText = WidgetTree->ConstructWidget<UTextBlock>(
        UTextBlock::StaticClass(), TEXT("NextLevelText")
    );
    nextText->SetText(FText::FromString(TEXT("NEXT LEVEL")));
    nextLevelButton->AddChild(nextText);
    root->AddChildToVerticalBox(nextLevelButton);
    nextLevelButton->OnClicked.AddDynamic(this, &UWinWidgetCPP::OnNextLevelClicked);

    mainMenuButton = WidgetTree->ConstructWidget<UButton>(
        UButton::StaticClass(), TEXT("MainMenuButton")
    );

    UTextBlock* menuText = WidgetTree->ConstructWidget<UTextBlock>(
        UTextBlock::StaticClass(), TEXT("MainMenuText")
    );
    menuText->SetText(FText::FromString(TEXT("MAIN MENU")));
    mainMenuButton->AddChild(menuText);
    root->AddChildToVerticalBox(mainMenuButton);
    mainMenuButton->OnClicked.AddDynamic(this, &UWinWidgetCPP::OnMainMenuClicked);

    nextLevelButton->SetVisibility(ESlateVisibility::Collapsed);
}

void UWinWidgetCPP::OnNextLevelClicked()
{
    if (!bHasNextLevel || nextLevelName.IsNone())
        return;

    ReturnToGameInput();
    UGameplayStatics::OpenLevel(this, nextLevelName);
}

void UWinWidgetCPP::OnMainMenuClicked()
{
    if (mainMenuName.IsNone())
        return;

    ReturnToGameInput();
    UGameplayStatics::OpenLevel(this, mainMenuName);
}

void UWinWidgetCPP::ReturnToGameInput()
{
    UGameplayStatics::SetGamePaused(this, false);

    if (APlayerController* playerController = GetOwningPlayer())
    {
        FInputModeGameOnly inputMode;
        playerController->SetInputMode(inputMode);
        playerController->bShowMouseCursor = false;
    }
}
