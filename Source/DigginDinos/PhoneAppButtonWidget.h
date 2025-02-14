// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ButtonUserWidget.h"
#include "PhoneAppButtonWidget.generated.h"
/**
 * 
 */
UCLASS()
class DIGGINDINOS_API UPhoneAppButtonWidget : public UButtonUserWidget
{
	GENERATED_BODY()
public:
	virtual void NativeConstruct() override;

	class UPhoneApp* parentApp;
	class UPhoneWidget* phone;
	//virtual void LaunchApp();

protected:
	virtual void OnClicked() override;

};
