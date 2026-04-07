// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimInstance/TS_BaseAnimInstance.h"
#include "Characters/TS_BaseCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "TS_GameplayTags.h"

void UTS_BaseAnimInstance::NativeInitializeAnimation()
{
	OwningCharacter = Cast<ATS_BaseCharacter>(TryGetPawnOwner());

	if (OwningCharacter)
	{
		OwningMovementComponent = OwningCharacter->GetCharacterMovement();
	}
}

void UTS_BaseAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
	if (!OwningCharacter || !OwningMovementComponent)
	{
		return;
	}

	GroundSpeed = OwningCharacter->GetVelocity().Size2D();
	bHasAcceleration = OwningMovementComponent->GetCurrentAcceleration().SizeSquared2D() > 0.f;
	bIsFalling = OwningMovementComponent->IsFalling();

	UAbilitySystemComponent* ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(OwningCharacter);
	if (!ASC) return;

	FGameplayTag GroggyTag = GameplayTags::Status::Enemy::Groggy;
	bIsGroggy = ASC->HasMatchingGameplayTag(GroggyTag);
}
