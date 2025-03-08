// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-7-2025: Initial creation - QS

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
	bool bIsArtifact = false;

protected:
	virtual void OnClicked() override;
	virtual void OnHovered() override;
	virtual void OnUnhovered() override;

	UMinigameWidget* ParentMiniGame;
};
