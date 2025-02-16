// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PhoneApp.h"
#include "ArtifactPhoneApp.generated.h"

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API UArtifactPhoneApp : public UPhoneApp
{
	GENERATED_BODY()
	
public:
	 virtual void Init() override;
protected:
	// virtual void Tick(float DeltaTime) override;
	// virtual bool IsTickable() const override ;
 //TStatId GetStatId() const ;

};
