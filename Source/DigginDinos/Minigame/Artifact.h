//// Copyright Sandcastle games - Created for Algonquin college GAM1528_020
//
//#pragma once
//
//#include "CoreMinimal.h"
//#include "UObject/NoExportTypes.h"
//#include "ArtifactList.h"
//#include "Artifact.generated.h"
//
///**
// * 
// */
//UCLASS()
//class DIGGINDINOS_API AArtifact : public AActor
//{
//	GENERATED_BODY()
//	public:
//		AArtifact();
//	//this is a bandaid solution before we merge
//	void Init(ArtifactList::Artifact in) {
//		Name = in.Name;
//		RelativeCoords = in.RelativeCoords;
//	};
//	UPROPERTY(Replicated)
//	FString Name;
//
//	UPROPERTY(Replicated)
//	TArray<FVector2D> RelativeCoords;
//	//TODO add image filepath after assets are done
//
//	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
//
//};
