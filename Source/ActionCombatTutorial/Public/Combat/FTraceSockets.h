// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FTraceSockets.generated.h"

/**
 *
 */
USTRUCT(BlueprintType)
struct ACTIONCOMBATTUTORIAL_API FTraceSockets
{

	GENERATED_BODY();

	UPROPERTY(EditAnywhere, Category = "Trace")
	FName Start; // Start socket name (start trace from this socket)

	UPROPERTY(EditAnywhere, Category = "Trace")
	FName End; // End socket name (end trace at this socket)

	UPROPERTY(EditAnywhere, Category = "Trace")
	FName Rotation; // Socket name to use for rotation (if not set, will use the start socket's rotation)
};
