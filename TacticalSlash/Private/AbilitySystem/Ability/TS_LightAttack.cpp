// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Ability/TS_LightAttack.h"
#include "AbilitySystemComponent.h"

UTS_LightAttack::UTS_LightAttack()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UTS_LightAttack::ApplyDamageEffect(UAbilitySystemComponent* ASC)
{
	Super::ApplyDamageEffect(ASC);

	if (GetAbilitySystemComponentFromActorInfo()->HasMatchingGameplayTag(BuffTag))
	{
		if (BuffEffect)
		{
			FGameplayEffectContextHandle ContextHandle = GetAbilitySystemComponentFromActorInfo()->MakeEffectContext();
			FGameplayEffectSpecHandle SpecHandle = GetAbilitySystemComponentFromActorInfo()->MakeOutgoingSpec(BuffEffect, PlayerLevel, ContextHandle);
			GetAbilitySystemComponentFromActorInfo()->ApplyGameplayEffectSpecToTarget(*SpecHandle.Data.Get(), ASC);
		}
	}
}

void UTS_LightAttack::HandleComboCount()
{
	if (CurrentComboCount > LightAttackMontagesMap.Num())
	{
		ResetCombo();
	}
	else
	{
		CurrentComboCount++;
	}
}

void UTS_LightAttack::ResetComboCountTimer()
{
	GetWorld()->GetTimerManager().SetTimer(ComboCountResetTimerHandle, this, &ThisClass::ResetCombo, ResetTime, false);
}

void UTS_LightAttack::ResetTimer()
{
	GetWorld()->GetTimerManager().ClearTimer(ComboCountResetTimerHandle);
}

void UTS_LightAttack::ResetCombo()
{
	CurrentComboCount = 0;
}
