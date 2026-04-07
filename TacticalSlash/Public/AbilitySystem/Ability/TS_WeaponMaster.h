// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Ability/TS_GameplayAbility.h"
#include "TS_WeaponMaster.generated.h"

class ATS_BaseWeapon;

// Weapon Spawn && Hit Enemy
UCLASS()
class TACTICALSLASH_API UTS_WeaponMaster : public UTS_GameplayAbility
{
	GENERATED_BODY()

public:
	UTS_WeaponMaster();

protected:
	UFUNCTION(BlueprintCallable, Category = "Slash|Weapon")
	void SpawnWeapon();

	UPROPERTY(EditDefaultsOnly, Category = "Slash|Weapon")
	TSubclassOf<AActor> WeaponClass;

	UPROPERTY(EditDefaultsOnly, Category = "Slash|Weapon")
	FName SocketName;

	UPROPERTY(BlueprintReadOnly, Category = "Slash|Weapon")
	TObjectPtr<ATS_BaseWeapon> BaseWeapon;

private:

	
};
