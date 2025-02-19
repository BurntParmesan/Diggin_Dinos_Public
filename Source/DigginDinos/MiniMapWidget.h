// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MiniMapWidget.generated.h"

UENUM(BlueprintType)
enum class EActive : uint8
{
	Unknown		UMETA(DisplayName = "Unknown"),
	Active		UMETA(DisplayName = "Active"),
	Inactive	UMETA(DisplayName = "Inactive")
};

UCLASS()
class DIGGINDINOS_API UMiniMapWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	virtual void NativeConstruct() override;

public:
	EActive Active = EActive::Unknown;
};
