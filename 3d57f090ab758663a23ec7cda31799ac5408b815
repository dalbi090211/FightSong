#include "BasePawn.h"

#include "Components/StaticMeshComponent.h"
#include "Components/CapsuleComponent.h"

void ABasePawn::BeginPlay()
{
	Super::BeginPlay();
	OnPawnBeginPlay.Broadcast(this);
}

void ABasePawn::LookAtTarget(FVector TargetPoint, float Lerp)
{
	FVector ToTarget = TargetPoint - BaseMesh->GetComponentLocation();
	FRotator LookAtRotation = FRotator(0, ToTarget.Rotation().Yaw, 0);
	
	FQuat NewRot = FQuat::Slerp(BaseMesh->GetRelativeRotation().Quaternion(), 
			LookAtRotation.Quaternion(), 
			Lerp
			);
	BaseMesh->SetRelativeRotation(NewRot);
}

ABasePawn::ABasePawn()
{
	PrimaryActorTick.bCanEverTick = true;
	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule Collider"));
	RootComponent = CapsuleComp;
	
	BaseMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Base Mesh"));
	BaseMesh->SetupAttachment(CapsuleComp);
}

void ABasePawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
    
	// 이동 방향 계산 (카메라 기준)
	if (!InputDirection.IsNearlyZero())
	{
		const FRotator YawRot(0, GetControlRotation().Yaw, 0);
		const FVector Forward = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X);
		const FVector Right   = FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y);
        
		const FVector WorldMoveDir = (Forward * InputDirection.X + Right * InputDirection.Y).GetSafeNormal();
        
		// 이동
		AddActorWorldOffset(WorldMoveDir * MoveSpeed * DeltaTime, true);
        
		// 캐릭터가 이동 방향을 보게 (Pawn 자체를 회전, 메쉬 말고)
		const FRotator TargetRot = WorldMoveDir.Rotation();
		const FRotator CurRot    = GetActorRotation();
		const FRotator NewRot    = FMath::RInterpTo(CurRot, FRotator(0, TargetRot.Yaw, 0), DeltaTime, RotSpeed);
		SetActorRotation(NewRot);
	}
    
	InputDirection = FVector::ZeroVector;

	ApplyGravity(DeltaTime);
}

void ABasePawn::ApplyGravity(float DeltaTime)
{
	// 중력 누적
	VerticalVelocity -= GravityScale * DeltaTime;
    
	// 수직 이동 적용 (sweep으로 충돌 감지)
	FHitResult Hit;
	AddActorWorldOffset(FVector(0, 0, VerticalVelocity * DeltaTime), true, &Hit);
    
	// 땅에 부딪혔으면 속도 0으로
	if (Hit.bBlockingHit && VerticalVelocity < 0)
	{
		VerticalVelocity = 0.f;
		bIsGrounded = true;
	}
	else
	{
		bIsGrounded = false;
	}
}

void ABasePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PlayerInputComponent->BindAxis("Turn", this, &APawn::AddControllerYawInput);
	PlayerInputComponent->BindAxis("LookUp", this, &APawn::AddControllerPitchInput);
	PlayerInputComponent->BindAxis("LB", this, &ABasePawn::LBMove);
	PlayerInputComponent->BindAxis("FB", this, &ABasePawn::FBMove);
}

void ABasePawn::FBMove(float Value)
{
	InputDirection.X = Value;
}

void ABasePawn::LBMove(float Value)
{
	InputDirection.Y = Value;
}
