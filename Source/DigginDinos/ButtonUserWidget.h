// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ButtonUserWidget.generated.h"

class UButton;
class UMinigameWidget;

UCLASS()
class DIGGINDINOS_API UButtonUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UButton> Button;

	void SetParentMiniGame(UMinigameWidget* game);

protected:
	UFUNCTION()
	void OnClicked();
	
	UMinigameWidget* ParentMinigame;
};
