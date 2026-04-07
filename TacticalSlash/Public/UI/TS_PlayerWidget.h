// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TS_PlayerWidget.generated.h"

class UAbilitySystemComponent;
class UTS_AttributeSet;
class UTS_AttributeWidget;

UCLASS()
class TACTICALSLASH_API UTS_PlayerWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void InitializePlayerWidget(UAbilitySystemComponent* ASC, UTS_AttributeSet* AS);

	UPROPERTY(meta = (BindWidget))
	UTS_AttributeWidget* HealthBar;

	UPROPERTY(meta = (BindWidget))
	UTS_AttributeWidget* ManaBar;

	UPROPERTY(meta = (BindWidget))
	UTS_AttributeWidget* ExperienceBar;

	UPROPERTY(meta = (BindWidget))
	UTS_AttributeWidget* LevelText;

};
