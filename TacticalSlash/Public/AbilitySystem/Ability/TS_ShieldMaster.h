// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Ability/TS_GameplayAbility.h"
#include "TS_ShieldMaster.generated.h"

class ATS_BaseShield;

UCLASS()
class TACTICALSLASH_API UTS_ShieldMaster : public UTS_GameplayAbility
{
	GENERATED_BODY()
	
public:
	UTS_ShieldMaster();

protected:
	UFUNCTION(BlueprintCallable, Category = "Slash|Shield")
	void SpawnShield();

	UPROPERTY(EditDefaultsOnly, Category = "Slash|Shield")
	TSubclassOf<AActor> ShieldClass;

	UPROPERTY(EditDefaultsOnly, Category = "Slash|Shield")
	FName SocketName;

	UPROPERTY(BlueprintReadOnly, Category = "Slash|Shield")
	TObjectPtr<ATS_BaseShield> BaseShield;

};
