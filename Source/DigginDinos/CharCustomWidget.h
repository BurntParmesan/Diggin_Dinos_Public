// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Chris Schwarz
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	____: Initial creation - CS

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CharCustomWidget.generated.h"

UENUM(BlueprintType)
enum class EModelType : uint8
{
	Unknown			UMETA(DisplayName = "Unknown"),
	TRex			UMETA(DisplayName = "TRex"),
	LongNeck		UMETA(DisplayName = "LongNeck"),
	Triceratops		UMETA(DisplayName = "Triceratops")
};

UENUM(BlueprintType)
enum class EMaterialType : uint8
{
	Unknown			UMETA(DisplayName = "Unknown"),
	Pallet_1		UMETA(DisplayName = "Pallet_1"),
	Pallet_2		UMETA(DisplayName = "Pallet_2"),
	Pallet_3		UMETA(DisplayName = "Pallet_3")
};

class UButtonUserWidget;
class UCharCustomButtonWidget;

UCLASS()
class DIGGINDINOS_API UCharCustomWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	virtual void NativeConstruct() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Model Type")
	EModelType ModelType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Material Type")
	EMaterialType MaterialType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = UI)
	TSubclassOf<UCharCustomButtonWidget> ButtonWidgetTemplate;

	void OnButtonPressed(UButtonUserWidget* pressedButton);

	EModelType GetModelType() { return Model; }
	void SetModelType(EModelType modelType) { Model = modelType; }

	EMaterialType GetMaterialType() { return Material; }
	void SetMaterialType(EMaterialType materialType) { Material = materialType; }

protected:
	UCharCustomButtonWidget* button;

public:
	EModelType Model = EModelType::Unknown;
	EMaterialType Material = EMaterialType::Unknown;
};
