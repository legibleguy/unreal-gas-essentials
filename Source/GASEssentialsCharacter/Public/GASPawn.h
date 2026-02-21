// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "AbilitySystemInterface.h"
#include "GameplayTagAssetInterface.h"
#include "GASPawn.generated.h"

class UGameplayAbility;
DECLARE_LOG_CATEGORY_EXTERN(LogGASPawn, Log, All);

UCLASS()
class GASESSENTIALSCHARACTER_API AGASPawn : public APawn, public IAbilitySystemInterface, public IGameplayTagAssetInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AGASPawn();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

protected:
	UPROPERTY(EditDefaultsOnly, Category="Abilities")
	TArray<TSubclassOf<UGameplayAbility>> StartupAbilities;

public:
	virtual void PossessedBy(AController* NewController) override;
	virtual void UnPossessed() override;

protected:
	UPROPERTY(EditDefaultsOnly, Category="Abilities")
	UAbilitySystemComponent* PawnAbilityComp;

	//Only applicable when not using Ability System
	UPROPERTY(EditDefaultsOnly, Category="Abilities")
	FGameplayTagContainer PawnTags;

public:
	virtual void GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const override;
	virtual FGameplayTagContainer BP_GetOwnedGameplayTags() const override;
	virtual bool HasAnyMatchingGameplayTags(const FGameplayTagContainer& TagContainer) const override;
	virtual bool HasAllMatchingGameplayTags(const FGameplayTagContainer& TagContainer) const override;
	virtual bool HasMatchingGameplayTag(FGameplayTag TagToCheck) const override;
};
