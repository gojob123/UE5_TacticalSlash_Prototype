// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "TS_EnemyWidgetComponent.generated.h"

class UAbilitySystemComponent;
class UTS_AttributeSet;

UCLASS()
class TACTICALSLASH_API UTS_EnemyWidgetComponent : public UWidgetComponent
{
	GENERATED_BODY()

public:
	void InitializeWidgetComponent(UAbilitySystemComponent* ASC, UTS_AttributeSet* AS);
	
};
