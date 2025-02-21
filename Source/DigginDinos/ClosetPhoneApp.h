// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PhoneApp.h"
#include "ClosetPhoneApp.generated.h"

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API UClosetPhoneApp : public UPhoneApp
{
	GENERATED_BODY()
	
public:
	virtual void Init() override;
};
