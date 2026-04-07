// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/TS_AttributeWidget.h"

void UTS_AttributeWidget::InitializeAttributeWidget(UAbilitySystemComponent* ASC, UTS_AttributeSet* AS)
{
	if (!ASC || !AS) return;

	AbilitySystemComponent = ASC;
	AttributeSet = AS;

	// 최초 1회 실행 (화면에 그리기)
	UpdateAttributeWidgetValues();

	// 현재 Attribute값이 바뀔 때마다 업데이트 되도록 Lambda 바인딩!
	if (Attribute.IsValid())
	{
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(Attribute).AddLambda([this](const FOnAttributeChangeData& Data)
		{
			UpdateAttributeWidgetValues();
		});
	}

	// 최대 Attribute값이 바뀔 때마다 업데이트 되도록 Lambda 바인딩!
	if (MaxAttribute.IsValid())
	{
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(MaxAttribute).AddLambda([this](const FOnAttributeChangeData& Data)
		{
			UpdateAttributeWidgetValues();
		});
	}
}

void UTS_AttributeWidget::UpdateAttributeWidgetValues()
{
	const float NewValue = Attribute.GetNumericValue(AttributeSet.Get());
	const float NewMaxValue = MaxAttribute.GetNumericValue(AttributeSet.Get());

	BP_OnAttributeChange(NewValue, NewMaxValue);
}
