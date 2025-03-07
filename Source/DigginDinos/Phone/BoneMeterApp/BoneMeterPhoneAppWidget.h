// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//  3-5-2025: Added function summaries -FT
//	3-3-2025: Added comment block at top -FT
//	2-15-2025: Initial creation - FT
#pragma once

#include "CoreMinimal.h"
#include "PhoneAppWidget.h"
#include "BoneMeterPhoneAppWidget.generated.h"

class UImage;
class UButton;
class UTextBlock;
UCLASS()
class DIGGINDINOS_API UBoneMeterPhoneAppWidget : public UPhoneAppWidget
{
	GENERATED_BODY()
	
public:
	///<summary>Configures widget elements.</summary>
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

	///<summary>Updates the ui to reflect the start state.</summary>
	UFUNCTION()
	void OnStart();
	///<summary>Updates the ui to reflect the stopped state.</summary>
	UFUNCTION()
	void OnStop();

	///<summary>Updates angle of the needle.</summary>
	UFUNCTION()
	void SetNeedle(float angle);

};
