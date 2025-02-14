// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PhoneApp.generated.h"

UCLASS(Blueprintable)
class DIGGINDINOS_API UPhoneApp :public UObject
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	UPhoneApp();
		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = UI)
		TSubclassOf<class UPhoneAppWidget>  AppContentsTemplate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = UI)
	TSubclassOf<class UPhoneAppButtonWidget> AppButtonTemplate;

	UPhoneAppWidget* AppContents;
	UPhoneAppButtonWidget* AppButton;
};
