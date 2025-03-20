// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-14-2025: Initial creation - FT

#include "ClosetPhoneAppWidget.h"
#include "DinoCharacter.h"
#include "Components/Image.h"
#include "Kismet/KismetMathLibrary.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "ClosetPhoneApp.h"

void UClosetPhoneAppWidget::Init()
{
	SetVisibility(ESlateVisibility::Hidden);
	state = EPhoneAppState::Inactive;
	RedBtn->OnClicked.AddDynamic(this, &UClosetPhoneAppWidget::ApplyRed);
	GreenBtn->OnClicked.AddDynamic(this, &UClosetPhoneAppWidget::ApplyGreen);
	BlueBtn->OnClicked.AddDynamic(this, &UClosetPhoneAppWidget::ApplyBlue);
	TrexBtn->OnClicked.AddDynamic(this, &UClosetPhoneAppWidget::ApplyTrex);
	DiploBtn->OnClicked.AddDynamic(this, &UClosetPhoneAppWidget::ApplyDiplo);
	TricBtn->OnClicked.AddDynamic(this, &UClosetPhoneAppWidget::ApplyTric);

	//set texts later
}

//void UClosetPhoneAppWidget::OnStart()
//{
//}
//
//void UClosetPhoneAppWidget::OnStop()
//{
//}

void UClosetPhoneAppWidget::ApplyRed()
{
	UClosetPhoneApp* parent = static_cast<UClosetPhoneApp*>(parentApp);
	//parent->character->GetComponentByClass <UStaticMeshComponent>()->SetMaterial(0, RedMaterial);
	parent->character->Server_SetDinoMesh(RedMaterial);

	ColourTxtBlock->SetText(RedTxt);
}

void UClosetPhoneAppWidget::ApplyGreen()
{
	UClosetPhoneApp* parent = static_cast<UClosetPhoneApp*>(parentApp);
	//parent->character->GetComponentByClass<UStaticMeshComponent>()->SetMaterial(0, GreenMaterial);
	parent->character->Server_SetDinoMesh(GreenMaterial);

	ColourTxtBlock->SetText(GreenTxt);
}

void UClosetPhoneAppWidget::ApplyBlue()
{
	UClosetPhoneApp* parent = static_cast<UClosetPhoneApp*>(parentApp);
	//parent->character->GetComponentByClass<UStaticMeshComponent>()->SetMaterial(0, BlueMaterial);
	parent->character->Server_SetDinoMesh(BlueMaterial);

	ColourTxtBlock->SetText(BlueTxt);
}

void UClosetPhoneAppWidget::ApplyTrex()
{
	UClosetPhoneApp* parent = static_cast<UClosetPhoneApp*>(parentApp);
	//parent->character->GetComponentByClass<UStaticMeshComponent>()->SetStaticMesh(TrexMesh);
	parent->character->Server_SetDinoModel(TrexMesh);

	DinoTxtBlock->SetText(TrexTxt);
}

void UClosetPhoneAppWidget::ApplyDiplo()
{
	UClosetPhoneApp* parent = static_cast<UClosetPhoneApp*>(parentApp);
	//parent->character->GetComponentByClass<UStaticMeshComponent>()->SetStaticMesh(DiploMesh);
	parent->character->Server_SetDinoModel(DiploMesh);
	DinoTxtBlock->SetText(DiploTxt);
}

void UClosetPhoneAppWidget::ApplyTric()
{
	UClosetPhoneApp* parent = static_cast<UClosetPhoneApp*>(parentApp);
	//parent->character->GetComponentByClass<UStaticMeshComponent>()->SetStaticMesh(TricMesh);
	parent->character->Server_SetDinoModel(TricMesh);

	DinoTxtBlock->SetText(TricTxt);
}