// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	4-11-2025: Added comment block at top -FT
//	4-4-2025: Initial creation - FT

#include "ChatWidget.h"
#include "Components/Button.h"
#include "MessageListItemData.h"
#include <DinoCharacter.h>
#include <DinoCharacterState.h>
#include "Components/ListView.h"
#include "Components/EditableText.h"
#include "Components/WidgetSwitcher.h"
#include "Components/Border.h"
void UChatWidget::NativeConstruct()
{
	if (SendMessageBtn)
	{
		SendMessageBtn->OnClicked.AddDynamic(this, &UChatWidget::SendButtonClicked);
		SendMessageBtn->OnHovered.AddDynamic(this, &UChatWidget::OnElementHovered);
	}

	if (MessageTextBox) {
		MessageTextBox->OnTextCommitted.AddDynamic(this, &UChatWidget::MessageCommited);
		MessageTextBox->OnTextChanged.AddDynamic(this, &UChatWidget::OnTextChanged);
	}

	if (HoverBorder) {
		HoverBorder->OnMouseMoveEvent.BindUFunction(this, FName(TEXT("OnElementHovered")));
	}

	SetState(EChatWidgetState::Active);
}

void UChatWidget::SendButtonClicked()
{
	if (!MessageTextBox->GetText().IsEmptyOrWhitespace()) {

		ADinoCharacter* character = Cast<ADinoCharacter>(GetGameInstance()->GetFirstLocalPlayerController()->GetCharacter());
		//send message to other players
		character->Server_SendMessage(MessageTextBox->GetText().ToString());
		//clear message in text box
		MessageTextBox->SetText(FText::GetEmpty());
		MessageTextBox->SetFocus();
		SetState(EChatWidgetState::Active);

	}
}

void UChatWidget::MessageCommited(const FText& InText, ETextCommit::Type InCommitType)
{
	if (InCommitType == ETextCommit::OnEnter) {
		SendButtonClicked();
		SetState(EChatWidgetState::Active);

	}
}


void UChatWidget::AddMessage(UMessageListItemData* message)
{
	MessageListView->AddItem(message);
	//clearing list to ensure it only holds the latest message
	CollapsedMessageListView->ClearListItems();
	CollapsedMessageListView->AddItem(message);

	SetState(EChatWidgetState::Active);
}

void UChatWidget::SetState(EChatWidgetState NewState)
{
		State = NewState;

		if (State == EChatWidgetState::Active) {
			//fully visible, and shows all messages , will fade in 1 second
			SetRenderOpacity(1.0f);
			MessageListSwitcher->SetVisibility(ESlateVisibility::Visible);
			MessageListSwitcher->SetActiveWidget(MessageListView);

			if (ChatStateTimer.IsValid()) {
				GetWorld()->GetTimerManager().ClearTimer(ChatStateTimer);
			}
			FTimerDelegate Delegate;
			Delegate.BindUFunction(this, "SetState", EChatWidgetState::Faded);
			GetWorld()->GetTimerManager().SetTimer(ChatStateTimer, Delegate, 3.0f, false);
		}
		else if (State == EChatWidgetState::Faded) {
			//widget is faded, and only shows latest message, will go inactive in 3 seconds
			SetRenderOpacity(0.25f);
			MessageListSwitcher->SetActiveWidget(CollapsedMessageListView);

			if (ChatStateTimer.IsValid()) {
				GetWorld()->GetTimerManager().ClearTimer(ChatStateTimer);
			}
			FTimerDelegate Delegate;
			Delegate.BindUFunction(this, "SetState", EChatWidgetState::Inactive);
			GetWorld()->GetTimerManager().SetTimer(ChatStateTimer, Delegate, 3.0f, false);

		}

		else if (State == EChatWidgetState::Inactive) {
			//Inactive, will only show text input
			MessageListSwitcher->SetVisibility(ESlateVisibility::Hidden);
		}

}

void UChatWidget::OnTextChanged(const FText& Text)
{
	SetState(EChatWidgetState::Active);
}

void UChatWidget::OnElementHovered()
{
	SetState(EChatWidgetState::Active);
}

