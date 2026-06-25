#pragma once

#include "FightSong/GameCore/Attack/AttackLibrary.h"
#include "FightSong/Pawn/EnemyCore/BaseNearEnemy.h"
#include "SprintNearEnemy.generated.h"

UCLASS()
class FIGHTSONG_API ASprintNearEnemy : public ABaseNearEnemy
{
	GENERATED_BODY()
private :
	
	float sprintViewMinRadius = 700.f;
	float sprintViewMaxRadius = 1000.f;	
	
	float OriginRotSpeed;
	float SprintRotSpeed = 2.f;
	
	float sprintMoveSpeed = 600.f;
	float VelocityDistance = 200.f;
	
	bool isSprint = false;
	bool checkStateChange() const;
	
	FVector SavedPlayerLocation;
	FVector SavedRotator;
	
	UPROPERTY()
	TSet<TObjectPtr<AActor>> DashHitActors;

	UPROPERTY()
	UMaterialInstanceDynamic* OutlineDynMat0;
	
	UPROPERTY()
	UMaterialInstanceDynamic* OutlineDynMat1;
	

public:
	ASprintNearEnemy();
	
	UFUNCTION(BlueprintCallable)
	void StartRun();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	USkeletalMeshComponent* OutlineMesh;
	
	UFUNCTION()
	void OnDashHit(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UCapsuleComponent* DashHitBox;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Animation")
	UAttackLibrary* SprintAttack;
	
protected:
	virtual void PlayAttackMontage() override;
	virtual void AttackMove(float DeltaTime) override;
};