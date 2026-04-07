// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Ability/TS_ShieldMaster.h"
#include "Weapons/TS_BaseShield.h"
#include "Characters/TS_PlayerCharacter.h"

UTS_ShieldMaster::UTS_ShieldMaster()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerOnly;
}

void UTS_ShieldMaster::SpawnShield()
{
	if (!ShieldClass || !GetAvatarActorFromActorInfo()) return;

	// Spawn Shield
	FActorSpawnParameters Params;
	Params.Owner = GetAvatarActorFromActorInfo();
	Params.Instigator = Cast<APawn>(GetAvatarActorFromActorInfo());
	BaseShield = GetWorld()->SpawnActor<ATS_BaseShield>(ShieldClass, Params);

	if (!BaseShield) return;

	// Attach Shield To ShieldSocket
	ATS_PlayerCharacter* PlayerCharacter = Cast<ATS_PlayerCharacter>(GetAvatarActorFromActorInfo());
	FAttachmentTransformRules Rules(EAttachmentRule::SnapToTarget, EAttachmentRule::KeepRelative, EAttachmentRule::KeepWorld, true);
	BaseShield->AttachToComponent(PlayerCharacter->GetMesh(), Rules, SocketName);
}
