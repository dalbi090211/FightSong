#include "BasePawn.h"

#include "Components/StaticMeshComponent.h"
#include "Components/CapsuleComponent.h"

ABasePawn::ABasePawn()
{
	PrimaryActorTick.bCanEverTick = true;
	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule Collider"));
	RootComponent = CapsuleComp;
	
	BaseMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Base Mesh"));
	BaseMesh->SetupAttachment(CapsuleComp);
}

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

void ABasePawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
    
	if (!InputDirection.IsNearlyZero())
	{
		const FRotator YawRot(0, GetControlRotation().Yaw, 0);
		const FVector Forward = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X);
		const FVector Right   = FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y);
        
		const FVector WorldMoveDir = (Forward * InputDirection.X + Right * InputDirection.Y).GetSafeNormal();
        
		CurrentVelocity = WorldMoveDir * MoveSpeed;
        
		AddActorWorldOffset(CurrentVelocity * DeltaTime, true);
        
		const FRotator TargetRot = WorldMoveDir.Rotation();
		const FRotator NewRot = FMath::RInterpTo(GetActorRotation(), 
												  FRotator(0, TargetRot.Yaw, 0), 
												  DeltaTime, RotSpeed);
		SetActorRotation(NewRot);
	}
	else
	{
		// ✅ 입력 없으면 속도도 0
		CurrentVelocity = FVector::ZeroVector;
	}
    
	InputDirection = FVector::ZeroVector;
	ApplyGravity(DeltaTime);
    
	if (RootComponent)
	{
		RootComponent->ComponentVelocity = CurrentVelocity;
	}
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