// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Quinn Stockmann
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	____: Initial creation - QS


#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MinigameWidget.generated.h"

UENUM(BlueprintType)
enum class EGamePieceType : uint8
{
	Unknown			UMETA(DisplayName = "Unknown"),
	Square			UMETA(DisplayName = "Square"),
	BigCorner		UMETA(DisplayName = "BigCorner"),
	SmallCorner		UMETA(DisplayName = "SmallCorner"),
	Line			UMETA(DisplayName = "Line"),
	L				UMETA(DisplayName = "L"),
	T				UMETA(DisplayName = "T")
};

class UGridPanel;
class UUniformGridPanel;
class UButtonUserWidget;
class UMiniGamePieceButtonWidget;
class UMiniGameGridButtonWidget;
class ADigSite;

UCLASS()
class DIGGINDINOS_API UMinigameWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	virtual void NativeConstruct() override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UGridPanel> GridPanel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UGridPanel> BottomGridPanel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UGridPanel> ArtifactGridPanel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UUniformGridPanel> PieceButtonGridPanel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = UI)
	TSubclassOf<UUserWidget> GridButtonWidgetTemplate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = UI)
	TSubclassOf<UUserWidget> BottomGridButtonWidgetTemplate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = UI)
	TSubclassOf<UUserWidget> ArtifactGridButtonWidgetTemplate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Debug")
	bool ArtifactDebugDisplay;

	void OnButtonPressed(UButtonUserWidget* pressedButton);
	void OnButtonHovered(UButtonUserWidget* hoveredButton);
	void OnButtonUnhovered(UButtonUserWidget* unhoveredButton);

	void RotateShape();
	void GenerateArtifacts(ADigSite* digsite);

protected:

	void FindHoveredGridButtons(int anchorIndex);
	void CheckIndiciesAreOnGrid(TArray<int>& indices, int& anchor);
	void GenerateRotatedShape(TArray<FVector2D>& relativeCoordinates);
	void ResetHoveredButtons();
	void EndMinigame();

	UMiniGamePieceButtonWidget* ActivePieceButton = nullptr;
	TMap<EGamePieceType, UMiniGamePieceButtonWidget*> PieceButtons;
	TArray<UMiniGameGridButtonWidget*> HoveredGridButtons;
	TArray<UMiniGameGridButtonWidget*> ArtifactGridButtons;
	TArray<UMiniGameGridButtonWidget*> CoinGridButtons;
	int RotationSteps = 0;
	int LastAnchorIndex = -1;
	int PiecesRemaining = 0;
};
