// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/TS_BaseCharacter.h"
#include "TS_EnemyCharacter.generated.h"

class UAbilitySystemComponent;
class UTS_AttributeSet;
class UTS_EnemyWidgetComponent;

UCLASS()
class TACTICALSLASH_API ATS_EnemyCharacter : public ATS_BaseCharacter
{
	GENERATED_BODY()
	
public:
	ATS_EnemyCharacter();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual UTS_AttributeSet* GetAttributeSet() const override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Slash|Level")
	int32 ExpLevel = 1;

private:
	UPROPERTY(VisibleAnywhere, Category = "Slash|Abilities")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY()
	TObjectPtr<UTS_AttributeSet> AttributeSet;

	UPROPERTY(VisibleAnywhere, Category = "Slash|Widget")
	TObjectPtr<UTS_EnemyWidgetComponent> EnemyWidgetComponent;
	
};
