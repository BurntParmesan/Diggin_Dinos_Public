// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//Author: Felix Turgeon
//Change log: 
//	3-3-2025: Added comment block at top -FT
//	2-14-2025: Initial creation - FT

#pragma once

#include "CoreMinimal.h"
#include "PhoneAppWidget.h"
#include "ClosetPhoneAppWidget.generated.h"

/**
 *
 */

class UImage;
class UButton;
class UTextBlock;

UCLASS()
class DIGGINDINOS_API UClosetPhoneAppWidget : public UPhoneAppWidget
{
	GENERATED_BODY()

public:
	virtual void Init() override;

	//materials
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Materials)
	UMaterial* TRexRedMaterial;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Materials)
	UMaterial* TRexGreenMaterial;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Materials)
	UMaterial* TRexBlueMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Materials)
	UMaterial* DiploRedMaterial;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Materials)
	UMaterial* DiploGreenMaterial;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Materials)
	UMaterial* DiploBlueMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Materials)
	UMaterial* TricRedMaterial;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Materials)
	UMaterial* TricGreenMaterial;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Materials)
	UMaterial* TricBlueMaterial;

	//meshes
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Meshes)
	UStaticMesh* TrexMesh;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Meshes)
	UStaticMesh* DiploMesh;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Meshes)
	UStaticMesh* TricMesh;

	//buttons
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UButton> RedBtn;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UButton> GreenBtn;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UButton> BlueBtn;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UButton> TrexBtn;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UButton> DiploBtn;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UButton> TricBtn;

	//text blocks
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UTextBlock> ColourTxtBlock;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UTextBlock> DinoTxtBlock;

	//texts
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText RedTxt;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText GreenTxt;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText BlueTxt;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText TrexTxt;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText DiploTxt;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText TricTxt;

	/*UFUNCTION()
	void OnStart();
	UFUNCTION()
	void OnStop();*/
	UFUNCTION()
	void ApplyRed();
	UFUNCTION()
	void ApplyGreen();
	UFUNCTION()
	void ApplyBlue();
	UFUNCTION()
	void ApplyTrex();
	UFUNCTION()
	void ApplyDiplo();
	UFUNCTION()
	void ApplyTric();
};