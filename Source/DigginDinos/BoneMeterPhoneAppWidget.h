// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PhoneAppWidget.h"
#include "BoneMeterPhoneAppWidget.generated.h"

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API UBoneMeterPhoneAppWidget : public UPhoneAppWidget
{
	GENERATED_BODY()
	
public:
	virtual void Init() override;
};
