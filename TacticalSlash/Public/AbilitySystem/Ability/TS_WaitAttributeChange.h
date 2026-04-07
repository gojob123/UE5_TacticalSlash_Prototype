// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Ability/TS_GameplayAbility.h"
#include "TS_WaitAttributeChange.generated.h"

/**
 * 
 */
UCLASS()
class TACTICALSLASH_API UTS_WaitAttributeChange : public UTS_GameplayAbility
{
	GENERATED_BODY()

public:
	UTS_WaitAttributeChange();

protected:
	UFUNCTION(BlueprintCallable)
	void TryActivateDeathAbility();
	
};
