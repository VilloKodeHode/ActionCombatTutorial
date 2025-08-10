// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Combat/FTraceSockets.h"
#include "TraceComponent.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class ACTIONCOMBATTUTORIAL_API UTraceComponent : public UActorComponent
{
	GENERATED_BODY()

	USkeletalMeshComponent *SkeletalComp;

	UPROPERTY(EditAnywhere, Category = "Sockets")
	TArray<FTraceSockets> Sockets;

	UPROPERTY(EditAnywhere, Category = "Weapon Collision")
	double BoxCollisionLength{30.0};

	UPROPERTY(EditAnywhere, Category = "Debug")
	bool bDebugMode{false};

	TArray<AActor*> TargetsToIgnore;

public:
	// Sets default values for this component's properties
	UTraceComponent();

	UPROPERTY(VisibleAnywhere, Category = "Debug")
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
