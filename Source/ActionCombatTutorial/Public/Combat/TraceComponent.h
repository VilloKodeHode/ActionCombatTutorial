// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TraceComponent.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class ACTIONCOMBATTUTORIAL_API UTraceComponent : public UActorComponent
{
	GENERATED_BODY()

	USkeletalMeshComponent *SkeletalComp;

	UPROPERTY(EditAnywhere, Category = "Trace")
	FName Start; // Start bone name (start trace from this bone)

	UPROPERTY(EditAnywhere, Category = "Trace")
	FName End; // End bone name (end trace at this bone)

	UPROPERTY(EditAnywhere, Category = "Trace")
	FName Rotation; // Bone name to use for rotation (if not set, will use the start bone's rotation)

	UPROPERTY(EditAnywhere, Category = "Trace")
	double BoxCollisionLength{30.0};

	UPROPERTY(EditAnywhere, Category = "Trace")
	bool bDebugMode{false};

	TArray<AActor*> TargetsToIgnore;

public:
	// Sets default values for this component's properties
	UTraceComponent();

	UPROPERTY(VisibleAnywhere, Category = "Combat")
	bool bIsAttacking{false};

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction *ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void HandleResetAttack();
};
