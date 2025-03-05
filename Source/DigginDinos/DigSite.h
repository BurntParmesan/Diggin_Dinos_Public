// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	____: Initial creation - QS

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DigSite.generated.h"

UENUM(BlueprintType)
enum class EDigSiteType : uint8
{
	Unknown			UMETA(DisplayName = "Unknown"),
	Beach			UMETA(DisplayName = "Beach"),
	Field			UMETA(DisplayName = "Field"),
	Mountain		UMETA(DisplayName = "Mountain"),
	Jungle			UMETA(DisplayName = "Jungle")
};

UCLASS()
class DIGGINDINOS_API ADigSite : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADigSite();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	EDigSiteType Type;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	void SetDigSiteType(EDigSiteType type);

	EDigSiteType GetDigSiteType();

	UFUNCTION()
	void ResetDigSite();

	UFUNCTION()
	void RevealDigSite();

	void SetVisibility(bool isVisible);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Debug")
	bool OverrideIsVisible;

	bool revealed;
	//UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Values")
	//bool IsVisible;

};
