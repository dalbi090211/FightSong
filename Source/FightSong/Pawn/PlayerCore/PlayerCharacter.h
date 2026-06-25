#pragma once
#include "CoreMinimal.h"
#include "FightSong/Pawn/BaseCharacter.h"
#include "FightSong/Pawn/EnemyCore/BaseNearEnemy.h"
#include "PlayerCharacter.generated.h"

class UFMODEvent;
class UAttackLibrary;

UCLASS()
class FIGHTSONG_API APlayerCharacter : public ABaseCharacter
{
    GENERATED_BODY()

private:
    UFUNCTION()
    void HandleAnyDamage(AActor* DamagedActor, float Damage,
        const UDamageType* DamageType, AController* EventInstigator, AActor* DamageCauser);

    void enterKnockBackState();

    UPROPERTY(EditAnywhere, Category="Evade")
    UCurveFloat* EvadeCurve;

    float EvadeElapsed = 0.f;
    float EvadeDuration = 0.8f;

protected:
    virtual void OnAttackHit(UFMODEvent* HitSFX = nullptr,
                         float ShakeScale = 1.f,
                         UNiagaraSystem* HitVFX = nullptr,
                         float Damage = -1.f) override;
    virtual void HandleDeath() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

public:
    APlayerCharacter();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    void FBMove(float Value);
    void LBMove(float Value);
    void Evade();

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    bool bIsEvade = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    bool bIsKnockBack = false;

    UFUNCTION(BlueprintImplementableEvent, Category="Combat")
    void LAttack();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Components")
    float ContAtkRadius;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Components")
    float CancelAtkRadius;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Combat")
    TObjectPtr<UAttackLibrary> ContinuousAttackLib;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Animation")
    UAnimMontage* KnockBackMontage;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Animation")
    UAnimMontage* PlayerDeathMontage;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Animation")
    UAnimMontage* EvadeMontage;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Components")
    TObjectPtr<UFMODEvent> HitSound;

    virtual void HandleHealthChanged(float NewHealth, float MaxHealth) override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float OriginMoveSpeed = 0.f;
    
    UPROPERTY(VisibleAnywhere, Category="Components")
    class USpringArmComponent* SpringArm;
    
    FVector EvadeDirection;
    
    UPROPERTY(VisibleAnywhere, Category="Components")
    class UCameraComponent* Camera;
    
    UFUNCTION()
    void OnMontageEnded(UAnimMontage* Montage, bool bInterrupted);
    
    UFUNCTION()
    void OnKnockBackEnded();
    
    UFUNCTION()
    void OnEvadeEnded();
    
    UPROPERTY(EditAnywhere, Category="Combat|Execution")
    float ExecutionRange = 250.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat|Execution")
    TObjectPtr<UAnimMontage> ExecutionMontage;        // 플레이어가 처형하는 모션

    bool bIsExecuting = false;

    void TryExecution();
    ABaseNearEnemy* FindExecutableTarget() const;
    
    void StartExecution(ABaseNearEnemy* Target);
    UFUNCTION()
    void OnExecutionMontageEnded(UAnimMontage* Montage, bool bInterrupted);

    UPROPERTY()
    TObjectPtr<ABaseNearEnemy> ExecutionTarget;
    
    UPROPERTY(EditAnywhere, Category="Combat|Execution")
    TObjectPtr<UAttackLibrary> ExecutionAttackData;   // HitReactionType = Execution인 DataAsset
};
