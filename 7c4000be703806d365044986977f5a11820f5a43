#include "MyGameModeBase.h"

#include "FightSong/Pawn/PlayerCore/PlayerPawn.h"
#include "FightSong/Sound/MusicLibrary.h"
#include "FightSong/Sound/MusicSubSystem.h"

AMyGameModeBase::AMyGameModeBase()
{
	PrimaryActorTick.bCanEverTick = true;

	static ConstructorHelpers::FClassFinder<APlayerPawn>PawnBPClass(
		TEXT("/Game/Prefabs/BP_Player.BP_Player_C")	
	);
	
	if (PawnBPClass.Succeeded())
	{
		DefaultPawnClass = PawnBPClass.Class;
	}
}

void AMyGameModeBase::spawnIdxToEnemyPawn(int TypeIdx)
{
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = 
		ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
	
	ABaseNearEnemy* Enemy = GetWorld()->SpawnActor<ABaseNearEnemy>(
		EnemyClasses[TypeIdx],
		GetSpawnPos(),
		FRotator::ZeroRotator,
		Params
	);
    
	if (Enemy)
	{
		EnemyArray.Push(Enemy);
	}
}

void AMyGameModeBase::spawnLevel()
{
	TArray<float> SpawnThresholdArr;
	SpawnThresholdArr.Init(0.0f, ENEMY_TYPE_MAX);

	SpawnThresholdArr[0] = CurrentLevelSpawnRatio[0];

	for (int32 i = 1; i < ENEMY_TYPE_MAX; ++i)
	{
		SpawnThresholdArr[i] = SpawnThresholdArr[i - 1] + CurrentLevelSpawnRatio[i];
	}
	
	int32 SpawnCount = FMath::FloorToInt(CurrentLevelSpawnAmount);
	for (int32 i = 0; i < SpawnCount; i++)
	{
		float selectValue = FMath::FRandRange(0.f, SpawnThresholdArr[ENEMY_TYPE_MAX-1]);
		for (int j = 0; j < ENEMY_TYPE_MAX; j++)
		{
			if (selectValue <= SpawnThresholdArr[j])
			{
				spawnIdxToEnemyPawn(j);
				break;
			}
		}
	}
	PlusLevel();
}

void AMyGameModeBase::PlusLevel()
{
	CurrentLevelSpawnAmount += AppendLevelSpawnAmount;
	for (int i = 0; i < ENEMY_TYPE_MAX; i++)
	{
		CurrentLevelSpawnRatio[i] += AppendLevelSpawnRatio1[i];
	}
}

void AMyGameModeBase::CheckClear()
{	
	UE_LOG(LogTemp, Warning, TEXT("checkclear - remaining: %d"), EnemyArray.Num());
	if (EnemyArray.IsEmpty())
	{
		UE_LOG(LogTemp, Warning, TEXT("empty"));
		ResetSpawnPoints();
		spawnLevel();
	}
}

FVector AMyGameModeBase::GetSpawnPos()
{
	FVector Origin = FVector::ZeroVector;
	float MinDistSq = FMath::Square(MinDistance);

	for (int32 Attempt = 0; Attempt < MaxAttempts; ++Attempt)
	{
		FVector2D RandomPos2D = FMath::RandPointInCircle(SpawnRadius);
		FVector CandidatePos = Origin + FVector(RandomPos2D.X, RandomPos2D.Y, 0.f);

		bool bIsValidPosition = true;
		for (const FVector& ExistingPos : SpawnedLocations)
		{
			if (FVector::DistSquaredXY(CandidatePos, ExistingPos) < MinDistSq)
			{
				bIsValidPosition = false;
				break;
			}
		}

		if (bIsValidPosition)
		{
			// 위에서 아래로 트레이스해서 바닥 찾기
			FVector TraceStart = CandidatePos + FVector(0, 0, 1000.f);
			FVector TraceEnd   = CandidatePos - FVector(0, 0, 1000.f);
			FHitResult Hit;

			if (GetWorld()->LineTraceSingleByChannel(Hit, TraceStart, TraceEnd, ECC_WorldStatic))
			{
				CandidatePos = Hit.ImpactPoint + FVector(0, 0, 90.f); // 캡슐 절반 높이만큼 올려줌
			}

			SpawnedLocations.Add(CandidatePos);
			return CandidatePos;
		}
	}

	return Origin;
}

void AMyGameModeBase::ResetSpawnPoints()
{
	// 게임 재시작이나 다음 웨이브 시작 시 호출하여 배열을 비워줍니다.
	SpawnedLocations.Empty();
}

void AMyGameModeBase::BeginPlay()
{
	Super::BeginPlay();

	//debug
	UMusicSubSystem* MusicSys = GetGameInstance()->GetSubsystem<UMusicSubSystem>();
	StartLevel(EGameType::Rogue, MusicSys->GetCommonLibrary()->MusicList[0]);
}

void AMyGameModeBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	AttackerList.RemoveAll([](ABaseNearEnemy* Enemy)
	{
		return !Enemy || Enemy->state != EEnemyState::Attack;
	});

	// 1초 간격으로 새 공격자 선정
	AttackTickTimer -= DeltaTime;
	if (AttackTickTimer > 0.f) return;
	AttackTickTimer = AttackTickInterval;

	// 슬롯 남아있으면 새 공격자 추가
	while (AttackerList.Num() < AttackerSize)
	{
		// 현재 공격 중이지 않은 적 필터링
		TArray<ABaseNearEnemy*> Candidates = EnemyArray.FilterByPredicate(
			[&](ABaseNearEnemy* Enemy)
			{
				return Enemy 
					&& Enemy->state != EEnemyState::Attack  // Attack 중인 애 제외
					&& !AttackerList.Contains(Enemy);
			});

		if (Candidates.IsEmpty()) break;

		// 랜덤으로 1명 선택
		ABaseNearEnemy* Next = Candidates[FMath::RandRange(0, Candidates.Num() - 1)];
		Next->EnterAttackMove();
		AttackerList.Add(Next);
	}
}

void AMyGameModeBase::StartLevel(EGameType type, FMusicEntry music)
{
	UMusicSubSystem* MusicSys = GetGameInstance()->GetSubsystem<UMusicSubSystem>();
	
	//debug
	MusicSys->PlayBGM(music.Event, music.BPM);
	spawnLevel();
	
	//추후 개발용
	// switch (type)
	// {
	// 	case EGameType::Rogue:
	// 		StartRogue();
	// 		break;
	// 	case EGameType::Infinity:
	// 		StartInfinity();
	// 		break;	
	// }
}
