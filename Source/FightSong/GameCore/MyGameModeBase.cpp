#include "MyGameModeBase.h"

#include "ToolWidgetsSlateTypes.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "FightSong/Pawn/EnemyCore/EnemyPawn/SprintNearEnemy.h"
#include "FightSong/Pawn/PlayerCore/PlayerCharacter.h"
#include "FightSong/Sound/MusicLibrary.h"
#include "FightSong/Sound/MusicSubSystem.h"
#include "Score/ScoreSubSystem.h"

AMyGameModeBase::AMyGameModeBase()
{
	PrimaryActorTick.bCanEverTick = true;
	DefaultPawnClass = nullptr;
}

void AMyGameModeBase::BeginPlay()
{
	Super::BeginPlay();
    
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (PC)
	{
		PC->bShowMouseCursor = false;
		FInputModeGameOnly InputMode;
		PC->SetInputMode(InputMode);
		FSlateApplication::Get().SetAllUserFocusToGameViewport();
	}
    
	MusicSys = GetGameInstance()->GetSubsystem<UMusicSubSystem>();
	if (!MusicSys) return;
    
	UMusicLibrary* Lib = MusicSys->GetCommonLibrary();
	if (!Lib || Lib->MusicList.IsEmpty()) return;
	StartLevel(EGameType::Rogue, Lib->MusicList[0]);
}

void AMyGameModeBase::StartStageIntro()
{
	// 시퀀스 에셋이 없으면 연출 스킵하고 바로 스폰
	if (!IntroSequence)
	{
		spawnLevel();
		return;
	}

	// 연출 중 입력 차단
	if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
	{
		if (APawn* P = PC->GetPawn()) P->DisableInput(PC);
	}

	// 재생기 생성
	FMovieSceneSequencePlaybackSettings Settings;
	IntroSequencePlayer = ULevelSequencePlayer::CreateLevelSequencePlayer(
		GetWorld(), IntroSequence, Settings, IntroSequenceActor);

	if (IntroSequencePlayer)
	{
		IntroSequencePlayer->OnFinished.AddDynamic(this, &AMyGameModeBase::OnIntroFinished);
		IntroSequencePlayer->Play();
	}
	else
	{
		// 생성 실패 시에도 게임은 진행되게
		spawnLevel();
	}
}

void AMyGameModeBase::OnIntroFinished()
{
	spawnLevel();

	if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
	{
		if (APawn* P = PC->GetPawn()) P->EnableInput(PC);

		// 혹시 모를 입력 모드/뷰 복구
		FInputModeGameOnly InputMode;
		PC->SetInputMode(InputMode);
		// 시네카메라 썼으면 여기서 SetViewTargetWithBlend로 플레이어 복귀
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
		Enemy->SpawnDefaultController();
		EnemyArray.Push(Enemy);
	}
}

void AMyGameModeBase::spawnLevel()
{
	//스폰 확률 저장용
	TArray<float> SpawnThresholdArr;
	
	//현재 몇 스테이지인 지 ui에 표기
	currentLevel++;
	FString Text = FString::Printf(TEXT("스테이지 : %d"), currentLevel);
	OnShowFadeText.Broadcast(Text);
	
	//스폰 시 각 enemy가 스폰될 확률을 계산
	SpawnThresholdArr.Init(0.0f, ENEMY_TYPE_MAX);
	SpawnThresholdArr[0] = CurrentLevelSpawnRatio[0];
	for (int32 i = 1; i < ENEMY_TYPE_MAX; ++i)
	{
		SpawnThresholdArr[i] = SpawnThresholdArr[i - 1] + CurrentLevelSpawnRatio[i];
	}
	
	//계산한 확률을 기반으로 spawn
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
	if (EnemyArray.IsEmpty())
	{
		ResetSpawnPoints();
		spawnLevel();
	}
}

void AMyGameModeBase::startScoreFeed(EScoreFeedType type, int score)
{
	FString sb;
    
	switch (type)
	{
	case EScoreFeedType::Evasion :
		sb = FString::Printf(TEXT("회피 : %d"), score);
		break;
	case EScoreFeedType::Beat:
		beatCount++;
		scoreRatio = 1.f + FMath::Loge(static_cast<float>(beatCount)) / FMath::Loge(20.f);
		GameScore += score * scoreRatio;
		
		OnShowBeat.Broadcast(beatCount);
		OnShowBeatRatio.Broadcast(scoreRatio);
		OnShowScore.Broadcast(GameScore);
		
		sb = FString::Printf(TEXT("비트 %d"), score);
		break;
	default:
		sb = FString::Printf(TEXT("%d"), score);
		break;
	}
    
	OnScoreFeedText.Broadcast(sb);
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

void AMyGameModeBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	//플레이어 사망, 결과 창 표기 시 연출
	if (bEndSlowing)
	{
		float RealDelta = DeltaTime / UGameplayStatics::GetGlobalTimeDilation(GetWorld());
		EndSlowElapsed += RealDelta;
		float Alpha = FMath::Clamp(EndSlowElapsed / EndSlowDuration, 0.f, 1.f);

		// 시간
		float Dilation = FMath::Lerp(1.0f, 0.4f, Alpha);
		UGameplayStatics::SetGlobalTimeDilation(GetWorld(), Dilation);

		if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
		{
			if (APlayerCharacter* Player = Cast<APlayerCharacter>(PC->GetPawn()))
			{
				// 채도
				float Sat = FMath::Lerp(1.f, 0.4f, Alpha);
				Player->Camera->PostProcessSettings.bOverride_ColorSaturation = true;
				Player->Camera->PostProcessSettings.ColorSaturation = FVector4(Sat, Sat, Sat, 1.f);
				Player->SpringArm->TargetArmLength = FMath::Lerp(400.f, 200.f, Alpha);
			}
		}

		if (Alpha >= 1.f) { bEndSlowing = false; ShowResultScreen(); }
		return;
	}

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
					&& Enemy->state != EEnemyState::Hitted	// Hitted 중인 애 제외
					&& Enemy->state != EEnemyState::TeaBagging
					&& Enemy->canAttack	//attack 중인애
					&& !AttackerList.Contains(Enemy);
			});

		if (Candidates.IsEmpty()) break;

		// 랜덤으로 1명 선택
		ABaseNearEnemy* Next = Candidates[FMath::RandRange(0, Candidates.Num() - 1)];
		Next->EnterAttackMove();
		AttackerList.Add(Next);
	}
}

float AMyGameModeBase::GetLastBGM()
{
	float Result = MusicSys->GetBGMRemainingSeconds();
	if (Result <= 0.f) StartGameEnd();
	return Result;
}

void AMyGameModeBase::StartGameEnd()
{
	if (bEndSlowing) return;
	bEndSlowing = true;
	EndSlowElapsed = 0.f;
	if (UScoreSubsystem* SS = GetGameInstance()->GetSubsystem<UScoreSubsystem>())
	{
		ResultIdx = SS->SaveScore(GameScore, GetRandomPlayerName());
		ResultEntry = SS->GetAround(ResultIdx, RANK_DISPLAY_RANGE);
	}
}

FString AMyGameModeBase::GetRandomPlayerName()
{
	// 0 ~ Max-1 중 랜덤
	int32 RandIdx = FMath::RandRange(0, (int32)EPlayerName::Max - 1);
	EPlayerName Picked = (EPlayerName)RandIdx;

	switch (Picked)
	{
	case EPlayerName::HungryHippo: return TEXT("배고픈 하마");
	case EPlayerName::SleepyLion:  return TEXT("졸린 사자");
	case EPlayerName::AngryCat:    return TEXT("화난 고양이");
	case EPlayerName::LazyPanda:   return TEXT("게으른 판다");
	case EPlayerName::BraveFox:    return TEXT("용감한 여우");
	case EPlayerName::SilentWolf:  return TEXT("조용한 늑대");
	case EPlayerName::HappyBear:   return TEXT("행복한 곰");
	default:                       return TEXT("이름없음");
	}
}

void AMyGameModeBase::ShowResultScreen()
{
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (!PC) return;

	// dilation은 1.0 유지하고 Pause로 멈추는 게 자연스러움
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1.f);  // 원복

	if (APawn* Pawn = PC->GetPawn())
		Pawn->DisableInput(PC);

	UGameplayStatics::SetGamePaused(GetWorld(), true);
	if (MusicSys) MusicSys->StopBGM();

	if (ResultWidgetClass)
	{
		ResultWidget = CreateWidget<UUserWidget>(GetWorld(), ResultWidgetClass);
		if (ResultWidget)
		{
			ResultWidget->AddToViewport();
			FInputModeUIOnly InputMode;
			InputMode.SetWidgetToFocus(ResultWidget->TakeWidget());
			PC->SetInputMode(InputMode);
			PC->bShowMouseCursor = true;
		}
	}
}

void AMyGameModeBase::StartLevel(EGameType type, FMusicEntry music)
{
	currentLevel = 0;
	MusicSys->PlayBGM(MusicSys->GetCommonLibrary()->MusicList[MusicSys->CurrentMusicIdx].Event);

	StartStageIntro();
}
