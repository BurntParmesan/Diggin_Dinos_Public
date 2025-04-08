// Copyright Sandcastle games - Created for Algonquin college GAM1528_020

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/EditableText.h"
#include "ChatWidget.generated.h"

UENUM(BlueprintType)
enum class EChatWidgetState : uint8
{
	Active			UMETA(DisplayName = "Active"),
	Faded			UMETA(DisplayName = "Faded"),
	Inactive		UMETA(DisplayName = "Inactive")
};

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API UChatWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void NativeConstruct() override;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButton* SendMessageBtn = nullptr;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UEditableText* MessageTextBox = nullptr;

	UPROPERTY(meta = (BindWidget))
	class UListView* MessageListView;

	UPROPERTY(meta = (BindWidget))
	class UListView* CollapsedMessageListView;

	UPROPERTY(meta = (BindWidget))
	class UWidgetSwitcher* MessageListSwitcher;

	UPROPERTY(meta = (BindWidget))
	class UBorder* HoverBorder;

	UFUNCTION()
	void SendButtonClicked();

	UFUNCTION()
	void MessageCommited(const FText& InText, ETextCommit::Type InCommitType);
	UFUNCTION()
	void AddMessage(class UMessageListItemData* message);

	UFUNCTION()
	void SetState(EChatWidgetState NewState);

	UFUNCTION()
	void OnTextChanged(const FText& Text);

	UFUNCTION()
	void OnElementHovered();

protected:
	UPROPERTY()
	FTimerHandle ChatStateTimer;
	UPROPERTY()
	EChatWidgetState State;
};
