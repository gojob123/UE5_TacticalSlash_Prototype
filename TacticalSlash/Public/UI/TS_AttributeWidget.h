// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AbilitySystem/TS_AttributeSet.h"
#include "TS_AttributeWidget.generated.h"

class UAbilitySystemComponent;

UCLASS()
class TACTICALSLASH_API UTS_AttributeWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Slash|Attributes")
	FGameplayAttribute Attribute;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Slash|Attributes")
	FGameplayAttribute MaxAttribute;

	UFUNCTION(BlueprintCallable, Category = "Slash|Attributes")
	void InitializeAttributeWidget(UAbilitySystemComponent* ASC, UTS_AttributeSet* AS);

	UFUNCTION(BlueprintImplementableEvent, Category = "Slash|Attributes", meta = (DisplayName = "On Attribute Change"))
	void BP_OnAttributeChange(float NewValue, float NewMaxValue);

protected:
	void UpdateAttributeWidgetValues();

private:
	// UI는 데이터를 참조만 할 뿐, 소유해서는 안되기 때문에 Weak포인터를 사용!
	TWeakObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	TWeakObjectPtr<UTS_AttributeSet> AttributeSet;

};
