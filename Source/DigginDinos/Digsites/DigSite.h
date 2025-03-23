// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log: 
//	3-7-2025: Added comments -FT
//	3-5-2025: digsites are now hidden until within interaction range -FT
//	3-3-2025: Added comment block at top -FT
//	2-4-2025: Initial creation - QS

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

	/// <summary>
	/// Resets the digsites state, making it hidden again
	/// MUST be called from server side.
	/// </summary>
	void ResetDigSite();
	UFUNCTION(Server, Reliable)
	void Server_ResetDigSite();
	/// <summary>
	/// Reveals the digsite, making it visible and letting the player interact with it. 
	/// MUST be called from server side.
	/// </summary>
	void RevealDigSite();

	UFUNCTION(Server, Reliable)
	void Server_RevealDigSite();

	/// <summary>
	/// sets the visibility of the digsite. Overridden by OverrideIsVisible if true.
	/// Does not affect the Revealed bool.
	/// </summary>
	/// <param name="isVisible">Wether or not the digsite should be visible or not</param>
	void SetVisibility(bool isVisible);
	UFUNCTION()
	void OnRep_SetVisibility();
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	// for debugging purposes, ensures the digsite is always visible in the world
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Debug")
	bool OverrideIsVisible;

	//if the digsite has been revealed by the player or not, must be true for the player to interact
	UPROPERTY(ReplicatedUsing = OnRep_SetVisibility)
	bool revealed;

};
