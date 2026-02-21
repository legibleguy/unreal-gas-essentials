// Fill out your copyright notice in the Description page of Project Settings.

#include "GASPawn.h"
#include "AbilitySystemComponent.h"

DEFINE_LOG_CATEGORY(LogGASPawn);

// Sets default values
AGASPawn::AGASPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	PawnAbilityComp = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("PawnAbilityComponent"));
}

// Called when the game starts or when spawned
void AGASPawn::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void AGASPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void AGASPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

UAbilitySystemComponent* AGASPawn::GetAbilitySystemComponent() const
{
	if(PawnAbilityComp == nullptr)
	{
		return nullptr;
	}
	return PawnAbilityComp;
}

void AGASPawn::PossessedBy(AController* NewController)
{
	if (!NewController)
	{
		return;
	}
	
	if (GetController() == NewController)
	{
		Super::PossessedBy(NewController);
		return;
	}
	
	Super::PossessedBy(NewController);

	if(UAbilitySystemComponent* MyASC = GetAbilitySystemComponent())
	{
		
		MyASC->InitAbilityActorInfo(this, this);

		for(const TSubclassOf<UGameplayAbility> AbilityClass : StartupAbilities)
		{
			if(AbilityClass)
			{
				if (auto Spec = MyASC->FindAbilitySpecFromClass(AbilityClass))
				{
					continue;
				}
				MyASC->GiveAbility(FGameplayAbilitySpec(AbilityClass));
			}
		}
	}
}

void AGASPawn::UnPossessed()
{
	Super::UnPossessed();

	if(UAbilitySystemComponent* MyASC = GetAbilitySystemComponent())
	{
		MyASC->ClearActorInfo();

		for(const TSubclassOf<UGameplayAbility> AbilityClass : StartupAbilities)
		{
			if(AbilityClass)
			{
				if (auto Handle = MyASC->FindAbilitySpecFromClass(AbilityClass))
				{
					MyASC->ClearAbility(Handle->Handle);
				}
			}
		}
	}
}

void AGASPawn::GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const
{
	if(GetAbilitySystemComponent())
	{
		TagContainer = GetAbilitySystemComponent()->GetOwnedGameplayTags();
		return;
	}
	TagContainer = PawnTags;
}

FGameplayTagContainer AGASPawn::BP_GetOwnedGameplayTags() const
{
	return IGameplayTagAssetInterface::BP_GetOwnedGameplayTags();
}

bool AGASPawn::HasAnyMatchingGameplayTags(const FGameplayTagContainer& TagContainer) const
{
	return IGameplayTagAssetInterface::HasAnyMatchingGameplayTags(TagContainer);
}

bool AGASPawn::HasAllMatchingGameplayTags(const FGameplayTagContainer& TagContainer) const
{
	return IGameplayTagAssetInterface::HasAllMatchingGameplayTags(TagContainer);
}

bool AGASPawn::HasMatchingGameplayTag(FGameplayTag TagToCheck) const
{
	return IGameplayTagAssetInterface::HasMatchingGameplayTag(TagToCheck);
}
