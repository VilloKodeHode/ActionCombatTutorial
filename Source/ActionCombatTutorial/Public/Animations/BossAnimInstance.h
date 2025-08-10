// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "BossAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class ACTIONCOMBATTUTORIAL_API UBossAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

	protected:
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Animation")
	float CurrentSpeed{0.0f};

	UFUNCTION(BlueprintCallable, Category = "Animation")
	void UpdateSpeed();

	public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Charging Animation")
	bool bIsCharging{false};
	
};

