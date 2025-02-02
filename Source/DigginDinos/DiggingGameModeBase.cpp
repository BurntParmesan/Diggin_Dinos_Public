// Fill out your copyright notice in the Description page of Project Settings.


#include "DiggingGameModeBase.h"
#include "DinoCharacter.h"

ADiggingGameModeBase::ADiggingGameModeBase(): 
	Character(nullptr)
{
}

void ADiggingGameModeBase::BeginPlay()
{
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	Character = GetWorld()->SpawnActor<ADinoCharacter>(ADinoCharacter::StaticClass(), FVector(0, 0, 100), FRotator(), SpawnParams);
}