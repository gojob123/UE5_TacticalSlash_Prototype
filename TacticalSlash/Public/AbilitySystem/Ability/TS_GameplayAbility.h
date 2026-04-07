// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "TS_GameplayAbility.generated.h"

class UGameplayEffect;

UCLASS()
class TACTICALSLASH_API UTS_GameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Slash|Debug")
	bool bDrawDebug = false;

protected:
	UFUNCTION(BlueprintCallable)
	virtual void ApplyDamageEffect(UAbilitySystemComponent* ASC);

	float PlayerLevel = 1;

	UPROPERTY(EditDefaultsOnly, Category = "Slash|Effect")
	TSubclassOf<UGameplayEffect> DamageEffect;

private:

	
};
