// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	____: Initial creation - QS

#pragma once

#include "CoreMinimal.h"
#include "MiniGameGridButtonWidget.h"
#include "MinigameWidget.h"
#include "MiniGamePieceButtonWidget.generated.h"

/**
 * 
 */
class UTextBlock;

UCLASS()
class DIGGINDINOS_API UMiniGamePieceButtonWidget : public UMiniGameGridButtonWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	EGamePieceType ActivePiece = EGamePieceType::Unknown;

	UPROPERTY(BlueprintReadOnly)
	int PieceCount;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UTextBlock> PieceCountText;

	void SetPieceCount(int count);
	int GetPieceCount();

protected:
	void OnHovered() override;
	void OnUnhovered() override;
};
