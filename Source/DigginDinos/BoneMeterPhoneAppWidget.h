// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PhoneAppWidget.h"
#include "BoneMeterPhoneAppWidget.generated.h"


UENUM(BlueprintType)
enum class EBoneMeterState : uint8
{
	Unknown			UMETA(DisplayName = "Unknown"),
	Active			UMETA(DisplayName = "Active"),
	Inactive		UMETA(DisplayName = "Inactive")
};

/**
 * 
 */
class UImage;
class UButton;
class UTextBlock;
UCLASS()
class DIGGINDINOS_API UBoneMeterPhoneAppWidget : public UPhoneAppWidget
{
	GENERATED_BODY()
	
public:
	virtual void Init() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UImage> Needle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UButton> StartBtn;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UButton> StopBtn;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UTextBlock> StatusText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float NeedleMinAngle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float NeedleMaxAngle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText stoppedStatusText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText runningStatusText;

	UFUNCTION()
	void OnStart();
	UFUNCTION()
	void OnStop();
protected:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	float characterStartDistance;

	EBoneMeterState boneMeterState;

};
