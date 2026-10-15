#pragma once

#include "CoreMinimal.h"
#include "FightSong/GameCore/WBP_HPBar.h"
#include "GameFramework/Character.h"
#include "FMODEvent.h"
#include "NiagaraSystem.h"
#include "FightSong/Components/HealthComponent.h"
#include "FightSong/GameCore/HitReactionTypes.h"
#include "FightSong/GameCore/Attack/AttackLibrary.h"
#include "BaseCharacter.generated.h"

UCLASS()
class FIGHTSONG_API ABaseCharacter : public ACharacter
{
    GENERATED_BODY()
    
private :

protected:
    UPROPERTY()
    UAnimInstance* AnimInst;
    
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat|HitReaction")
    TMap<EHitReactionType, TObjectPtr<UAnimMontage>> HitReactionMontages;
    
    UPROPERTY()
    TObjectPtr<UAnimMontage> CurAttackMontage;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
    TObjectPtr<UHealthComponent> HealthComp;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Movement")
    FVector InputDirection = FVector::ZeroVector;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Movement")
    FVector CurrentVelocity = FVector::ZeroVector;

    float RotSpeed = 10.0f;

    virtual void ResultMoveOffset(float DeltaTime);
    virtual void LookAtTarget(FVector TargetPoint, float Lerp);

    UFUNCTION(BlueprintCallable)
    virtual void HandleDeath();

    UPROPERTY()
    TObjectPtr<UNiagaraSystem> TelegraphVFX;

    UPROPERTY()
    TObjectPtr<UFMODEvent> TelegraphSFX;
    
    FVector LastHitLocation;
    FVector LastHitNormal;
    bool isReached;
    float AtkCheckRadius = 20.f;
    
    UFUNCTION()
    void OnAnyMontageEnded(UAnimMontage* Montage, bool bInterrupted);
    
    EHitReactionType LastHitReactionType = EHitReactionType::None;

public:
    ABaseCharacter();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;
    
    UFUNCTION(BlueprintCallable)
    virtual void HandleHealthChanged(float NewHealth, float MaxHealth);

    void ApplyKnockback(FVector Direction)
    {
        InputDirection = Direction * KnockbackForce;
    }
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    UAttackLibrary* CurAttack = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    bool bIsHitting = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    bool bIsAttacking = false;
    bool bIsKnockBack = false;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float MoveSpeed = 500.f;
    float KnockbackForce = 1000.f;

    UPROPERTY(VisibleAnywhere)
    UWidgetComponent* HPBarWidget;

    UPROPERTY()
    UWBP_HPBar* HPBarRef;
    
    UFUNCTION(BlueprintCallable)
    void SpawnTelegraph(FName SocketName);
    
    UFUNCTION(BlueprintCallable)
    void StartAttackMontage(UAnimMontage* Montage);
    
    UFUNCTION(BlueprintCallable)
    void PlayHitReaction(EHitReactionType ReactionType);
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat|Death")
    TObjectPtr<UAnimMontage> NormalDeathMontage;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat|Death")
    TObjectPtr<UAnimMontage> ExecutionDeathMontage;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat|Hit")
    TSubclassOf<UCameraShakeBase> HitCameraShake;
    
    UFUNCTION(BlueprintCallable)
    virtual void OnAttackHit(UFMODEvent* HitSFX = nullptr,
                         float ShakeScale = 1.f,
                         UNiagaraSystem* HitVFX = nullptr,
                         float Damage = -1.f);
};
