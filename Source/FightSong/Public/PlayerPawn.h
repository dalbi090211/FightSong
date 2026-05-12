// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FightSong/Private/BasePawn.h"
#include "PlayerPawn.generated.h"

UCLASS()
class FIGHTSONG_API APlayerPawn : public ABasePawn
{
	GENERATED_BODY()

private :
	UPROPERTY(VisibleAnywhere, Category = "Components")
	class USpringArmComponent* SpringArm;
	
	UPROPERTY(VisibleAnywhere, Category = "Components")
	class UCameraComponent* Camera;

public:
	APlayerPawn();
};
