// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-14-2025: Initial creation - FT
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CollapsedBoneMeterWidget.generated.h"

/**
 * 
 */
class UImage;
UCLASS()
class DIGGINDINOS_API UCollapsedBoneMeterWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	///<summary>Updates angle of the needle.</summary>
	UFUNCTION()
	void SetNeedle(float angle);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UImage> Needle;
};
