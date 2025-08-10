// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTT_MeleeAttack.generated.h"


UCLASS()
class ACTIONCOMBATTUTORIAL_API UBTT_MeleeAttack : public UBTTaskNode
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Acceptable Radius")
	float AttackRadius{200.0f};

	UPROPERTY(EditAnywhere, Category = "Acceptable Radius")
	float AcceptableRadius{100.0f};

	FScriptDelegate MoveDelegate;

	bool bMeleeAttackIsComplete{false};

protected:
	virtual void TickTask(
		UBehaviorTreeComponent &OwnerComp,
		uint8 *NodeMemory,
		float DeltaSeconds) override;

public:
	virtual EBTNodeResult::Type ExecuteTask(
		UBehaviorTreeComponent &OwnerComp,
		uint8 *NodeMemory) override;

	UBTT_MeleeAttack();

	UFUNCTION()
	void FinishAttackTask();
};
