// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Ability/TS_Death.h"
#include "AbilitySystemComponent.h"

UTS_Death::UTS_Death()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UTS_Death::ApplyGameplayEffectDeath()
{
	if (!GetAbilitySystemComponentFromActorInfo() || !DeathEffect) return;

	const FGameplayEffectContextHandle ContextHandle = GetAbilitySystemComponentFromActorInfo()->MakeEffectContext();
	const FGameplayEffectSpecHandle SpecHandle = GetAbilitySystemComponentFromActorInfo()->MakeOutgoingSpec(DeathEffect, 1.f, ContextHandle);
	GetAbilitySystemComponentFromActorInfo()->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
}
