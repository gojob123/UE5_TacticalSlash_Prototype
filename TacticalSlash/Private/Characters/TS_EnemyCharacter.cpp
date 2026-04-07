// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/TS_EnemyCharacter.h"
#include "AbilitySystem/TS_AbilitySystemComponent.h"
#include "AbilitySystem/TS_AttributeSet.h"
#include "UI/TS_EnemyWidgetComponent.h"

ATS_EnemyCharacter::ATS_EnemyCharacter()
{
	AbilitySystemComponent = CreateDefaultSubobject<UTS_AbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);

	AttributeSet = CreateDefaultSubobject<UTS_AttributeSet>("AttributeSet");

	EnemyWidgetComponent = CreateDefaultSubobject<UTS_EnemyWidgetComponent>("EnemyWidgetComponent");
	EnemyWidgetComponent->SetupAttachment(GetRootComponent());
}

UAbilitySystemComponent* ATS_EnemyCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

UTS_AttributeSet* ATS_EnemyCharacter::GetAttributeSet() const
{
	return AttributeSet;
}

void ATS_EnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Server + Client
	if (!GetAbilitySystemComponent()) return;
	GetAbilitySystemComponent()->InitAbilityActorInfo(this, this);

	if (EnemyWidgetComponent)
	{
		EnemyWidgetComponent->InitializeWidgetComponent(GetAbilitySystemComponent(), GetAttributeSet());
	}

	// Only Server
	if (!HasAuthority()) return;
	GiveStartupAbilities();
	GiveStartupAttributes();

	GetAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(GetAttributeSet()->GetCurrentHealthAttribute()).AddUObject(this, &ThisClass::OnHealthChanged);
}
