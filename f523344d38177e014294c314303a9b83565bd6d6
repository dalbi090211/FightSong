#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "BasePawn.generated.h"

UCLASS()
class FIGHTSONG_API ABasePawn : public APawn
{
	GENERATED_BODY()
private :
	FVector CurrentVelocity = FVector::ZeroVector;
	FVector InputDirection  = FVector::ZeroVector;
	
	// 튜닝 파라미터 (장르별로 바꿀 값들)
	UPROPERTY(EditAnywhere, Category="Movement")
	float MaxSpeed = 600.f;
    
	UPROPERTY(EditAnywhere, Category="Movement")
	float Acceleration = 2000.f;
    
	UPROPERTY(EditAnywhere, Category="Movement")
	float Deceleration = 1500.f;
	
	void LookAtTarget(FVector TargetPoint, float Lerp);
	void ApplyGravity(float DeltaTime);
	
	UPROPERTY(EditAnywhere, Category="Movement")
	float GravityScale = 980.f;  // cm/s² (UE 기본 중력값에 가까움)
    
	float VerticalVelocity = 0.f;  // 현재 수직 속도
	bool bIsGrounded = false;
	
protected : 
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	class UCapsuleComponent* CapsuleComp;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	USkeletalMeshComponent* BaseMesh;
	
	float MoveSpeed = 300.0f;
	float RotSpeed = 10.0f;
	
public :
	ABasePawn();
	
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	
	void FBMove(float Value);
	void LBMove(float Value);
};
