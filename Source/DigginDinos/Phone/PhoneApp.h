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
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = UI)
	TSubclassOf<class UPhoneAppWidget>  AppContentsTemplate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = UI)
	TSubclassOf<class UPhoneAppButtonWidget> AppButtonTemplate;

	UPhoneAppWidget* AppContents;
	UPhoneAppButtonWidget* AppButton;
	class ADinoCharacter* character;
	class UPhoneWidget* phone;
};