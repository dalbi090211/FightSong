#include "NearEnemyAIController.h"

void ANearEnemyAIController::BeginPlay()
{
	Super::BeginPlay();
	RunBehaviorTree(BehaviorTreeAsset);
}