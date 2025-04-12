// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	4-11-2025: Added comment block at top -FT
//	4-4-2025: Initial creation - FT

#include "ChatManager.h"
#include <DinoCharacter.h>
#include "ChatWidget.h"
#include "MessageListItemData.h"
#include "RootUserWidget.h"
// Sets default values
AChatManager::AChatManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AChatManager::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AChatManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AChatManager::SendMessageToAllPlayers(const FString& sender, const FString& message)
{
	//get character
	ADinoCharacter* character = Cast<ADinoCharacter>(GetGameInstance()->GetFirstLocalPlayerController()->GetCharacter());
	if (character) {
		//craft message data
		UMessageListItemData* messageObj = NewObject<UMessageListItemData>();
		messageObj->PlayerName = sender;
		messageObj->Message = message;
		//add to list
		character->rootWidget->ChatWidget->AddMessage(messageObj);
	}
}