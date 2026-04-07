// Fill out your copyright notice in the Description page of Project Settings.


#include "AsyncTasks/TS_AttributeChangeAsyncTask.h"
#include "AbilitySystemComponent.h"

UTS_AttributeChangeAsyncTask* UTS_AttributeChangeAsyncTask::WaitAttributeChange(UAbilitySystemComponent* ASC, FGameplayAttribute Attribute)
{
    UTS_AttributeChangeAsyncTask* Task = NewObject<UTS_AttributeChangeAsyncTask>();

    Task->AbilitySystemComponent = ASC;
    Task->AttributeToWait = Attribute;

    if (!ASC)
    {
        Task->RemoveFromRoot();
        return nullptr;
    }

    ASC->GetGameplayAttributeValueChangeDelegate(Attribute).AddUObject(Task, &ThisClass::AttributeChanged);
    return Task;
}

void UTS_AttributeChangeAsyncTask::EndTask()
{
    if (AbilitySystemComponent.IsValid())
    {
        AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(AttributeToWait).RemoveAll(this);
    }

    SetReadyToDestroy();
    MarkAsGarbage();
}

void UTS_AttributeChangeAsyncTask::AttributeChanged(const FOnAttributeChangeData& Data)
{
    OnAttributeChanged.Broadcast(Data.Attribute, Data.NewValue, Data.OldValue);
}
