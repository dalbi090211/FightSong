#include "SprintNearEnemy.h"

#include "Components/CapsuleComponent.h"
#include "FightSong/Pawn/PlayerCore/PlayerCharacter.h"
#include "Kismet/GameplayStatics.h"

ASprintNearEnemy::ASprintNearEnemy()
{
	OutlineMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Outline"));
	OutlineMesh->SetupAttachment(GetMesh());
	
	DashHitBox = CreateDefaultSubobject<UCapsuleComponent>(TEXT("DashHitBox"));
	DashHitBox->SetupAttachment(RootComponent);
	DashHitBox->SetRelativeLocation(FVector(80.f, 0.f, 0.f));
	DashHitBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	DashHitBox->OnComponentBeginOverlap.AddDynamic(this, &ASprintNearEnemy::OnDashHit);
	DashHitBox->SetCollisionObjectType(ECC_WorldDynamic);
	DashHitBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	DashHitBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	DashHitBox->SetGenerateOverlapEvents(true);
}

void ASprintNearEnemy::BeginPlay()
{
	Super::BeginPlay();
	ViewMinRadius = sprintViewMinRadius;
	ViewMaxRadius = sprintViewMaxRadius;
	
	if (OutlineMesh) // null 체크 추가
	{
		OutlineDynMat0 = OutlineMesh->CreateAndSetMaterialInstanceDynamic(0);
		OutlineDynMat1 = OutlineMesh->CreateAndSetMaterialInstanceDynamic(1);
	}
}

void ASprintNearEnemy::StartRun()
{
	DashHitBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	OutlineDynMat0->SetScalarParameterValue(TEXT("OutlineThickness"), 0.7f);
	OutlineDynMat1->SetScalarParameterValue(TEXT("OutlineThickness"), 0.7f);
	DashHitActors.Empty();
	ShowPrompt(false);
	isSprint = true;
}

void ASprintNearEnemy::OnDashHit(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	UE_LOG(LogTemp, Warning, TEXT("OnDashHit: %s"), *GetNameSafe(OtherActor));
	
	if (ABaseCharacter* HitChar = Cast<ABaseCharacter>(OtherActor))
	{
		if (HitChar == this) return;
		if (DashHitActors.Contains(HitChar)) { UE_LOG(LogTemp, Warning, TEXT("이미 히트됨")); return; }

		if (APlayerCharacter* Player = Cast<APlayerCharacter>(HitChar))
		{
			if (Player->bIsEvade) { UE_LOG(LogTemp, Warning, TEXT("회피로 무효")); return; }
		}

		DashHitActors.Add(HitChar);
		UE_LOG(LogTemp, Warning, TEXT("데미지 적용: %f"), SprintAttack->Damage);
		HitChar->PlayHitReaction(SprintAttack->HitReactionType);
		UGameplayStatics::ApplyDamage(HitChar, SprintAttack->Damage,
		   GetController(), this, UDamageType::StaticClass());
	}
}

void ASprintNearEnemy::PlayAttackMontage()
{
	if (!SprintAttack)
	{
		UE_LOG(LogTemp, Error, TEXT("%s: SprintAttack 미할당"), *GetName());
		return;
	}
	
	isSprint = false;
	InputDirection = FVector::ZeroVector;
	MoveSpeed = sprintMoveSpeed;
	OriginRotSpeed = RotSpeed;
	RotSpeed = SprintRotSpeed;
	SavedPlayerLocation = PC->GetPawn()->GetActorLocation();
	SavedRotator = SavedPlayerLocation - GetActorLocation();
	SetActorRotation(SavedRotator.Rotation());
	
	StartAttackMontage(SprintAttack->Montage);
}

void ASprintNearEnemy::AttackMove(float DeltaTime)
{
	if (!isSprint) return;
		
	InputDirection = SavedRotator;
	if (checkStateChange())
	{
		UE_LOG(LogTemp, Warning, TEXT("SprintEnd"));
		SetIdle();
		HidePrompt();
		RotSpeed = OriginRotSpeed;
		AnimInst->Montage_Stop(0.0f, SprintAttack->Montage);
		OutlineDynMat0->SetScalarParameterValue(TEXT("OutlineThickness"), 0.3f);
		OutlineDynMat1->SetScalarParameterValue(TEXT("OutlineThickness"), 0.3f);
		DashHitBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	} 
}

bool ASprintNearEnemy::checkStateChange() const
{
	FVector MyLocation = GetActorLocation();
	FVector ToPlayer = (SavedPlayerLocation - MyLocation).GetSafeNormal();
	float Dot = FVector::DotProduct(SavedRotator, ToPlayer);
	float Distance = FVector::Distance(SavedPlayerLocation, MyLocation);
	
	if (Distance > VelocityDistance && Dot < 0.f)
	{
		return true;
	}
	else
	{
		return false;
	}
}


