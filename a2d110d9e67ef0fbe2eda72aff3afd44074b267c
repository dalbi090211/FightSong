// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FightSong/Pawn/EnemyCore/BaseNearEnemy.h"
#include "FightSong/Sound/MusicLibrary.h"
#include "GameFramework/GameModeBase.h"
#include "MyGameModeBase.generated.h"

#define ENEMY_TYPE_MAX 2

UENUM(BlueprintType)
enum class EGameType : uint8
{
	Rogue      UMETA(DisplayName = "Rogue"),
	Infinity      UMETA(DisplayName = "Infinity"),
};

UCLASS()
class FIGHTSONG_API AMyGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
private : 
	void spawnIdxToEnemyPawn(int TypeIdx);
	void spawnLevel();
	void PlusLevel();
	
	float CurrentLevelSpawnAmount = 6.f;
	float AppendLevelSpawnAmount = 0.5f;
	
	float CurrentLevelSpawnRatio[ENEMY_TYPE_MAX] = {
		4.f, 1.f
	};
	
	float AppendLevelSpawnRatio1[ENEMY_TYPE_MAX] = {
		0.1f, 0.3f
	};
	
	UPROPERTY(EditAnywhere, Category="Spawn")
	TArray<TSubclassOf<ABaseNearEnemy>> EnemyClasses;
	
	TArray<FVector> SpawnedLocations;

	// 설정값
	const float SpawnRadius = 500.f;     // 스폰 반경
	const float MinDistance = 100.f;     // 액터 간 최소 보장 간격
	const int32 MaxAttempts = 50;
	
	int AttackerSize = 2;
	TArray<ABaseNearEnemy*> AttackerList; // 현재 공격 중인 적 목록

	float AttackTickTimer = 0.f;
	const float AttackTickInterval = 1.f; // 매 1초마다 새 공격자 선정
	
public :
	AMyGameModeBase();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<ABaseNearEnemy*> EnemyArray;
	
	UFUNCTION(BlueprintImplementableEvent, Category="GameFlow")
	void StartRogue();
	UFUNCTION(BlueprintImplementableEvent, Category="GameFlow")
	void StartInfinity();
	UFUNCTION(BlueprintImplementableEvent, Category="GameFlow")
	void OnPlayerDied();
	UFUNCTION(BlueprintImplementableEvent, Category="GameFlow")
	void OnPlayerHealthChanged();
	UFUNCTION(BlueprintCallable, Category = "GameFlow")
	void StartLevel(EGameType type, FMusicEntry music);
	
	FVector GetSpawnPos();
	void ResetSpawnPoints();
	void CheckClear();
	
	virtual void Tick(float DeltaTime) override;
	
protected:
	virtual void BeginPlay() override;
	
};
