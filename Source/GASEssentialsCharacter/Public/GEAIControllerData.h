// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "GEAIControllerData.generated.h"

class UGameplayAbility;
class UGameplayEffect;

/**
 * Data asset for configuring AI controller abilities, effects, and tags
 */
UCLASS(BlueprintType)
class GASESSENTIALSCHARACTER_API UGEAIControllerData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category = "Abilities")
	TArray<TSubclassOf<UGameplayAbility>> AbilitiesToGrant;

	UPROPERTY(EditDefaultsOnly, Category = "Effects")
	TArray<TSubclassOf<UGameplayEffect>> GameplayEffectsToApply;

	UPROPERTY(EditDefaultsOnly, Category = "Tags")
	FGameplayTagContainer LooseTagsToGrant;
};
