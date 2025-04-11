// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-7-2025: Initial creation - QS

#pragma once

#include "CoreMinimal.h"
#include "MiniGameGridButtonWidget.h"
#include <Minigame.h>
#include "MinigameWidget.h"
#include "MiniGamePieceButtonWidget.generated.h"

/**
 * 
 */
class UTextBlock;
class AMinigamePiece;
UCLASS()
class DIGGINDINOS_API UMiniGamePieceButtonWidget : public UMiniGameGridButtonWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	EGamePieceType ActivePiece = EGamePieceType::Square;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UTextBlock> PieceCountText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UObject> ButtonIcon;

	void SetPieceData(EGamePieceType type, int count);
	void SetPieceCount(int count);
	int GetPieceCount();

protected:
	void OnHovered() override;
	void OnUnhovered() override;

private:
	int Count;
};
