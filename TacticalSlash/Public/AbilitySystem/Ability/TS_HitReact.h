// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Ability/TS_GameplayAbility.h"
#include "TS_HitReact.generated.h"

/**
 * 
 */
UCLASS()
class TACTICALSLASH_API UTS_HitReact : public UTS_GameplayAbility
{
	GENERATED_BODY()

public:
	UTS_HitReact();

protected:
	UFUNCTION(BlueprintCallable, Category = "Slash|HitReact")
	void UpdateHitDirection(AActor* Instigator);

	UPROPERTY(BlueprintReadOnly, Category = "Slash|HitReact")
	FVector AvatarForward;

	UPROPERTY(BlueprintReadOnly, Category = "Slash|HitReact")
	FVector InstigatorForward;
	
};
