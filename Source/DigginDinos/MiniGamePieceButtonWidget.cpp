// Fill out your copyright notice in the Description page of Project Settings.


#include "MiniGamePieceButtonWidget.h"
#include "GameConstants.h"

void UMiniGamePieceButtonWidget::RandomizePiece()
{
	ActivePiece = EGamePieceType(FMath::RandRange(1, GameConstants::NumMiniGamePieceTypes));
	
	switch (ActivePiece)
	{
	case EGamePieceType::O:
		break;
	case EGamePieceType::I:
		break;
	case EGamePieceType::S:
		break;
	case EGamePieceType::Z:
		break;
	case EGamePieceType::L:
		break;
	case EGamePieceType::J:
		break;
	case EGamePieceType::T:
		break;
	}
}
