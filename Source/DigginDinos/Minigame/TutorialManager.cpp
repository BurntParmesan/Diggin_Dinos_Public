// Copyright Sandcastle games - Created for Algonquin college GAM1528_020


#include "TutorialManager.h"
#include "DinoCharacterState.h"
#include "RootUserWidget.h"
#include "MinigameWidget.h"
#include "Components/Image.h"
#include "DinoCharacter.h"

// Sets default values
ATutorialManager::ATutorialManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ATutorialManager::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ATutorialManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ATutorialManager::SetTutorialStage(ETutorialStage stage)
{
	if (int(Stage) + 1 == int(stage))
	{
		Stage = stage;
		switch (Stage)
		{
		case ETutorialStage::OpenPhone:
			RootWidget->Tutorial1->SetVisibility(ESlateVisibility::Visible);
			break;
		case ETutorialStage::StartMeter:
			//RootWidget = Cast<ADinoCharacter>(Character->GetPlayerController()->GetCharacter())->rootWidget;
			RootWidget->Tutorial1->SetVisibility(ESlateVisibility::Hidden);
			RootWidget->Tutorial2->SetVisibility(ESlateVisibility::Visible);
			break;
		case ETutorialStage::FindSite:
			RootWidget->Tutorial2->SetVisibility(ESlateVisibility::Hidden);
			RootWidget->Tutorial3->SetVisibility(ESlateVisibility::Visible);
			break;
		case ETutorialStage::OpenSite:
			RootWidget->Tutorial3->SetVisibility(ESlateVisibility::Hidden);
			RootWidget->Tutorial4->SetVisibility(ESlateVisibility::Visible);
			break;
		case ETutorialStage::SelectBlock:
			MinigameWidget = Character->MinigameWidget;
			RootWidget->Tutorial4->SetVisibility(ESlateVisibility::Hidden);
			MinigameWidget->Tutorial1->SetVisibility(ESlateVisibility::Visible);
			break;
		case ETutorialStage::RotateBlock:
			MinigameWidget->Tutorial1->SetVisibility(ESlateVisibility::Hidden);
			MinigameWidget->Tutorial2->SetVisibility(ESlateVisibility::Visible);
			break;
		case ETutorialStage::ClickGrid:
			MinigameWidget->Tutorial2->SetVisibility(ESlateVisibility::Hidden);
			MinigameWidget->Tutorial3->SetVisibility(ESlateVisibility::Visible);
			break;
		case ETutorialStage::EndTutorial:
			MinigameWidget->Tutorial3->SetVisibility(ESlateVisibility::Hidden);
			Character->SetTutorialCompletion(true);
			Character->TutorialManager = nullptr;
			Destroy();
			break;
		}
	}
}

