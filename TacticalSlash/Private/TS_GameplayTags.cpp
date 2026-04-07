// Fill out your copyright notice in the Description page of Project Settings.


#include "TS_GameplayTags.h"

namespace GameplayTags
{
	namespace Abilities
	{
		namespace Shared
		{
			UE_DEFINE_GAMEPLAY_TAG(ActivateOnGiven, "GameplayTags.Abilities.Shared.ActivateOnGiven");
			UE_DEFINE_GAMEPLAY_TAG(HitReact, "GameplayTags.Abilities.Shared.HitReact");
			UE_DEFINE_GAMEPLAY_TAG(Death, "GameplayTags.Abilities.Shared.Death");
		}
		namespace Player
		{
			UE_DEFINE_GAMEPLAY_TAG(LightAttack, "GameplayTags.Abilities.Player.LightAttack");
			UE_DEFINE_GAMEPLAY_TAG(Buff, "GameplayTags.Abilities.Player.Buff");
			UE_DEFINE_GAMEPLAY_TAG(Stab, "GameplayTags.Abilities.Player.Stab");

			UE_DEFINE_GAMEPLAY_TAG(BlockCharacterJump, "GameplayTags.Abilities.Player.BlockCharacterJump");
		}
		namespace Enemy
		{

		}
	}
	namespace Events
	{
		namespace Shared
		{
			UE_DEFINE_GAMEPLAY_TAG(HitReact, "GameplayTags.Events.Shared.HitReact");
		}
		namespace Player
		{
			UE_DEFINE_GAMEPLAY_TAG(Attack, "GameplayTags.Events.Player.Attack");

			UE_DEFINE_GAMEPLAY_TAG(WeaponCollisionOn, "GameplayTags.Events.Player.WeaponCollisionOn");
			UE_DEFINE_GAMEPLAY_TAG(WeaponCollisionOff, "GameplayTags.Events.Player.WeaponCollisionOff");

			UE_DEFINE_GAMEPLAY_TAG(GetExperience, "GameplayTags.Events.Player.GetExperience");
		}
		namespace Enemy
		{

		}
	}
	namespace Status
	{
		namespace Shared
		{
			UE_DEFINE_GAMEPLAY_TAG(Death, "GameplayTags.Status.Shared.Death");
		}
		namespace Enemy
		{
			UE_DEFINE_GAMEPLAY_TAG(Groggy, "GameplayTags.Status.Enemy.Groggy");
		}
	}
	namespace Cooldown
	{
		UE_DEFINE_GAMEPLAY_TAG(Stab, "GameplayTags.Cooldown.Stab");
		UE_DEFINE_GAMEPLAY_TAG(Buff, "GameplayTags.Cooldown.Buff");
	}
	namespace Buff
	{
		UE_DEFINE_GAMEPLAY_TAG(Shinbi, "GameplayTags.Buff.Shinbi");
		UE_DEFINE_GAMEPLAY_TAG(Kwang, "GameplayTags.Buff.Kwang");
		UE_DEFINE_GAMEPLAY_TAG(GreyStone, "GameplayTags.Buff.GreyStone");
	}
	namespace System
	{
		UE_DEFINE_GAMEPLAY_TAG(ExpGranted, "GameplayTags.System.ExpGranted");
	}
}
