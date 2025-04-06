// Copyright Sandcastle games - Created for Algonquin college GAM1528_020


#include "ChatWidget.h"
#include "Components/Button.h"
#include "MessageListItemData.h"
#include <DinoCharacter.h>
#include <DinoCharacterState.h>
#include "Components/ListView.h"
#include "Components/MultiLineEditableTextBox.h"
void UChatWidget::NativeConstruct()
{
	if (SendMessageBtn)
	{
		SendMessageBtn->OnClicked.AddDynamic(this, &UChatWidget::SendButtonClicked);
	}
}

void UChatWidget::SendButtonClicked()
{
	ADinoCharacter* character = Cast<ADinoCharacter>(GetGameInstance()->GetFirstLocalPlayerController()->GetCharacter());

	character->Server_SendMessage(MessageTextBox->GetText().ToString());
	MessageTextBox->SetText(FText::GetEmpty());
}

void UChatWidget::AddMessage(UMessageListItemData* message)
{
	MessageListView->AddItem(message);
}
