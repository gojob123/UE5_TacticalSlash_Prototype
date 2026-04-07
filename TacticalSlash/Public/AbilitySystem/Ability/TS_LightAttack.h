// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Ability/TS_GameplayAbility.h"
#include "TS_LightAttack.generated.h"

class UAnimMontage;
class UGameplayEffect;
struct FGameplayTag;

UCLASS()
class TACTICALSLASH_API UTS_LightAttack : public UTS_GameplayAbility
{
	GENERATED_BODY()

public:
	UTS_LightAttack();

protected:
	virtual void ApplyDamageEffect(UAbilitySystemComponent* ASC) override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Slash|LightAttack")
	TMap<int32, UAnimMontage*> LightAttackMontagesMap;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Slash|LightAttack")
	int32 CurrentComboCount = 0;

	FTimerHandle ComboCountResetTimerHandle;

	UPROPERTY()
	float ResetTime = 0.3f;

	UFUNCTION(BlueprintCallable)
	void HandleComboCount();

	UFUNCTION(BlueprintCallable)
	void ResetComboCountTimer();

	UFUNCTION(BlueprintCallable)
	void ResetTimer();

	void ResetCombo();

private:
	UPROPERTY(EditDefaultsOnly, Category = "Slash|Effect")
	TSubclassOf<UGameplayEffect> BuffEffect;

	UPROPERTY(EditDefaultsOnly, Category = "Slash|Tag")
	FGameplayTag BuffTag;

};
