// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/TS_EnemyWidgetComponent.h"
#include "UI/TS_AttributeWidget.h"

void UTS_EnemyWidgetComponent::InitializeWidgetComponent(UAbilitySystemComponent* ASC, UTS_AttributeSet* AS)
{
	UTS_AttributeWidget* AttributeWidget = Cast<UTS_AttributeWidget>(GetUserWidgetObject());
	if (!AttributeWidget) return;

	AttributeWidget->InitializeAttributeWidget(ASC, AS);
}
