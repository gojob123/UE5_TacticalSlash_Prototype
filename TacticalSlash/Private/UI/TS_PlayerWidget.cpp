// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/TS_PlayerWidget.h"
#include "UI/TS_AttributeWidget.h"

void UTS_PlayerWidget::InitializePlayerWidget(UAbilitySystemComponent* ASC, UTS_AttributeSet* AS)
{
	if (!ASC || !AS) return;

	if (HealthBar)
	{
		HealthBar->InitializeAttributeWidget(ASC, AS);
	}
	if (ManaBar)
	{
		ManaBar->InitializeAttributeWidget(ASC, AS);
	}
	if (ExperienceBar)
	{
		ExperienceBar->InitializeAttributeWidget(ASC, AS);
	}
	if (LevelText)
	{
		LevelText->InitializeAttributeWidget(ASC, AS);
	}
}
