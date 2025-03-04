// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-14-2025: Initial creation - FT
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
