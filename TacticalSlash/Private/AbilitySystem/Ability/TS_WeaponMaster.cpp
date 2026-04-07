// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Ability/TS_WeaponMaster.h"
#include "Weapons/TS_BaseWeapon.h"
#include "Characters/TS_PlayerCharacter.h"

UTS_WeaponMaster::UTS_WeaponMaster()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerOnly;
}

void UTS_WeaponMaster::SpawnWeapon()
{
	if (!WeaponClass || !GetAvatarActorFromActorInfo()) return;

	// Spawn Weapon
	FActorSpawnParameters Params;
	Params.Owner = GetAvatarActorFromActorInfo();
	Params.Instigator = Cast<APawn>(GetAvatarActorFromActorInfo());
	BaseWeapon = GetWorld()->SpawnActor<ATS_BaseWeapon>(WeaponClass, Params);

	if (!BaseWeapon) return;

	// Attach Weapon To WeaponSocket
	ATS_PlayerCharacter* PlayerCharacter = Cast<ATS_PlayerCharacter>(GetAvatarActorFromActorInfo());
	FAttachmentTransformRules Rules(EAttachmentRule::SnapToTarget, EAttachmentRule::KeepRelative, EAttachmentRule::KeepWorld, true);
	BaseWeapon->AttachToComponent(PlayerCharacter->GetMesh(), Rules, SocketName);
}
