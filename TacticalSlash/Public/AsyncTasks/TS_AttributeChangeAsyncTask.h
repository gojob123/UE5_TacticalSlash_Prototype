// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/TS_AttributeSet.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "TS_AttributeChangeAsyncTask.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnAttributeChanged, FGameplayAttribute, Attribute, float, NewValue, float, OldValue);

class UAbilitySystemComponent;
struct FOnAttributeChangeData;

UCLASS(BlueprintType, meta = (ExposedAsyncProxy = AysncTask))
class TACTICALSLASH_API UTS_AttributeChangeAsyncTask : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable)
	FOnAttributeChanged OnAttributeChanged;

	UFUNCTION(BlueprintCallable, meta = (BlueprintInternalUseOnly = "true"))
	static UTS_AttributeChangeAsyncTask* WaitAttributeChange(UAbilitySystemComponent* ASC, FGameplayAttribute Attribute);
	
	UFUNCTION(BlueprintCallable)
	void EndTask();

	void AttributeChanged(const FOnAttributeChangeData& Data);

private:
	TWeakObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	FGameplayAttribute AttributeToWait;

};
