#include "UFightSongAnimInstance.h"

#include "FightSong/Pawn/EnemyCore/BaseNearEnemy.h"
#include "FightSong/Sound/MusicSubSystem.h"

void UFightSongAnimInstance::AnimNotify_Rhythm()
{
    ++PlayRateIndex;

    UAnimMontage* Cur = GetCurrentActiveMontage();
    if (Cur && PlayRates.IsValidIndex(PlayRateIndex))
    {
       Montage_SetPlayRate(Cur, PlayRates[PlayRateIndex]);
    }
}

void UFightSongAnimInstance::StartRhythmHold(int32 HoldBeats)
{
    UAnimMontage* Cur = GetCurrentActiveMontage();
    if (!Cur || HoldBeats <= 0)
    {
       return;
    }

    UMusicSubSystem* Music = GetWorld()->GetGameInstance()->GetSubsystem<UMusicSubSystem>();
    if (!Music)
    {
       return;
    }

    // 이미 홀드 중이면 중복 바인딩 방지
    if (HeldMontage)
    {
       return;
    }

    Montage_Pause(Cur);
    HeldMontage = Cur;
    RemainingHoldBeats = HoldBeats;

    Music->OnBeatDelegate.AddDynamic(this, &UFightSongAnimInstance::OnHoldBeat);
}

void UFightSongAnimInstance::OnHoldBeat()
{
   if (--RemainingHoldBeats > 0)
   {
      return;
   }

   if (UMusicSubSystem* Music = GetWorld()->GetGameInstance()->GetSubsystem<UMusicSubSystem>())
   {
      Music->OnBeatDelegate.RemoveDynamic(this, &UFightSongAnimInstance::OnHoldBeat);
   }

   if (HeldMontage && Montage_IsActive(HeldMontage))   // IsPlaying → IsActive
   {
      Montage_Resume(HeldMontage);
   }
   HeldMontage = nullptr;
}

void UFightSongAnimInstance::CancelRhythmHold(UAnimMontage* Montage)
{
   if (!HeldMontage)
   {
      return;
   }

   // 특정 몽타주의 종료로 인한 취소라면, 홀드 중인 몽타주와 일치할 때만 처리
   if (Montage && Montage != HeldMontage)
   {
      return;   // 다른 몽타주의 종료 — 홀드는 건드리지 않음
   }

   if (UWorld* World = GetWorld())
   {
      if (UGameInstance* GI = World->GetGameInstance())
      {
         if (UMusicSubSystem* Music = GI->GetSubsystem<UMusicSubSystem>())
         {
            Music->OnBeatDelegate.RemoveDynamic(this, &UFightSongAnimInstance::OnHoldBeat);
         }
      }
   }

   // 홀드 몽타주가 아직 살아 있으면(끊긴 게 아니라 외부 취소라면) 깨워서 마저 재생
   if (Montage == nullptr && HeldMontage && Montage_IsActive(HeldMontage))
   {
      Montage_Resume(HeldMontage);
   }

   HeldMontage = nullptr;
   RemainingHoldBeats = 0;
}

void UFightSongAnimInstance::NativeUninitializeAnimation()
{
    // 캐릭터 사망/파괴 시 델리게이트 잔류 방지
    CancelRhythmHold();
    Super::NativeUninitializeAnimation();
}

void UFightSongAnimInstance::AnimNotify_FreezePose()
{
   // if (USkeletalMeshComponent* MeshComp = GetOwningComponent())
   // {
   //    MeshComp->bPauseAnims = true;
   // }

   // 디졸브도 여기서 시작
   if (ABaseNearEnemy* Enemy = Cast<ABaseNearEnemy>(TryGetPawnOwner()))
   {
      Enemy->StartDissolve();
   }
}
