// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/TS_BaseCharacter.h"
#include "TS_PlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UUserWidget;
class UGameplayEffect;

UCLASS()
class TACTICALSLASH_API ATS_PlayerCharacter : public ATS_BaseCharacter
{
	GENERATED_BODY()

public:
	ATS_PlayerCharacter();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual UTS_AttributeSet* GetAttributeSet() const override;

	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;

protected:
	virtual void Death() override;
	
	UFUNCTION(BlueprintCallable)
	void RequestRespawn();

	UFUNCTION(Server, Reliable)
	void ServerRespawn();
	
	UFUNCTION(NetMulticast, Reliable)
	void MulticastRespawn();

	void ResetAttributes();
	void TeleportToPlayerStart();

private:
	UPROPERTY(VisibleAnywhere, Category = "Slash|Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, Category = "Slash|Camera")
	TObjectPtr<UCameraComponent> FollowCamera;
	
	UPROPERTY(EditDefaultsOnly, Category = "Slash|Effect")
	TSubclassOf<UGameplayEffect> ResetAttributesEffect;

#pragma region Widgets

	UPROPERTY(EditDefaultsOnly, Category = "Slash|Widget")
	TSubclassOf<UUserWidget> GameOverWidgetClass;

	UPROPERTY()
	TObjectPtr<UUserWidget> GameOverWidget;

#pragma endregion

};
