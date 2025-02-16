// Fill out your copyright notice in the Description page of Project Settings.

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
	UFUNCTION()
	void SetNeedle(float angle);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UImage> Needle;
};
