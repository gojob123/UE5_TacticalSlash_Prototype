// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "TS_BaseCharacter.generated.h"

class UGameplayAbility;
class UGameplayEffect;
class UTS_AttributeSet;
struct FOnAttributeChangeData;

UCLASS(Abstract)
class TACTICALSLASH_API ATS_BaseCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	ATS_BaseCharacter();
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual UTS_AttributeSet* GetAttributeSet() const { return nullptr; }

protected:
	void GiveStartupAbilities();
	void GiveStartupAttributes();

	void OnHealthChanged(const FOnAttributeChangeData& Data);

	virtual void Death();

	UPROPERTY(ReplicatedUsing = OnRep_bAlive)
	bool bAlive = true;

	UFUNCTION()
	void OnRep_bAlive();

private:
	UPROPERTY(EditDefaultsOnly, Category = "Slash|Abilities")
	TArray<TSubclassOf<UGameplayAbility>> StartupAbilities;

	UPROPERTY(EditDefaultsOnly, Category = "Slash|Attributes")
	TSubclassOf<UGameplayEffect> StartupAttributes;

public:
	FORCEINLINE bool IsAlive() const { return bAlive; }
	FORCEINLINE void SetAlive(bool bNewAlive) { bAlive = bNewAlive; }

};
