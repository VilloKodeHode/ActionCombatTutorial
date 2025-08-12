// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Characters/EStat.h"
#include "StatsComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_SPARSE_DELEGATE_OneParam(
	FOnHealthPercentUpdateSignature,
	UStatsComponent,
	OnHealthPercentUpdateDelegate,
	float,
	Percentage
);

DECLARE_DYNAMIC_MULTICAST_SPARSE_DELEGATE_OneParam(
	FOnStaminaPercentUpdateSignature,
	UStatsComponent,
	OnStaminaPercentUpdateDelegate,
	float,
	Percentage
);

DECLARE_DYNAMIC_MULTICAST_SPARSE_DELEGATE(
FOnZeroHealthSignature,
UStatsComponent,
OnZeroHealthDelegate
);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class ACTIONCOMBATTUTORIAL_API UStatsComponent : public UActorComponent
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Stats")
	float StaminaRegenRate{10.0f};

	UPROPERTY(VisibleAnywhere, Category = "Stats")
	bool bCanRegenStamina{true};

	UPROPERTY(EditAnywhere, Category = "Stats")
	float StaminaDelayDuration{2.0f};

public :
	// Sets default values for this component's properties
	UStatsComponent();

	UPROPERTY(EditAnywhere, Category = "Stats")
	TMap<TEnumAsByte<EStat>, float> Stats;

	UPROPERTY(BlueprintAssignable)
	FOnHealthPercentUpdateSignature OnHealthPercentUpdateDelegate;

	UPROPERTY(BlueprintAssignable)
	FOnStaminaPercentUpdateSignature OnStaminaPercentUpdateDelegate;

	UPROPERTY(BlueprintAssignable)
	FOnZeroHealthSignature OnZeroHealthDelegate;
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction *ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void ReduceHealth(float Amount, AActor* Opponent);

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void ReduceStamina(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void RegenStamina();

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void EnableStaminaRegen();

	UFUNCTION(BlueprintPure, Category = "Stats")
	float GetStatPercentage(EStat Current, EStat Max);
};
