// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ButtonUserWidget.h"
#include "MiniGameGridButtonWidget.generated.h"

class UMinigameWidget;

UCLASS()
class DIGGINDINOS_API UMiniGameGridButtonWidget : public UButtonUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	void SetParentMiniGame(UMinigameWidget* game);

protected:
	virtual void OnClicked() override;

	UMinigameWidget* ParentMiniGame;
	
};
