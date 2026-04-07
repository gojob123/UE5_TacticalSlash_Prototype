// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "TS_AbilitySystemComponent.generated.h"

class UGameplayAbility;

UCLASS()
class TACTICALSLASH_API UTS_AbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	virtual void OnGiveAbility(FGameplayAbilitySpec& AbilitySpec) override;
	virtual void OnRep_ActivateAbilities() override;

	UFUNCTION(BlueprintCallable)
	void AddToAbilityLevel(TSubclassOf<UGameplayAbility> AbilityClass, int32 Level);

private:
	UFUNCTION()
	void AutoActivateAbility(const FGameplayAbilitySpec& AbilitySpec);
	
};
