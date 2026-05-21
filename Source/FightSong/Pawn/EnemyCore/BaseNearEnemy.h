// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FightSong/Pawn/BasePawn.h"
#include "BaseNearEnemy.generated.h"

UENUM(BlueprintType)
enum class EEnemyState : uint8
{
	Null,
	Idle,
	Attack,
	Hitted,
	Follow,
	TeaBagging,
	FoolMove
};

UCLASS()
class FIGHTSONG_API ABaseNearEnemy : public ABasePawn
{
	GENERATED_BODY()
	
private:
	//state용 variables
	UFUNCTION(BlueprintCallable)
	virtual void FollowMove(float DeltaTime);
	
	UFUNCTION(BlueprintCallable)
	virtual void IdleMove(float DeltaTime);
	
	UFUNCTION(BlueprintCallable)
	virtual void TeaBaggingMove(float DeltaTime);
	
	UPROPERTY(EditAnywhere, Category="Enemy")
	float ViewMinRadius = 450.f;
	
	UPROPERTY(EditAnywhere, Category="Enemy")
	float ViewMaxRadius = 650.f;
	
	//Follow Move ----------------------------------------------------------
	FVector FollowTargetLocation;
	UPROPERTY(EditAnywhere, Category="Enemy")
	float FollowMoveSpeed = 600.0f;
	
	void EnterFollowMove();
	
	//Fool Move ------------------------------------------------------------
	
	UFUNCTION(BlueprintCallable)
	virtual void FoolMove(float DeltaTime);
	
	UPROPERTY(EditAnywhere, Category="Enemy")
	float FoolMoveRadius = 600.0f;
	
	UPROPERTY(EditAnywhere, Category="Enemy")
	float FoolMoveSpeed = 200.0f;
	
	void EnterFoolMove();
	float FoolMoveTimer = 0.f;
	FRotator FoolTargetRot;
	
	void setRotateToTarget(float DeltaTime);

protected:
	
	//state용
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Animation")
	UAnimMontage* TeaBaggingMontage;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Animation")
	UAnimMontage* AttackMontage;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Animation")
	UAnimMontage* IdleMontage;
	
	UPROPERTY()
	APlayerController* PC;
	
	virtual void HandleDeath() override;
	virtual void HandleHealthChanged(float NewHealth, float MaxHealth) override;
	virtual void ResultMoveOffset(float DeltaTime) override;
	
	
	UFUNCTION(BlueprintCallable)
	virtual void AttackMove() 
	{
	}
	
	UFUNCTION(BlueprintCallable)
	virtual void HittedMove() 
	{
	}
	
public : 
	ABaseNearEnemy();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool CanMove = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EEnemyState state = EEnemyState::Idle;
	
	UPROPERTY(BlueprintReadOnly)
	float MoveForward;

	UPROPERTY(BlueprintReadOnly)
	float MoveRight;
	
	//가만히 있게 만들려면 나중에 none으로만 변경하고 idle 재생하다고 변경
	UFUNCTION(BlueprintCallable)
	void SetIdle()
	{
		AnimInst->Montage_Play(IdleMontage);
		state = EEnemyState::Idle;
	}
	
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
};
