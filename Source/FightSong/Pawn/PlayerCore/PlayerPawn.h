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

protected:
	
	virtual void HandleDeath() override;
	virtual void HandleHealthChanged(float NewHealth, float MaxHealth) override;
	
	
public:
	APlayerPawn();
	
	void FBMove(float Value);
	void LBMove(float Value);
	
	UFUNCTION(BlueprintImplementableEvent, Category="Combat")
	void LAttack();
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	float ContAtkRadius;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	float CancelAtkRadius;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Combat")
	TObjectPtr<UAnimMontage> AttackMontage;
	
protected:
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
};
