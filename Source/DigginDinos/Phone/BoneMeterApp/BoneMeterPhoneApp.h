// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//  3-5-2025: Added function summaries -FT
//	3-5-2025: Fixed bug where state was not retained -FT
//	3-3-2025: Added comment block at top -FT
//	2-15-2025: Initial creation - FT
#pragma once

#include "CoreMinimal.h"
#include "PhoneApp.h"
#include "BoneMeterPhoneApp.generated.h"

UENUM(BlueprintType)
enum class EBoneMeterState : uint8
{
	Inactive		UMETA(DisplayName = "Inactive"),
	Active			UMETA(DisplayName = "Active")
};

UCLASS(Blueprintable)
class DIGGINDINOS_API UBoneMeterPhoneApp : public UPhoneApp, public FTickableGameObject
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = UI)
	TSubclassOf<class UCollapsedBoneMeterWidget> collapsedMeterTemplate;

	///<summary>Sets default values for this app's properties.</summary>
	virtual void Init() override;

	///<summary>Returns the bone meter's state.</summary>
	///<returns>returns a EBoneMeterState representing the current bone meter state</returns>
	UFUNCTION()
	EBoneMeterState GetState() { return boneMeterState; }

	//the minimum angle for the meter ui element
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float NeedleMinAngle;

	//the maximum angle for the meter ui element
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float NeedleMaxAngle;

	///<summary>Starts the bone meter's search feature.</summary>
	UFUNCTION(Client, Reliable)
	void OnStart();

	///<summary>Stops the bone meter's search feature.</summary>
	UFUNCTION(Client, Reliable)
	void OnStop();

	///<summary>Returns the digsite currently tracked by the Bone meter.</summary>
	///<summary>Returns the player's distance to the digsite currently tracked by the Bone meter.</summary>
	///<returns>returns a float representing the players distance to the tracked digsite</returns>
	UFUNCTION()
	float GetDistanceToNearestDigSite() { return DistanceToNearestSite; };
	

	/// <summary>
	/// returns the tracked digsite
	/// </summary>
	/// <returns>the digsite the player is tracking</returns>
	UFUNCTION()
	class ADigSite* GetTrackedDigSite();
protected:
	UPROPERTY()
	UCollapsedBoneMeterWidget* collapsedMeter;
	UPROPERTY()
	EBoneMeterState boneMeterState;
	//the players distance to a tracked digsite when they first track it
	UPROPERTY()
	FVector characterStartPosition;
	//the players current distance to a digsite
	UPROPERTY()
	float DistanceToNearestSite;

	///<summary>Updates the values relating to the tracked digsite every frame.</summary>
	virtual void Tick(float delta) override;

	virtual bool IsTickable() const override;
	TStatId GetStatId() const override ;
};
