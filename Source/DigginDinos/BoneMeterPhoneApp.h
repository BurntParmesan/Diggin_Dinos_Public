// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-15-2025: Initial creation - FT
#pragma once

#include "CoreMinimal.h"
#include "PhoneApp.h"
#include "BoneMeterPhoneApp.generated.h"

/**
 * 
 */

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

	UBoneMeterPhoneApp();
	virtual void Init() override;
	UFUNCTION()
	EBoneMeterState GetState() { return boneMeterState; }

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float NeedleMinAngle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float NeedleMaxAngle;

	UFUNCTION()
	void OnStart();

	UFUNCTION()
	void OnStop();

	UFUNCTION()
	void Restart();

	UFUNCTION()
	ADigSite* GetNearestDigSite() { return NearestDigSite; };

	UFUNCTION()
	float GetDistanceToNearestDigSite() { return DistanceToNearestSite; };
protected:
	UPROPERTY()
	UCollapsedBoneMeterWidget* collapsedMeter;
	UPROPERTY()
	EBoneMeterState boneMeterState;
	float characterStartDistance;
	ADigSite* NearestDigSite;
	float DistanceToNearestSite;
	virtual void Tick(float delta) override;
	virtual bool IsTickable() const override;
	TStatId GetStatId() const override ;
};
