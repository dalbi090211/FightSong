#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "NearEnemyAIController.generated.h"

UCLASS()
class FIGHTSONG_API ANearEnemyAIController : public AAIController
{
	GENERATED_BODY()
	
public :
	void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, Category = "AI")
	UBehaviorTree* BehaviorTreeAsset;
};
