// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ButtonUserWidget.h"
#include "CharCustomButtonWidget.generated.h"

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API UCharCustomButtonWidget : public UButtonUserWidget
{
	GENERATED_BODY()
	
public:
	virtual void NativeConstruct() override;

protected:
	virtual void OnClicked() override;
};
