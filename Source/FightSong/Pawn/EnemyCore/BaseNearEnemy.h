// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FightSong/GameCore/WBP_KeyPrompt.h"
#include "FightSong/GameCore/Attack/AttackLibrary.h"
#include "FightSong/Pawn/BaseCharacter.h"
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
	Watching,
	Spawning,
	Dead
};

UCLASS()
class FIGHTSONG_API ABaseNearEnemy : public ABaseCharacter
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
	
	//Follow Move ----------------------------------------------------------
	
	UPROPERTY(EditAnywhere, Category="Enemy")
	float FollowMoveSpeed = 300.0f;
	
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
	float FoolMoveSpeed = 235.0f;
	
	void EnterFoolMove();
	
	//Timer ------------------------------------------------------------------
	

protected:
	
	float StateChangeTimer = 0.f;
	float HittedWait = 3.f;
	float FoolWait = 3.f;
	
	float AttackWait = 5.f;
	float AttackCoolTime = 0.f;
	
	UPROPERTY(EditAnywhere, Category="Enemy")
	float ViewMinRadius = 525.f;
	
	UPROPERTY(EditAnywhere, Category="Enemy")
	float ViewMaxRadius = 800.f;
	
	float SpawnElapsed = 0.f;

	UPROPERTY(EditAnywhere, Category="Enemy|Spawn")
	float SpawnDuration = 1.0f;

	FRotator FoolTargetRot;
	
	void setRotateToTarget();
	void setRotateToTarget(float DeltaTime);
	
	//state용
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Animation")
	UAnimMontage* TeaBaggingMontage;
	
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
	
	UFUNCTION()
	void OnDeathMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	UAnimMontage* GetDeathMontage() const;

	UPROPERTY()
	TArray<TObjectPtr<UMaterialInstanceDynamic>> DissolveMats;

	bool bDissolving = false;
	float DissolveElapsed = 0.f;

	UPROPERTY(EditAnywhere, Category="Combat|Death")
	float DissolveDuration = 1.2f;
	
public : 
	ABaseNearEnemy();
	
	void PlayExecutedReaction();
	void StopMovementAndClearInput();
	
	bool bExecutablePrompt = false;

	UPROPERTY(EditAnywhere, Category="Combat|Execution")
	float ExecutableHealthRatio = 0.3f;
	
	UFUNCTION(BlueprintCallable)
	void AttackPunch();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool CanMove = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EEnemyState state = EEnemyState::Idle;
	
	UPROPERTY(BlueprintReadOnly)
	float MoveForward;
	
	UPROPERTY(EditAnywhere, Category="Combat|Death")
	TObjectPtr<UNiagaraSystem> DeathSparkleVFX;
	
	virtual void StartDissolve();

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
	bool canAttack = true;
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UWidgetComponent> PromptWidget;

	UPROPERTY()
	TObjectPtr<UWBP_KeyPrompt> PromptRef;
	
	UFUNCTION(BlueprintCallable)
	void ShowPrompt(bool bExecution);
	
	UFUNCTION(BlueprintCallable)
	void HidePrompt();
	
	UPROPERTY(BlueprintReadOnly)
	bool bBeingExecuted = false;
	
	bool IsExecutable() const
	{
		return bExecutablePrompt
			&& state != EEnemyState::Dead
			&& state != EEnemyState::Spawning;
	}
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat|Death")
	TObjectPtr<UAnimMontage> ExecutedReactionMontage;
};
