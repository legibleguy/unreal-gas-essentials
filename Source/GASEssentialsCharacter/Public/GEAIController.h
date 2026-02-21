// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "GameplayAbilitySpec.h"
#include "GameplayTagContainer.h"
#include "ActiveGameplayEffectHandle.h"
#include "GEAIController.generated.h"

class UGameplayAbility;
class UGameplayEffect;
class UGEAIControllerData;

/**
 * AIController that grants gameplay abilities, effects, and tags to possessed pawns
 */
UCLASS()
class GASESSENTIALSCHARACTER_API AGEAIController : public AAIController
{
	GENERATED_BODY()

public:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;

	UFUNCTION(BlueprintCallable, Category = "Abilities")
	void ApplyDataAsset(UGEAIControllerData* DataAsset);

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Abilities")
	TObjectPtr<UGEAIControllerData> DataAsset;

	UPROPERTY(EditDefaultsOnly, Category = "Abilities")
	TArray<TSubclassOf<UGameplayAbility>> AbilitiesToGrant;

	UPROPERTY(EditDefaultsOnly, Category = "Effects")
	TArray<TSubclassOf<UGameplayEffect>> GameplayEffectsToApply;

	UPROPERTY(EditDefaultsOnly, Category = "Tags")
	FGameplayTagContainer LooseTagsToGrant;

	void ClearAbilitiesEffectsAndTags();

private:
	TArray<FGameplayAbilitySpecHandle> GrantedAbilityHandles;
	TArray<FActiveGameplayEffectHandle> AppliedEffectHandles;
	FGameplayTagContainer GrantedLooseTags;
};
