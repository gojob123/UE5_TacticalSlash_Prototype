// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "TS_FunctionLibrary.generated.h"

UENUM(BlueprintType)
enum class EHitDirection : uint8
{
	Forward,
	Back,
	Left,
	Right
};

UCLASS()
class TACTICALSLASH_API UTS_FunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category = "Slash|FunctionLibrary|HitReact")
	static EHitDirection GetHitDirection(const FVector& TargetForward, const FVector& InstigatorForward);

	UFUNCTION(BlueprintPure, Category = "Slash|FunctionLibrary|HitReact")
	static FName GetHitDirectionName(const EHitDirection& HitDirection);

};
