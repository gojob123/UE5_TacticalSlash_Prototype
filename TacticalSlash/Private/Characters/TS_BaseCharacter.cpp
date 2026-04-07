// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/TS_BaseCharacter.h"
#include "AbilitySystem/TS_AbilitySystemComponent.h"
#include "Net/UnrealNetwork.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

ATS_BaseCharacter::ATS_BaseCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	// 화면에 보이지 않을 때도 애니메이션과 Bone 트랜스폼을 항상 업데이트!
	GetMesh()->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
}

void ATS_BaseCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, bAlive);
}

UAbilitySystemComponent* ATS_BaseCharacter::GetAbilitySystemComponent() const
{
	return nullptr;
}

void ATS_BaseCharacter::GiveStartupAbilities()
{
	if (!GetAbilitySystemComponent() || StartupAbilities.IsEmpty()) return;

	for (const TSubclassOf<UGameplayAbility>& Ability : StartupAbilities)
	{
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(Ability);
		GetAbilitySystemComponent()->GiveAbility(AbilitySpec);
	}
}

void ATS_BaseCharacter::GiveStartupAttributes()
{
	if (!GetAbilitySystemComponent() || !StartupAttributes) return;

	FGameplayEffectContextHandle ContextHandle = GetAbilitySystemComponent()->MakeEffectContext();
	FGameplayEffectSpecHandle SpecHandle = GetAbilitySystemComponent()->MakeOutgoingSpec(StartupAttributes, 1.f, ContextHandle);
	GetAbilitySystemComponent()->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
}

void ATS_BaseCharacter::OnHealthChanged(const FOnAttributeChangeData& Data)
{
	if (Data.NewValue <= 0.f)
	{
		Death();
	}
}

void ATS_BaseCharacter::Death()
{
	if (HasAuthority())
	{
		bAlive = false;

		OnRep_bAlive();
	}
}

void ATS_BaseCharacter::OnRep_bAlive()
{
	if (!bAlive)
	{
		if (GetCharacterMovement())
		{
			GetCharacterMovement()->GravityScale = 0.f;
		}

		GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}
