#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "BasePawn.generated.h"

class UHealthComponent;

UCLASS()
class FIGHTSONG_API ABasePawn : public APawn
{
	GENERATED_BODY()
private :
	
	// 튜닝 파라미터 (장르별로 바꿀 값들)
	UPROPERTY(EditAnywhere, Category="Movement")
	float MaxSpeed = 600.f;
    
	UPROPERTY(EditAnywhere, Category="Movement")
	float Acceleration = 2000.f;
    
	UPROPERTY(EditAnywhere, Category="Movement")
	float Deceleration = 1500.f;
	
	UPROPERTY(EditAnywhere, Category="Movement")
	float GravityScale = 980.f;  // cm/s² (UE 기본 중력값에 가까움)
	
	bool bIsGrounded = false;
	float VerticalVelocity = 0.f;  // 현재 수직 속도
	
	
protected : 
	
	virtual void ResultMoveOffset(float DeltaTime);
	virtual void LookAtTarget(FVector TargetPoint, float Lerp);
	virtual void ApplyGravity(float DeltaTime);
	
	float MoveSpeed = 600.0f;
	float RotSpeed = 10.0f;
	
	UPROPERTY()
	UAnimInstance* AnimInst;
	
	UFUNCTION(BlueprintCallable)
	void OnAttackHit();
	
	UFUNCTION(BlueprintCallable)
	void PlayHitReaction(FName HitBoneName);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Animation")
	TMap<FName, UAnimMontage*> HittedBoneMap;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Movement")
	FVector InputDirection  = FVector::ZeroVector;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	class UCapsuleComponent* CapsuleComp;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	USkeletalMeshComponent* BaseMesh;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	FVector CurrentVelocity = FVector::ZeroVector;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UHealthComponent> HealthComp;

	UFUNCTION(BlueprintCallable)
	virtual void HandleDeath();
	
	UFUNCTION(BlueprintCallable)
	virtual void HandleHealthChanged(float NewHealth, float MaxHealth);

public :
	ABasePawn();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
	bool bIsHitting = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
	bool bIsAttacking = false;
};
