// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Ability/TS_GameplayAbility.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystem/TS_AttributeSet.h"

void UTS_GameplayAbility::ApplyDamageEffect(UAbilitySystemComponent* ASC)
{
	if (!GetAbilitySystemComponentFromActorInfo() || !DamageEffect) return;

	const UTS_AttributeSet* AttributeSet = GetAbilitySystemComponentFromActorInfo()->GetSet<UTS_AttributeSet>();
	if (AttributeSet)
	{
		PlayerLevel = AttributeSet->GetCurrentLevel();
	}

	FGameplayEffectContextHandle ContextHandle = GetAbilitySystemComponentFromActorInfo()->MakeEffectContext();
	FGameplayEffectSpecHandle SpecHandle = GetAbilitySystemComponentFromActorInfo()->MakeOutgoingSpec(DamageEffect, PlayerLevel, ContextHandle);
	GetAbilitySystemComponentFromActorInfo()->ApplyGameplayEffectSpecToTarget(*SpecHandle.Data.Get(), ASC);
}
