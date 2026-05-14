#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "BasePawn.generated.h"

UCLASS()
class FIGHTSONG_API ABasePawn : public APawn
{
	GENERATED_BODY()
private :
	void LookAtTarget(FVector TargetPoint, float Lerp);
	void ApplyGravity(float DeltaTime);
	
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
	
	float MoveSpeed = 600.0f;
	float RotSpeed = 10.0f;
	
	UPROPERTY(EditAnywhere, Category="Movement")
	FVector InputDirection  = FVector::ZeroVector;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	class UCapsuleComponent* CapsuleComp;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	USkeletalMeshComponent* BaseMesh;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	FVector CurrentVelocity = FVector::ZeroVector;
	
public :
	ABasePawn();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
};
