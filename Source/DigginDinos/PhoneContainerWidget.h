// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PhoneContainerWidget.generated.h"

/**
 * 
 */
class UButton;
class UPhoneWidget;
class UOverlay;
UCLASS()
class DIGGINDINOS_API UPhoneContainerWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	virtual void NativeConstruct() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UButton> PhoneToggleButton;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UPhoneWidget> PhoneWidget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UOverlay> CollapsedBoneMeterOverlay;

	UFUNCTION()
	void ToggleState();


};
