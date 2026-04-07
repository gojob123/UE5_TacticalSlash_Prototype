// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Ability/TS_GameplayAbility.h"
#include "TS_Death.generated.h"

class UGameplayEffect;

UCLASS()
class TACTICALSLASH_API UTS_Death : public UTS_GameplayAbility
{
	GENERATED_BODY()

public:
	UTS_Death();

protected:
	UFUNCTION(BlueprintCallable)
	void ApplyGameplayEffectDeath();

private:
	UPROPERTY(EditDefaultsOnly, Category = "Slash|Effects")
	TSubclassOf<UGameplayEffect> DeathEffect;
	
};
