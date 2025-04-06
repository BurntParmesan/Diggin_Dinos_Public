// Copyright Sandcastle games - Created for Algonquin college GAM1528_020


#include "ChatWidget.h"
#include "Components/Button.h"
#include "MessageListItemData.h"
#include <DinoCharacter.h>
#include <DinoCharacterState.h>
#include "Components/ListView.h"
#include "Components/EditableText.h"
#include <Blueprint/WidgetBlueprintLibrary.h>
void UChatWidget::NativeConstruct()
{
	if (SendMessageBtn)
	{
		SendMessageBtn->OnClicked.AddDynamic(this, &UChatWidget::SendButtonClicked);
	}

	if (MessageTextBox) {
		MessageTextBox->OnTextCommitted.AddDynamic(this, &UChatWidget::MessageCommited);
	}
}

void UChatWidget::SendButtonClicked()
{
	if (!MessageTextBox->GetText().IsEmptyOrWhitespace()) {

		ADinoCharacter* character = Cast<ADinoCharacter>(GetGameInstance()->GetFirstLocalPlayerController()->GetCharacter());

		character->Server_SendMessage(MessageTextBox->GetText().ToString());
		MessageTextBox->SetText(FText::GetEmpty());
	}
	UWidgetBlueprintLibrary::SetFocusToGameViewport();
}

void UChatWidget::MessageCommited(const FText& InText, ETextCommit::Type InCommitType)
{
	if (InCommitType == ETextCommit::OnEnter) {
		SendButtonClicked();
	}
}



void UChatWidget::AddMessage(UMessageListItemData* message)
{
	MessageListView->AddItem(message);
}

