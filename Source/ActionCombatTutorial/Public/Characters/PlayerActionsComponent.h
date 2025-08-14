// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PlayerActionsComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_SPARSE_DELEGATE_OneParam(
	FOnSprintSignature,
	UPlayerActionsComponent,
	OnSprintDelegate,
	float, Cost
);

DECLARE_DYNAMIC_MULTICAST_SPARSE_DELEGATE_OneParam(
	FOnRollSignature,
	UPlayerActionsComponent,
	OnRollDelegate,
	float, Cost
);


UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class ACTIONCOMBATTUTORIAL_API UPlayerActionsComponent : public UActorComponent
{
	GENERATED_BODY()

	ACharacter* CharacterRef;

	class IMainPlayer* IPlayerRef;

	class UCharacterMovementComponent* MovementComp;

	UPROPERTY(EditAnywhere, Category = "Player Actions")
	float SprintCost{10.0f};

	UPROPERTY(EditAnywhere, Category = "Player Actions")
	float SprintSpeed{1000.0f};

	UPROPERTY(EditAnywhere, Category = "Player Actions")
	float WalkSpeed{500.0f};

	UPROPERTY(EditAnywhere, Category = "Player Actions")
	UAnimMontage* RollAnimation;

	UPROPERTY(EditAnywhere, Category = "Player Actions")
	float RollCost{5.0f};

	bool bIsRollActive{false};

public:
	// Sets default values for this component's properties
	UPlayerActionsComponent();

	UPROPERTY(BlueprintAssignable, Category = "Player Actions")
	FOnSprintSignature OnSprintDelegate;

	UPROPERTY(BlueprintAssignable, Category = "Player Actions")
	FOnRollSignature OnRollDelegate;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Player Actions")
	void Sprint();

	UFUNCTION(BlueprintCallable, Category = "Player Actions")
	void Walk();

	UFUNCTION(BlueprintCallable, Category = "Player Actions")
	void Roll();

	UFUNCTION()
	void FinishRollAnim();
};
