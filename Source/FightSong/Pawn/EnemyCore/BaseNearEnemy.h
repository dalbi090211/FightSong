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
	FoolMove,
	Watching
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
	
	UFUNCTION(BlueprintCallable)
	virtual void WatchingMove(float DeltaTime);
	
	UPROPERTY(EditAnywhere, Category="Enemy")
	float ViewMinRadius = 450.f;
	
	UPROPERTY(EditAnywhere, Category="Enemy")
	float ViewMaxRadius = 650.f;
	
	//Follow Move ----------------------------------------------------------
	FVector FollowTargetLocation;
	
	UPROPERTY(EditAnywhere, Category="Enemy")
	float FollowMoveSpeed = 230.0f;
	
	void EnterFollowMove();
	void EnterWatchingMove();
	void EnterHittedMove();
	
	void OutHittedMove();
	
	bool checkPlayerFollow();
	
	//Fool Move ------------------------------------------------------------
	
	UFUNCTION(BlueprintCallable)
	virtual void FoolMove(float DeltaTime);
	
	UPROPERTY(EditAnywhere, Category="Enemy")
	float FoolMoveRadius = 500.0f;
	
	UPROPERTY(EditAnywhere, Category="Enemy")
	float FoolMoveSpeed = 170.0f;
	
	void EnterFoolMove();
	
	//Timer ------------------------------------------------------------------
	

protected:
	
	float StateChangeTimer = 0.f;
	float HittedWait = 3.f;
	float AttackWait = 4.f;
	float FoolWait = 3.f;
	
	FRotator FoolTargetRot;
	
	void setRotateToTarget();
	void setRotateToTarget(float DeltaTime);
	
	//state용
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Animation")
	UAnimMontage* TeaBaggingMontage;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Animation")
	UAnimMontage* AttackMontage;
	
	UPROPERTY()
	APlayerController* PC;
	
	virtual void HandleDeath() override;
	virtual void HandleHealthChanged(float NewHealth, float MaxHealth) override;
	virtual void ResultMoveOffset(float DeltaTime) override;
	
	UFUNCTION(BlueprintCallable)
	virtual void AttackMove(float DeltaTime){}
	
	UFUNCTION(BlueprintCallable)
	virtual void HittedMove(float DeltaTime);
	
	virtual void PlayAttackMontage() {};
	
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
		bIsAttacking = false;
		InputDirection = FVector::ZeroVector;
		FoolTargetRot = FRotator::ZeroRotator;
		state = EEnemyState::Idle;
	}
	
	void EnterAttackMove();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
};
