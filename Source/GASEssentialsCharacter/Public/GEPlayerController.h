// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GameplayAbilitySpec.h"
#include "GEPlayerController.generated.h"

class UGameplayAbility;
class UInputMappingContext;
class UGEPlayerControllerData;

USTRUCT(BlueprintType)
struct FInputMappingContextData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UInputMappingContext> InputMappingContext = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Priority = 0;
};

class UInputAction;

USTRUCT(BlueprintType)
struct FGEPlayerControllerBoundAbility
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UGameplayAbility> AbilityClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UInputAction> InputAction = nullptr;
};

/**
 * 
 */
UCLASS()
class GASESSENTIALSCHARACTER_API AGEPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;

	UFUNCTION(BlueprintCallable, Category = "Abilities")
	void ApplyDataAsset(UGEPlayerControllerData* DataAsset);
	
protected:
	UPROPERTY(EditDefaultsOnly, Category = "Abilities")
	TObjectPtr<UGEPlayerControllerData> DataAsset;

	UPROPERTY(EditDefaultsOnly, Category = "Abilities")
	TArray<TSubclassOf<UGameplayAbility>> AbilitiesToGrant;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TArray<FInputMappingContextData> InputContextsToAdd;

	UPROPERTY(EditDefaultsOnly, Category = "Abilities")
	TArray<FGEPlayerControllerBoundAbility> BoundAbilities;

	void ClearAbilitiesAndInput();

private:
	TArray<FGameplayAbilitySpecHandle> GrantedAbilityHandles;

	struct FBoundAbilityInstance
	{
		FGameplayAbilitySpecHandle AbilitySpecHandle;
		TArray<uint32> InputBindingHandles;
	};
	TArray<FBoundAbilityInstance> BoundAbilityInstances;
};