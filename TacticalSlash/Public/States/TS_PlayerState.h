// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "AbilitySystemInterface.h"
#include "TS_PlayerState.generated.h"

class UAbilitySystemComponent;
class UTS_AttributeSet;
class UCurveTable;

UCLASS()
class TACTICALSLASH_API ATS_PlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	ATS_PlayerState();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	UPROPERTY(EditDefaultsOnly, Category = "Slash|LevelUpStats")
	TObjectPtr<UCurveTable> LevelUpCurveTable;

private:
	UPROPERTY(VisibleAnywhere, Category = "Slash|Abilities")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY()
	TObjectPtr<UTS_AttributeSet> AttributeSet;

public:
	FORCEINLINE UTS_AttributeSet* GetAttributeSet() const { return AttributeSet; }
	
};
