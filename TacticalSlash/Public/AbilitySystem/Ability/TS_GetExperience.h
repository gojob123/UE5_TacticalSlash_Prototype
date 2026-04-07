// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Ability/TS_GameplayAbility.h"
#include "TS_GetExperience.generated.h"

class UGameplayEffect;

UCLASS()
class TACTICALSLASH_API UTS_GetExperience : public UTS_GameplayAbility
{
	GENERATED_BODY()
	
public:
	UTS_GetExperience();

protected:
	UFUNCTION(BlueprintCallable)
	void ApplyExperienceEffect(UAbilitySystemComponent* ASC, const float Level);

private:
	UPROPERTY(EditDefaultsOnly, Category = "Slash|Effect")
	TSubclassOf<UGameplayEffect> ExperienceEffect;

};
