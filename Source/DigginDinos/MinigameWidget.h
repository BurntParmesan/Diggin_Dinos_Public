// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MinigameWidget.generated.h"

UENUM(BlueprintType)
enum class EGamePieceType : uint8
{
	Unknown			UMETA(DisplayName = "Unknown"),
	O				UMETA(DisplayName = "O"),
	I				UMETA(DisplayName = "I"),
	S				UMETA(DisplayName = "S"),
	Z				UMETA(DisplayName = "Z"),
	L				UMETA(DisplayName = "L"),
	J				UMETA(DisplayName = "J"),
	T				UMETA(DisplayName = "T")
};

class UGridPanel;
class UVerticalBox;
class UButtonUserWidget;

UCLASS()
class DIGGINDINOS_API UMinigameWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	virtual void NativeConstruct() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UGridPanel> GridPanel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UVerticalBox> VerticalBox;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = UI)
	TSubclassOf<UUserWidget> GridButtonWidgetTemplate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = UI)
	TSubclassOf<UUserWidget> PieceButtonWidgetTemplate;

	void OnButtonPressed(UButtonUserWidget* pressedButton);

protected:
	UButtonUserWidget* ActivePieceButton;
};
