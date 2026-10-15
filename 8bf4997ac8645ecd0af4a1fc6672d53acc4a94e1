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
	
	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Base Mesh"));
	BaseMesh->SetupAttachment(CapsuleComp);
	
	ProjectileSpawnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("Spawn Point"));
	ProjectileSpawnPoint->SetupAttachment(BaseMesh);
}

void ABasePawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (!MoveDirection.IsNearlyZero()) {
		MoveDirection.Normalize();
		AddActorLocalOffset(MoveDirection * DeltaTime * MoveSpeed);
	}

	APlayerController* TankPlayerController = Cast<APlayerController>(GetController());
	if (TankPlayerController != nullptr) {
		FHitResult HitResult;
		if (TankPlayerController->GetHitResultUnderCursor(
			ECollisionChannel::ECC_Visibility, false, HitResult
		)) {
			FVector Start = FVector::ZeroVector;
			FVector End = HitResult.ImpactPoint;

			DrawDebugSphere(
				GetWorld(),
				HitResult.ImpactPoint,
				20,
				16,
				FColor::Blue);
			LookAtTarget(HitResult.ImpactPoint, DeltaTime * RotSpeed);
		}
	}
}

void ABasePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PlayerInputComponent->BindAxis("FB", this, &ABasePawn::FBMove);
	PlayerInputComponent->BindAxis("LB", this, &ABasePawn::LBMove);
}

void ABasePawn::FBMove(float Value)
{
	MoveDirection.X = Value;
}

void ABasePawn::LBMove(float Value)
{
	MoveDirection.Y = Value;
}
