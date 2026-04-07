// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/TS_AbilitySystemComponent.h"
#include "TS_GameplayTags.h"

void UTS_AbilitySystemComponent::OnGiveAbility(FGameplayAbilitySpec& AbilitySpec)
{
	Super::OnGiveAbility(AbilitySpec);

	AutoActivateAbility(AbilitySpec);
}

void UTS_AbilitySystemComponent::OnRep_ActivateAbilities()
{
	Super::OnRep_ActivateAbilities();

	// AbilityList를 순회하는 동안, Ability가 추가/삭제되어 배열이 꼬이거나 크래시가 나는 것을 방지하기 위함!
	FScopedAbilityListLock Lock(*this);

	for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		AutoActivateAbility(AbilitySpec);
	}
}

void UTS_AbilitySystemComponent::AutoActivateAbility(const FGameplayAbilitySpec& AbilitySpec)
{
	if (!AbilitySpec.Ability) return;

	for (const FGameplayTag& Tag : AbilitySpec.Ability->GetAssetTags())
	{
		if (Tag.MatchesTagExact(GameplayTags::Abilities::Shared::ActivateOnGiven))
		{
			TryActivateAbility(AbilitySpec.Handle);
			return;
		}
	}
}

void UTS_AbilitySystemComponent::AddToAbilityLevel(TSubclassOf<UGameplayAbility> AbilityClass, int32 Level)
{
	if (!GetAvatarActor() || !GetAvatarActor()->HasAuthority()) return;

	if (FGameplayAbilitySpec* AbilitySpec = FindAbilitySpecFromClass(AbilityClass))
	{
		AbilitySpec->Level += Level;
		MarkAbilitySpecDirty(*AbilitySpec);
	}
}
