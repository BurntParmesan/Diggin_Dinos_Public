// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PhoneWidget.generated.h"

/**
 * 
 */

UENUM(BlueprintType)
enum class EPhoneState : uint8
{
	Unknown			UMETA(DisplayName = "Unknown"),
	Active			UMETA(DisplayName = "Active"),
	Inactive		UMETA(DisplayName = "Inactive")
};
class UUniformGridPanel;
class UPhoneApp;
class UOverlay;
UCLASS()
class DIGGINDINOS_API UPhoneWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	//virtual void SynchronizeProperties() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	TArray<TSubclassOf<UPhoneApp>> AppTemplates;

	//UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	//TSubclassOf<APhoneApp> ActiveApp;

	//UI Eelements
	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UUniformGridPanel> GridPanel;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UOverlay> AppCanvas;

	UPROPERTY()
	class UPhoneContainerWidget* containerWidget;

	UFUNCTION()
	void SetState(EPhoneState newState);

	UFUNCTION()
	void ToggleState();

	UFUNCTION()
	void CloseAllApps();

	UFUNCTION()
	void Init(UPhoneContainerWidget* container);
protected:
	EPhoneState state;

	TArray<UPhoneApp*> Apps;
};
