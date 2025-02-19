// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ButtonUserWidget.generated.h"

class UButton;

UCLASS()
class DIGGINDINOS_API UButtonUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UButton> Button;

protected:
	UFUNCTION()
	virtual void OnClicked();

	UFUNCTION()
	virtual void OnHovered();

	UFUNCTION()
	virtual void OnUnhovered();
};
