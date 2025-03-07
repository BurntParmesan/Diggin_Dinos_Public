// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-14-2025: Initial creation - FT

#include "ClosetPhoneApp.h"


#include "ClosetPhoneApp.h"
#include "DinoCharacter.h"
#include "Kismet/KismetMathLibrary.h"
#include "ClosetPhoneAppWidget.h"
#include "PhoneWidget.h"
#include "Components/Overlay.h"
#include "PhoneContainerWidget.h"

void UClosetPhoneApp::Init()
{
	ClosetState = EClosetState::Inactive;
	character->closetApp = this;
	ClosetWidget = CreateWidget<UClosetPhoneAppWidget>(phone->containerWidget, ClosetWidgetTemplate);
	ClosetWidget->SetVisibility(ESlateVisibility::Hidden);
}

//void UClosetPhoneApp::Tick(float DeltaTime)
//{
//}
//
//
//bool UClosetPhoneApp::IsTickable() const
//{
//	return true;
//}
//
//TStatId UClosetPhoneApp::GetStatId() const
//{
//	return TStatId();
//}