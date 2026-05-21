

#include "PlayerPawn.h"
#include "Camera/CameraComponent.h"
#include "FightSong/GameModeBase/MyGameModeBase.h"
#include "GameFramework/SpringArmComponent.h"

APlayerPawn::APlayerPawn()
{
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->TargetArmLength = 400.f;
	SpringArm->bUsePawnControlRotation = true;
	SpringArm->bEnableCameraLag = true;
	
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);
	Camera->bUsePawnControlRotation = false;
}

void APlayerPawn::HandleDeath()
{
	Super::HandleDeath();
	if (AMyGameModeBase* Gm = Cast<AMyGameModeBase>(GetWorld()->GetAuthGameMode()))
	{
		Gm->OnPlayerDied(); // BP로 넘김
	}
}

void APlayerPawn::HandleHealthChanged(float NewHealth, float MaxHealth)
{
	Super::HandleHealthChanged(NewHealth, MaxHealth);
	if (AMyGameModeBase* Gm = Cast<AMyGameModeBase>(GetWorld()->GetAuthGameMode()))
	{
		Gm->OnPlayerHealthChanged(); // BP로 넘김
	}
}

void APlayerPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PlayerInputComponent->BindAxis("Turn", this, &APawn::AddControllerYawInput);
	PlayerInputComponent->BindAxis("LookUp", this, &APawn::AddControllerPitchInput);
	PlayerInputComponent->BindAxis("LB", this, &APlayerPawn::LBMove);
	PlayerInputComponent->BindAxis("FB", this, &APlayerPawn::FBMove);
	PlayerInputComponent->BindAction("Attack", IE_Pressed, this, &APlayerPawn::LAttack);
}

void APlayerPawn::FBMove(float Value)
{
	InputDirection.X = Value;
}

void APlayerPawn::LBMove(float Value)
{
	InputDirection.Y = Value;
}