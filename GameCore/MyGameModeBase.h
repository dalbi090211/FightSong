// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "FightSong/Pawn/EnemyCore/BaseNearEnemy.h"
#include "FightSong/Sound/MusicLibrary.h"
#include "FightSong/Sound/MusicSubSystem.h"
#include "GameFramework/GameModeBase.h"
#include "LevelSequencePlayer.h"
#include "LevelSequenceActor.h"
#include "Kismet/GameplayStatics.h"
#include "Score/ScoreSaveGame.h"
#include "MyGameModeBase.generated.h"

#define ENEMY_TYPE_MAX 2
static constexpr int32 RANK_DISPLAY_RANGE = 7;

UENUM(BlueprintType)
enum class EPlayerName : uint8
{
	HungryHippo,
	SleepyLion,
	AngryCat,
	LazyPanda,
	BraveFox,
	SilentWolf,
	HappyBear,
	Max
};

// 파라미터 없는 디스패처
// DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlayerDied);

// 파라미터 있는 디스패처
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnShowFadeText, const FString&, Text);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnShowScoreFeed, const FString&, Text);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnShowBeat, const int&, Beat);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnShowBeatRatio, const float&, BeatRatio);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnShowScore, const int&, Score);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPlayerHitted, const float&, CurrentHp, const float&, MaxHp);
// DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPlayerHealthChanged, float, NewHealth, float, MaxHealth);

UENUM(BlueprintType)
enum class EGameType : uint8
{
	Rogue      UMETA(DisplayName = "Rogue"),
	Infinity      UMETA(DisplayName = "Infinity"),
};

UENUM(BlueprintType)
enum class EScoreFeedType : uint8
{
	Beat      UMETA(DisplayName = "Beat"),
	Evasion      UMETA(DisplayName = "Evasion"),
};

UCLASS()
class FIGHTSONG_API AMyGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
private : 
	//----------------- 스폰 -----------------------------
	void PlusLevel();
	void spawnIdxToEnemyPawn(int TypeIdx);
	void spawnLevel();
	FString GetRandomPlayerName();
	// 에디터에서 진입 시퀀스 에셋 지정
	UPROPERTY(EditAnywhere, Category = "Intro")
	ULevelSequence* IntroSequence;

	// 런타임 재생 객체 (코드가 생성)
	UPROPERTY()
	ULevelSequencePlayer* IntroSequencePlayer = nullptr;

	UPROPERTY()
	ALevelSequenceActor* IntroSequenceActor = nullptr;
	void StartStageIntro();
	
	UFUNCTION()
	void OnIntroFinished();
	
	TArray<FVector> SpawnedLocations;
	//---- 레벨 ----
	//스폰 비율
	UPROPERTY(EditAnywhere, Category="Spawn")
	TArray<TSubclassOf<ABaseNearEnemy>> EnemyClasses;
	
	float CurrentLevelSpawnAmount = 6.f;
	float AppendLevelSpawnAmount = 0.5f;
	
	float CurrentLevelSpawnRatio[ENEMY_TYPE_MAX] = {
		4.f, 1.f
	};
	
	float AppendLevelSpawnRatio1[ENEMY_TYPE_MAX] = {
		0.1f, 0.3f
	};
	
	//스폰 시 위치
	const float SpawnRadius = 500.f;     // 스폰 반경
	const float MinDistance = 100.f;     // 액터 간 최소 보장 간격
	const int32 MaxAttempts = 50;
	
	int currentLevel = 0;
	
	//-------------- 공격자 지정 ---------------
	TArray<ABaseNearEnemy*> AttackerList; // 현재 공격 중인 적 목록
	int AttackerSize = 1;
	float AttackTickTimer = 0.f;
	const float AttackTickInterval = 1.f; // 매 1초마다 새 공격자 선정

protected:
	virtual void BeginPlay() override;
	
public :
	AMyGameModeBase();
	virtual void Tick(float DeltaTime) override;
	
	//-------------------- 디스패처 ------------------------------
	UPROPERTY(BlueprintAssignable, Category="GameFlow")
	FOnShowFadeText OnShowFadeText;
	UPROPERTY(BlueprintAssignable, Category="GameFlow")
	FOnShowScoreFeed OnScoreFeedText;
	UPROPERTY(BlueprintAssignable, Category="GameFlow")
	FOnShowBeat OnShowBeat;
	UPROPERTY(BlueprintAssignable, Category="GameFlow")
	FOnShowBeatRatio OnShowBeatRatio;
	UPROPERTY(BlueprintAssignable, Category="GameFlow")
	FOnShowScore OnShowScore;
	UPROPERTY(BlueprintAssignable, Category="GameFlow")
	FOnPlayerHitted OnPlayerHitted;
	
	//-------------------- 사망 처리 ------------------------------
	float EndSlowElapsed = 0.f;
	bool bEndSlowing = false;
	const float EndSlowDuration = 3.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int ScoreIdx;
	
	UFUNCTION(BlueprintCallable)
	void StartGameEnd();
	void ShowResultScreen();
	
	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UUserWidget> ResultWidgetClass;
	
	UPROPERTY(BlueprintReadWrite, Category = "UI")
	UUserWidget* ResultWidget;
	
	//-------------------- 스테이지 관리 ------------------------------
	//---- 스폰 ----
	UFUNCTION(BlueprintCallable, Category = "GameFlow")
	void StartLevel(EGameType type, FMusicEntry music);
	FVector GetSpawnPos();
	void ResetSpawnPoints();
	void CheckClear();
	
	UMusicSubSystem* MusicSys = nullptr;
	
	UFUNCTION(BlueprintCallable)
	float GetLastBGM();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<ABaseNearEnemy*> EnemyArray;
	
	//---- 점수 ----
	void startScoreFeed(EScoreFeedType type, int score);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FScoreEntry> ResultEntry;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 ResultIdx;
	
	int GameScore = 0;
	int beatCount = 0;
	float scoreRatio = 1.f;
};
