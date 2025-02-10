// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PhoneAppWidget.generated.h"

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API UPhoneAppWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	virtual void NativeConstruct() override;

	virtual void Init() = 0;
};
