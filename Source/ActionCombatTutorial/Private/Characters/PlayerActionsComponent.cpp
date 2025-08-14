// Fill out your copyright notice in the Description page of Project Settings.

#include "Characters/PlayerActionsComponent.h"
#include "GameFramework/Character.h"
#include "Interfaces/MainPlayer.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/GameplayStatics.h"

// Sets default values for this component's properties
UPlayerActionsComponent::UPlayerActionsComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

// Called when the game starts
void UPlayerActionsComponent::BeginPlay()
{
	Super::BeginPlay();

	CharacterRef = GetOwner<ACharacter>();
	MovementComp = CharacterRef->GetCharacterMovement();

	if (!CharacterRef->Implements<UMainPlayer>())
		return;

	IPlayerRef = Cast<IMainPlayer>(CharacterRef);
}

// Called every frame
void UPlayerActionsComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                            FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UPlayerActionsComponent::Sprint()
{
	// Return early if the character is not moving
	if (MovementComp->Velocity.Equals(FVector::ZeroVector, 1.0f))
	// if (MovementComp->Velocity.IsNearlyZero(1.0f))
	{
		return;
	}

	// const float AdjustedCost = SprintCost * UGameplayStatics::GetWorldDeltaSeconds(this);
	const float AdjustedCost = SprintCost * GetWorld()->DeltaTimeSeconds;


	// Check if the player has enough stamina to sprint
	if (IPlayerRef->HasEnoughStamina(AdjustedCost))
	{
		MovementComp->MaxWalkSpeed = SprintSpeed;
		OnSprintDelegate.Broadcast(AdjustedCost);
	}
	else
	{
		Walk(); // If not enough stamina, switch to walking
	}
	// IPlayerRef->DrainStamina(AdjustedCost);

	// UE_LOG(LogTemp, Warning, TEXT("Sprinting with cost: %f"), AdjustedCost);
}

void UPlayerActionsComponent::Walk()
{
	MovementComp->MaxWalkSpeed = WalkSpeed;
}

void UPlayerActionsComponent::Roll()
{
	if (bIsRollActive || !IPlayerRef->HasEnoughStamina(RollCost))
		return;

	bIsRollActive = true;

	OnRollDelegate.Broadcast(RollCost);

	FVector Direction{
		CharacterRef->GetCharacterMovement()->Velocity.Length() < 1
			? CharacterRef->GetActorForwardVector()
			: CharacterRef->GetLastMovementInputVector()
	};

	FRotator NewRotation{UKismetMathLibrary::MakeRotFromX(Direction)};

	CharacterRef->SetActorRotation(NewRotation);
	float Duration {CharacterRef->PlayAnimMontage(RollAnimation)};
	FTimerHandle RollTimerHandle;

	CharacterRef->GetWorldTimerManager().SetTimer(
		RollTimerHandle,
		this,
		&UPlayerActionsComponent::FinishRollAnim,
		Duration,
		false);
	
}

void UPlayerActionsComponent::FinishRollAnim()
{
	bIsRollActive = false;
}
