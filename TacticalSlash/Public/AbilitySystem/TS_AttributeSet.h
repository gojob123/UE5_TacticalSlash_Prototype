// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "TS_AttributeSet.generated.h"

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

UCLASS()
class TACTICALSLASH_API UTS_AttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;

#pragma region Attribute Set

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxHealth)
	FGameplayAttributeData MaxHealth;

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_CurrentHealth)
	FGameplayAttributeData CurrentHealth;

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxMana)
	FGameplayAttributeData MaxMana;

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_CurrentMana)
	FGameplayAttributeData CurrentMana;

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxExperience)
	FGameplayAttributeData MaxExperience;

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_CurrentExperience)
	FGameplayAttributeData CurrentExperience;

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxLevel)
	FGameplayAttributeData MaxLevel;

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_CurrentLevel)
	FGameplayAttributeData CurrentLevel;

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxGroggy)
	FGameplayAttributeData MaxGroggy;

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_CurrentGroggy)
	FGameplayAttributeData CurrentGroggy;

	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_CurrentHealth(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_MaxMana(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_CurrentMana(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_MaxExperience(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_CurrentExperience(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_MaxLevel(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_CurrentLevel(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_MaxGroggy(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_CurrentGroggy(const FGameplayAttributeData& OldValue);

	ATTRIBUTE_ACCESSORS(ThisClass, MaxHealth);
	ATTRIBUTE_ACCESSORS(ThisClass, CurrentHealth);
	ATTRIBUTE_ACCESSORS(ThisClass, MaxMana);
	ATTRIBUTE_ACCESSORS(ThisClass, CurrentMana);
	ATTRIBUTE_ACCESSORS(ThisClass, MaxExperience);
	ATTRIBUTE_ACCESSORS(ThisClass, CurrentExperience);
	ATTRIBUTE_ACCESSORS(ThisClass, MaxLevel);
	ATTRIBUTE_ACCESSORS(ThisClass, CurrentLevel);
	ATTRIBUTE_ACCESSORS(ThisClass, MaxGroggy);
	ATTRIBUTE_ACCESSORS(ThisClass, CurrentGroggy);

#pragma endregion
	
};
