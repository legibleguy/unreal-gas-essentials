// Fill out your copyright notice in the Description page of Project Settings.


#include "GASEssentialsChar.h"

#include "AbilitySystemComponent.h"

DEFINE_LOG_CATEGORY(LogGASCharacter);

// Sets default values
AGASEssentialsChar::AGASEssentialsChar()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	CharacterAbilityComp = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("CharacterAbilityComponent"));

}

// Called when the game starts or when spawned
void AGASEssentialsChar::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AGASEssentialsChar::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AGASEssentialsChar::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

UAbilitySystemComponent* AGASEssentialsChar::GetAbilitySystemComponent() const
{
	if(CharacterAbilityComp == nullptr)
	{
		return nullptr;
	}
	return CharacterAbilityComp;
}

void AGASEssentialsChar::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if(UAbilitySystemComponent* MyASC = GetAbilitySystemComponent())
	{
		MyASC->InitAbilityActorInfo(this, this);

		for(const TSubclassOf<UGameplayAbility> AbilityClass : StartupAbilities)
		{
			if(AbilityClass)
			{
				MyASC->GiveAbility(FGameplayAbilitySpec(AbilityClass));
			}
		}
	}
}

void AGASEssentialsChar::GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const
{
	if(GetAbilitySystemComponent())
	{
		TagContainer = GetAbilitySystemComponent()->GetOwnedGameplayTags();
		return;
	}
	TagContainer = CharactersTags;
}

