// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Ability/TS_GetExperience.h"
#include "AbilitySystemComponent.h"

UTS_GetExperience::UTS_GetExperience()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerInitiated;
}

void UTS_GetExperience::ApplyExperienceEffect(UAbilitySystemComponent* ASC, const float Level)
{
	if (!ASC || !ExperienceEffect) return;

	const FGameplayEffectContextHandle ContextHandle = ASC->MakeEffectContext();
	const FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(ExperienceEffect, Level, ContextHandle);
	ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
}
