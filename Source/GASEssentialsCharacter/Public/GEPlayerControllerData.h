// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GEPlayerController.h"
#include "GEPlayerControllerData.generated.h"

/**
 * 
 */
UCLASS(BlueprintType)
class GASESSENTIALSCHARACTER_API UGEPlayerControllerData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category = "Abilities")
	TArray<TSubclassOf<UGameplayAbility>> AbilitiesToGrant;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TArray<FInputMappingContextData> InputContextsToAdd;

	UPROPERTY(EditDefaultsOnly, Category = "Abilities")
	TArray<FGEPlayerControllerBoundAbility> BoundAbilities;
	
};
