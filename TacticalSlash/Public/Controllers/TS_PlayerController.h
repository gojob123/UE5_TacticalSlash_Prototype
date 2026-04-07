// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TS_PlayerController.generated.h"

class UInputMappingContext;
class UInputAction;
struct FInputActionValue;
struct FGameplayTag;
class UAbilitySystemComponent;
class UTS_PlayerWidget;

UCLASS()
class TACTICALSLASH_API ATS_PlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void SetupInputComponent() override;
	virtual void OnPossess(APawn* InPawn) override;  // Only Server
	virtual void AcknowledgePossession(class APawn* P) override;  // Only Client

	void ActivateAbility(const FGameplayTag& AbilityTag) const;

	UAbilitySystemComponent* GetAbilitySystemComponent() const;

private:

#pragma region Input

	UPROPERTY(EditDefaultsOnly, Category = "Slash|Input")
	TArray<TObjectPtr<UInputMappingContext>> InputMappingContexts;

	UPROPERTY(EditDefaultsOnly, Category = "Slash|Input|Movement")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditDefaultsOnly, Category = "Slash|Input|Movement")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Slash|Input|Movement")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, Category = "Slash|Input|Widget")
	TObjectPtr<UInputAction> PauseAction;

	UPROPERTY(EditDefaultsOnly, Category = "Slash|Input|Ability")
	TObjectPtr<UInputAction> LightAttackAction;

	UPROPERTY(EditDefaultsOnly, Category = "Slash|Input|Ability")
	TObjectPtr<UInputAction> BuffAction;

	UPROPERTY(EditDefaultsOnly, Category = "Slash|Input|Ability")
	TObjectPtr<UInputAction> StabAction;

	void Jump();
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void Pause();
	void LightAttack();
	void Buff();
	void Stab();

#pragma endregion

#pragma region Widgets

	UPROPERTY(EditDefaultsOnly, Category = "Slash|Widget")
	TSubclassOf<UUserWidget> PauseWidgetClass;

	UPROPERTY()
	TObjectPtr<UUserWidget> PauseWidget;

	bool bPauseWidgetOpen = false;

	UPROPERTY(EditDefaultsOnly, Category = "Slash|Widget")
	TSubclassOf<UTS_PlayerWidget> PlayerWidgetClass;

	UPROPERTY()
	TObjectPtr<UTS_PlayerWidget> PlayerWidget;

	void AddPlayerWidget();

#pragma endregion

#pragma region AbilitySystemComponent

	// const 함수 안에서 예외적으로 값을 덮어쓸 수 있게 해주는 mutable
	// 최초 1회 AbilitySystemComponent를 찾아서 저장(캐싱)해두는 용도!
	mutable UAbilitySystemComponent* AbilitySystemComponent;

#pragma endregion

};
