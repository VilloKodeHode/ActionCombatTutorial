// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "PlayerAnimInstance.generated.h"

/**
 *
 */
UCLASS()
class ACTIONCOMBATTUTORIAL_API UPlayerAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

protected:
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Animation")
	float CurrentSpeed{0.0f};
	UFUNCTION(BlueprintCallable, Category = "Animation")
	void UpdateSpeed();

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Animation")
	bool bIsInCombat{false};

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Animation")
	float CurrentDirection{0.0f};

public:
	UFUNCTION(BlueprintCallable, Category = "Animation")
	void HandleUpdatedTarget(AActor *NewTargetActorRef);

	UFUNCTION(BlueprintCallable, Category = "Animation")
	void UpdateDirection();

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Animation")
	bool bIsBlocking{false};
};
