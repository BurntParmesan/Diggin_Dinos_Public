// Copyright Sandcastle games - Created for Algonquin college GAM1528_020

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TutorialManager.generated.h"

UENUM(BlueprintType)
enum class ETutorialStage : uint8
{
	Start			UMETA(DisplayName = "Start"),
	OpenPhone		UMETA(DisplayName = "OpenPhone"),
	StartMeter		UMETA(DisplayName = "StartMeter"),
	FindSite		UMETA(DisplayName = "FindSite"),
	OpenSite		UMETA(DisplayName = "OpenSite"),
	SelectBlock		UMETA(DisplayName = "SelectBlock"),
	RotateBlock		UMETA(DisplayName = "RotateBlock"),
	ClickGrid		UMETA(DisplayName = "ClickGrid"),
	EndTutorial		UMETA(DisplayName = "EndTutorial"),
	Count			UMETA(Hidden)
};
ENUM_RANGE_BY_COUNT(ETutorialStage, ETutorialStage::Count);

class ADinoCharacterState;
class URootUserWidget;
class UMinigameWidget;

UCLASS()
class DIGGINDINOS_API ATutorialManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATutorialManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	ETutorialStage Stage = ETutorialStage::Start;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void SetTutorialStage(ETutorialStage stage);

	ADinoCharacterState* Character;
	URootUserWidget* RootWidget;
	UMinigameWidget* MinigameWidget;
};
