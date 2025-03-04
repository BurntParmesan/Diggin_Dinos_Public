// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-15-2025: Initial creation - FT
#pragma once

#include "CoreMinimal.h"
#include "PhoneAppWidget.h"
#include "BoneMeterPhoneAppWidget.generated.h"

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
	FText stoppedStatusText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText runningStatusText;

	UFUNCTION()
	void OnStart();
	UFUNCTION()
	void OnStop();

	UFUNCTION()
	void SetNeedle(float angle);
protected:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

};
