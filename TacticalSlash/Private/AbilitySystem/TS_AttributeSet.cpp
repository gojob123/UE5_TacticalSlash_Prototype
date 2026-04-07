// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/TS_AttributeSet.h"
#include "Net/UnrealNetwork.h"
#include "GameplayEffectExtension.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "TS_GameplayTags.h"
#include "States/TS_PlayerState.h"
#include "Engine/CurveTable.h"
#include "Characters/TS_BaseCharacter.h"

void UTS_AttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// 값이 바뀌든 안바뀌든 무조건 OnRep 호출!
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, MaxHealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, CurrentHealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, MaxMana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, CurrentMana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, MaxExperience, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, CurrentExperience, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, MaxLevel, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, CurrentLevel, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, MaxGroggy, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, CurrentGroggy, COND_None, REPNOTIFY_Always);
}

void UTS_AttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	// Get Experience Logic
	if (Data.EvaluatedData.Attribute == GetCurrentHealthAttribute())
	{
		// 체력이 음수로 떨어지지 않게 0 ~ MaxHealth 사이로 고정
		SetCurrentHealth(FMath::Clamp(GetCurrentHealth(), 0.f, GetMaxHealth()));

		if (GetCurrentHealth() <= 0.f)
		{
			UAbilitySystemComponent* TargetASC = &Data.Target;
			FGameplayTag ExpGranted = GameplayTags::System::ExpGranted;

			// 출혈 등 지속 데미지로 인해 사망 후, 경험치가 중복 지급되는 현상을 방지
			if (!TargetASC || TargetASC->HasMatchingGameplayTag(ExpGranted)) return;

			FGameplayEventData Payload;
			AActor* Instigator = Data.EffectSpec.GetEffectContext().GetInstigator();
			Payload.Instigator = Instigator;
			Payload.Target = Data.Target.GetAvatarActor();
			UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(Instigator, GameplayTags::Events::Player::GetExperience, Payload);

			TargetASC->AddLooseGameplayTag(ExpGranted);
		}
	}

	// Level Up Logic
	if (Data.EvaluatedData.Attribute == GetCurrentExperienceAttribute())
	{
		// Only Server
		AActor* AvatarActor = GetOwningAbilitySystemComponent()->GetAvatarActor();
		if (!AvatarActor || !AvatarActor->HasAuthority()) return;

		// 만렙일 경우, 경험치를 꽉 채우기
		if (GetMaxLevel() > 0.f && GetCurrentLevel() >= GetMaxLevel())
		{
			SetCurrentExperience(GetMaxExperience());
			return;
		}

		// 레벨이 한번에 2~3레벨씩 오를 경우를 위해 while문으로 작성
		while (GetCurrentExperience() >= GetMaxExperience())
		{
			const float OverExp = GetCurrentExperience() - GetMaxExperience();

			SetCurrentLevel(GetCurrentLevel() + 1.f);

			// 만렙일 경우, 경험치를 꽉 채우기
			if (GetMaxLevel() > 0.f && GetCurrentLevel() >= GetMaxLevel())
			{
				SetCurrentExperience(GetMaxExperience());
				break;
			}

			// 레벨업할 경우, 커브테이블에 따라 경험치, HP, MP 최대치 소폭 상승
			ATS_PlayerState* PS = Cast<ATS_PlayerState>(GetOwningActor());
			if (PS && PS->LevelUpCurveTable)
			{
				const float NewLevel = GetCurrentLevel();

				FRealCurve* ExpCurve = PS->LevelUpCurveTable->FindCurve(FName("ExperienceAmount"), FString("LevelUpContext"));
				if (ExpCurve)
				{
					SetMaxExperience(ExpCurve->Eval(NewLevel));
				}

				FRealCurve* HealthCurve = PS->LevelUpCurveTable->FindCurve(FName("HealthAmount"), FString("LevelUpContext"));
				if (HealthCurve)
				{
					SetMaxHealth(HealthCurve->Eval(NewLevel));

					// 레벨업할 경우, 풀피 회복
					SetCurrentHealth(GetMaxHealth());
				}

				FRealCurve* ManaCurve = PS->LevelUpCurveTable->FindCurve(FName("ManaAmount"), FString("LevelUpContext"));
				if (ManaCurve)
				{
					SetMaxMana(ManaCurve->Eval(NewLevel));

					// 레벨업할 경우, 풀마나 회복
					SetCurrentMana(GetMaxMana());
				}
			}

			SetCurrentExperience(OverExp);
		}
	}
}

void UTS_AttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, MaxHealth, OldValue);
}

void UTS_AttributeSet::OnRep_CurrentHealth(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, CurrentHealth, OldValue);
}

void UTS_AttributeSet::OnRep_MaxMana(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, MaxMana, OldValue);
}

void UTS_AttributeSet::OnRep_CurrentMana(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, CurrentMana, OldValue);
}

void UTS_AttributeSet::OnRep_MaxExperience(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, MaxExperience, OldValue);
}

void UTS_AttributeSet::OnRep_CurrentExperience(const FGameplayAttributeData & OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, CurrentExperience, OldValue);
}

void UTS_AttributeSet::OnRep_MaxLevel(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, MaxLevel, OldValue);
}

void UTS_AttributeSet::OnRep_CurrentLevel(const FGameplayAttributeData & OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, CurrentLevel, OldValue);
}

void UTS_AttributeSet::OnRep_MaxGroggy(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, MaxGroggy, OldValue);
}

void UTS_AttributeSet::OnRep_CurrentGroggy(const FGameplayAttributeData & OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, CurrentGroggy, OldValue);
}
