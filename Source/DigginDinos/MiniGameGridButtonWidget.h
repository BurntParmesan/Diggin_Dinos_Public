// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ButtonUserWidget.h"
#include "MiniGameGridButtonWidget.generated.h"

class UMinigameWidget;
struct FButtonStyle;

UCLASS()
class DIGGINDINOS_API UMiniGameGridButtonWidget : public UButtonUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	void SetParentMiniGame(UMinigameWidget* game);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Colors")
	FLinearColor BaseColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Colors")
	FLinearColor HoveredColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Colors")
	FLinearColor PressedColor;

	FButtonStyle DefaultStyle;

protected:
	virtual void OnClicked() override;
	virtual void OnHovered() override;
	virtual void OnUnhovered() override;

	UMinigameWidget* ParentMiniGame;
};
