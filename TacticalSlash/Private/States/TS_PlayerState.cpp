// Fill out your copyright notice in the Description page of Project Settings.


#include "States/TS_PlayerState.h"
#include "AbilitySystem/TS_AbilitySystemComponent.h"
#include "AbilitySystem/TS_AttributeSet.h"

ATS_PlayerState::ATS_PlayerState()
{
	SetNetUpdateFrequency(100.f);

	AbilitySystemComponent = CreateDefaultSubobject<UTS_AbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	AttributeSet = CreateDefaultSubobject<UTS_AttributeSet>("AttributeSet");
}

UAbilitySystemComponent* ATS_PlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}
