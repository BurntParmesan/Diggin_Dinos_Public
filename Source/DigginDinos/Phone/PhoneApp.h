// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//  3-5-2025: Added function summaries -FT
//	3-3-2025: Added comment block at top -FT
//	2-14-2025: Initial creation - FT
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PhoneApp.generated.h"

UCLASS(Abstract)
class DIGGINDINOS_API UPhoneApp :public UObject
{
	GENERATED_BODY()
	
public:	
	///<summary>Sets default values for this app's properties.</summary>
	virtual void Init() PURE_VIRTUAL(UPhoneApp::Init);
	
	//the blueprint for the widget that shows up on the phone
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = UI)
	TSubclassOf<class UPhoneAppWidget>  AppContentsTemplate;

	//the blueprint for the  widget that opens the app
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = UI)
	TSubclassOf<class UPhoneAppButtonWidget> AppButtonTemplate;
	
	//the widget that shows up on the phone
	UPhoneAppWidget* AppContents;
	//the widget that opens the app
	UPhoneAppButtonWidget* AppButton;
	//the character that owns this app
	class ADinoCharacter* character;
	//the phone that owns this app
	class UPhoneWidget* phone;
};