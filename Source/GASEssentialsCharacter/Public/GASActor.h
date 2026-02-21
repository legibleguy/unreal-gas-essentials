// Fill out your copyright notice in the Description page of Project Settings

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "GASActor.generated.h"

UCLASS()
class GASESSENTIALSCHARACTER_API AGASActor : public AActor, public IAbilitySystemInterface, public IGameplayTagAssetInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AGASActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly)
	UAbilitySystemComponent* ASC;

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override { return ASC; }

	virtual void GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:
	UPROPERTY(EditAnywhere, Category="Abilities")
	TArray<TSoftClassPtr<UGameplayAbility>> StartupAbilities;

	UPROPERTY(EditAnywhere, Category="Effect")
	TArray<TSoftClassPtr<UGameplayEffect>> StartupEffects;

	UPROPERTY(EditAnywhere, Category="Tags")
	FGameplayTagContainer StartupTags;

private:
	// Handle to keep async loaded assets in memory
	TSharedPtr<struct FStreamableHandle> AssetLoadHandle;

	// Callback when abilities and effects are loaded
	void OnAbilitiesAndEffectsLoaded();
};
