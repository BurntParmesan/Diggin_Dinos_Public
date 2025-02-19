// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MiniGameGridButtonWidget.h"
#include "MinigameWidget.h"
#include "MiniGamePieceButtonWidget.generated.h"

/**
 * 
 */
UCLASS()
class DIGGINDINOS_API UMiniGamePieceButtonWidget : public UMiniGameGridButtonWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	EGamePieceType ActivePiece = EGamePieceType::Unknown;

	UPROPERTY(BlueprintReadOnly)
	int PieceCount;

protected:
	void OnHovered() override;
	void OnUnhovered() override;
};
