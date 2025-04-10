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
	if (parent->character->GetComponentByClass<UStaticMeshComponent>()->GetStaticMesh() == TricMesh) {
		parent->character->Server_SetDinoMesh(TricRedMaterial);
	}
	else if (parent->character->GetComponentByClass<UStaticMeshComponent>()->GetStaticMesh() == DiploMesh) {
		parent->character->Server_SetDinoMesh(DiploRedMaterial);
	}else if (parent->character->GetComponentByClass<UStaticMeshComponent>()->GetStaticMesh() == TrexMesh) {
		parent->character->Server_SetDinoMesh(TRexRedMaterial);
	}

	ColourTxtBlock->SetText(RedTxt);
}

void UClosetPhoneAppWidget::ApplyGreen()
{
	UClosetPhoneApp* parent = static_cast<UClosetPhoneApp*>(parentApp);
	//parent->character->GetComponentByClass<UStaticMeshComponent>()->SetMaterial(0, GreenMaterial);
	if (parent->character->GetComponentByClass<UStaticMeshComponent>()->GetStaticMesh() == TricMesh) {
		parent->character->Server_SetDinoMesh(TricGreenMaterial);
	}
	else if (parent->character->GetComponentByClass<UStaticMeshComponent>()->GetStaticMesh() == DiploMesh) {
		parent->character->Server_SetDinoMesh(DiploGreenMaterial);
	}
	else if (parent->character->GetComponentByClass<UStaticMeshComponent>()->GetStaticMesh() == TrexMesh) {
		parent->character->Server_SetDinoMesh(TRexGreenMaterial);
	}

	ColourTxtBlock->SetText(GreenTxt);
}

void UClosetPhoneAppWidget::ApplyBlue()
{
	UClosetPhoneApp* parent = static_cast<UClosetPhoneApp*>(parentApp);
	if (parent->character->GetComponentByClass<UStaticMeshComponent>()->GetStaticMesh() == TricMesh) {
		parent->character->Server_SetDinoMesh(TricBlueMaterial);
	}
	else if (parent->character->GetComponentByClass<UStaticMeshComponent>()->GetStaticMesh() == DiploMesh) {
		parent->character->Server_SetDinoMesh(DiploBlueMaterial);
	}
	else if (parent->character->GetComponentByClass<UStaticMeshComponent>()->GetStaticMesh() == TrexMesh) {
		parent->character->Server_SetDinoMesh(TRexBlueMaterial);
	}
	ColourTxtBlock->SetText(BlueTxt);
}

void UClosetPhoneAppWidget::ApplyTrex()
{
	UClosetPhoneApp* parent = static_cast<UClosetPhoneApp*>(parentApp);
	//parent->character->GetComponentByClass<UStaticMeshComponent>()->SetStaticMesh(TrexMesh);
	parent->character->Server_SetDinoModel(TrexMesh);
	ApplyRed();
	DinoTxtBlock->SetText(TrexTxt);
}

void UClosetPhoneAppWidget::ApplyDiplo()
{
	UClosetPhoneApp* parent = static_cast<UClosetPhoneApp*>(parentApp);
	//parent->character->GetComponentByClass<UStaticMeshComponent>()->SetStaticMesh(DiploMesh);
	parent->character->Server_SetDinoModel(DiploMesh);

	ApplyBlue();

	DinoTxtBlock->SetText(DiploTxt);
}

void UClosetPhoneAppWidget::ApplyTric()
{
	UClosetPhoneApp* parent = static_cast<UClosetPhoneApp*>(parentApp);
	//parent->character->GetComponentByClass<UStaticMeshComponent>()->SetStaticMesh(TricMesh);
	parent->character->Server_SetDinoModel(TricMesh);

	ApplyRed();

	DinoTxtBlock->SetText(TricTxt);
}