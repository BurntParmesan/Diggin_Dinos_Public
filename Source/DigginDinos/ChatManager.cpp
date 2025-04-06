// Copyright Sandcastle games - Created for Algonquin college GAM1528_020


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
	//get local player
//get their chat component
//add message
	ADinoCharacter* character = Cast<ADinoCharacter>(GetGameInstance()->GetFirstLocalPlayerController()->GetCharacter());
	UMessageListItemData* messageObj = NewObject<UMessageListItemData>();
	messageObj->PlayerName = sender;
	messageObj->Message = message;
	if (character) {
		character->rootWidget->ChatWidget->AddMessage(messageObj);
	}
}