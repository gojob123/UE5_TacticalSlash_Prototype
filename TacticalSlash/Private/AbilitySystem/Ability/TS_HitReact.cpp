// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Ability/TS_HitReact.h"

UTS_HitReact::UTS_HitReact()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerInitiated;
}

void UTS_HitReact::UpdateHitDirection(AActor* Instigator)
{
	AvatarForward = GetAvatarActorFromActorInfo()->GetActorForwardVector();

	const FVector AvatarLocation = GetAvatarActorFromActorInfo()->GetActorLocation();
	const FVector InstigatorLocation = Instigator->GetActorLocation();

	InstigatorForward = InstigatorLocation - AvatarLocation;
	InstigatorForward.Normalize();
}
