// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifyStates/TS_ANS_ToggleWeaponCollision.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "TS_GameplayTags.h"

void UTS_ANS_ToggleWeaponCollision::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	if (!MeshComp || !MeshComp->GetOwner()) return;

	AActor* OwningActor = MeshComp->GetOwner();

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(OwningActor, GameplayTags::Events::Player::WeaponCollisionOn, FGameplayEventData());
}

void UTS_ANS_ToggleWeaponCollision::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	if (!MeshComp || !MeshComp->GetOwner()) return;

	AActor* OwningActor = MeshComp->GetOwner();

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(OwningActor, GameplayTags::Events::Player::WeaponCollisionOff, FGameplayEventData());
}
