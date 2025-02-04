// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DigSite.generated.h"

UENUM(BlueprintType)
enum class EDigSiteType : uint8
{
	Unknown			UMETA(DisplayName = "Unknown"),
	Beach			UMETA(DisplayName = "Beach"),
	Field			UMETA(DisplayName = "Field"),
	Mountain		UMETA(DisplayName = "Mountain"),
	Jungle			UMETA(DisplayName = "Jungle")
};

UCLASS()
class DIGGINDINOS_API ADigSite : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADigSite();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	EDigSiteType Type;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	void SetDigSiteType(EDigSiteType type);

	EDigSiteType GetDigSiteType();

};
