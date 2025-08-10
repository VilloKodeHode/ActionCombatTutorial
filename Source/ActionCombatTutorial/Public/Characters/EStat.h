// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

UENUM(BlueprintType)
enum EStat
{
None UMETA(DisplayName ="None Selected"),
MaxHealth UMETA(DisplayName ="Max Health"),
Health UMETA(DisplayName ="Health"),
Stamina UMETA(DisplayName ="Stamina"),
MaxStamina UMETA(DisplayName ="Max Stamina"),
Strength UMETA(DisplayName ="Strength"),
Defense UMETA(DisplayName ="Defense"),
MeleeRange UMETA(DisplayName ="Melee Range")
};