// Copyright Sandcastle games - Created for Algonquin college GAM1528_020

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/EditableText.h"
#include "ChatWidget.generated.h"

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
	UFUNCTION()
	void SendButtonClicked();

	UFUNCTION()
	void MessageCommited(const FText& InText, ETextCommit::Type InCommitType);


	UFUNCTION()
	void AddMessage(class UMessageListItemData* message);
};
