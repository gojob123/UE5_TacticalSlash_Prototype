// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Ability/TS_WaitAttributeChange.h"
#include "AbilitySystemComponent.h"
#include "TS_GameplayTags.h"

UTS_WaitAttributeChange::UTS_WaitAttributeChange()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerInitiated;
}

void UTS_WaitAttributeChange::TryActivateDeathAbility()
{
	if (!GetAbilitySystemComponentFromActorInfo()) return;

	const FGameplayTag DeathTag = GameplayTags::Abilities::Shared::Death;
	GetAbilitySystemComponentFromActorInfo()->TryActivateAbilitiesByTag(DeathTag.GetSingleTagContainer());
}
