// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-4-2025: Initial creation - QS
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
