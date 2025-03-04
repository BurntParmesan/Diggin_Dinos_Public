// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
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
	// Sets default values for this actor's properties
	virtual void Init() PURE_VIRTUAL(UPhoneApp::Init);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = UI)
	TSubclassOf<class UPhoneAppWidget>  AppContentsTemplate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = UI)
	TSubclassOf<class UPhoneAppButtonWidget> AppButtonTemplate;

	UPhoneAppWidget* AppContents;
	UPhoneAppButtonWidget* AppButton;
	class ADinoCharacter* character;
	class UPhoneWidget* phone;
	//virtual void Tick(float DeltaTime) PURE_VIRTUAL(UPhoneApp::Tick);
	//virtual bool IsTickable() const PURE_VIRTUAL(FTickableGameObject::IsTickable, return true;);
	//virtual TStatId GetStatId() const PURE_VIRTUAL(UPhoneApp::GetStatId, return TStatId(););
};