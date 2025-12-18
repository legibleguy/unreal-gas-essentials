// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "GameplayTagAssetInterface.h"
#include "GASEssentialsChar.generated.h"

class UGameplayAbility;
DECLARE_LOG_CATEGORY_EXTERN(LogGASCharacter, Log, All);

UCLASS()
class GASESSENTIALSCHARACTER_API AGASEssentialsChar : public ACharacter, public IAbilitySystemInterface, public IGameplayTagAssetInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AGASEssentialsChar();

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

protected:
	UPROPERTY(EditDefaultsOnly, Category="Abilities")
	UAbilitySystemComponent* CharacterAbilityComp;

	//Only applicable when not using Ability System
	UPROPERTY(EditDefaultsOnly, Category="Abilities")
	FGameplayTagContainer CharactersTags;

public:
	virtual void GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const override;

};
