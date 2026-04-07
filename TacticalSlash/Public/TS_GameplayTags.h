// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "NativeGameplayTags.h"

namespace GameplayTags
{
	namespace Abilities
	{
		namespace Shared
		{
			TACTICALSLASH_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(ActivateOnGiven);
			TACTICALSLASH_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(HitReact);
			TACTICALSLASH_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Death);
		}
		namespace Player
		{
			TACTICALSLASH_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(LightAttack);
			TACTICALSLASH_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Buff);
			TACTICALSLASH_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stab);

			TACTICALSLASH_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(BlockCharacterJump);
		}
		namespace Enemy
		{

		}
	}
	namespace Events
	{
		namespace Shared
		{
			TACTICALSLASH_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(HitReact);
		}
		namespace Player
		{
			TACTICALSLASH_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attack);

			TACTICALSLASH_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(WeaponCollisionOn);
			TACTICALSLASH_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(WeaponCollisionOff);

			TACTICALSLASH_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(GetExperience);
		}
		namespace Enemy
		{

		}
	}
	namespace Status
	{
		namespace Shared
		{
			TACTICALSLASH_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Death);
		}
		namespace Enemy
		{
			TACTICALSLASH_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Groggy);
		}
	}
	namespace Cooldown
	{
		TACTICALSLASH_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stab);
		TACTICALSLASH_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Buff);
	}
	namespace Buff
	{
		TACTICALSLASH_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Shinbi);
		TACTICALSLASH_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Kwang);
		TACTICALSLASH_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(GreyStone);
	}
	namespace System
	{
		TACTICALSLASH_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(ExpGranted);
	}
}
