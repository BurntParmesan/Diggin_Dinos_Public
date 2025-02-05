// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ButtonUserWidget.h"
#include "MinigameWidget.h"
#include "MiniGamePieceButtonWidget.generated.h"

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API UMiniGamePieceButtonWidget : public UButtonUserWidget
{
	GENERATED_BODY()
	
public:
	EGamePieceType ActivePiece = EGamePieceType::Unknown;

	void RandomizePiece();
};
