// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	4-11-2025: Added comment block at top -FT
//	4-4-2025: Initial creation - FT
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
	/// <summary>
	/// Creates and binds all widget components
	/// </summary>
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

	/// <summary>
	/// sends the text in MessageTextBox to all connected players.
	/// </summary>
	UFUNCTION()
	void SendButtonClicked();

	/// <summary>
	/// sends the text in MessageTextBox to all connected players.
	/// </summary>
	/// <param name="InText">the text commited</param>
	/// <param name="InCommitType">the commit type</param>
	UFUNCTION()
	void MessageCommited(const FText& InText, ETextCommit::Type InCommitType);

	/// <summary>
	/// adds a message to the MessageListView
	/// </summary>
	/// <param name="message"></param>
	UFUNCTION()
	void AddMessage(class UMessageListItemData* message);

	/// <summary>
	/// Sets the state of the widget
	/// </summary>
	/// <param name="NewState">the state to switch to</param>
	UFUNCTION()
	void SetState(EChatWidgetState NewState);

	/// <summary>
	/// Triggered when the text within MessageTextBox changes
	/// </summary>
	/// <param name="Text"></param>
	UFUNCTION()
	void OnTextChanged(const FText& Text);

	/// <summary>
	/// triggered when the border is hovered over
	/// </summary>
	UFUNCTION()
	void OnElementHovered();

protected:
	UPROPERTY()
	FTimerHandle ChatStateTimer;
	UPROPERTY()
	EChatWidgetState State;
};
