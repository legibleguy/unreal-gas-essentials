// Fill out your copyright notice in the Description page of Project Settings.


#include "GASActor.h"


// Sets default values
AGASActor::AGASActor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	ASC = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("ASC"));
}

// Called when the game starts or when spawned
void AGASActor::BeginPlay()
{
	Super::BeginPlay();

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

		for(const TSubclassOf<UGameplayEffect> EffectClass : StartupEffects)
		{
			if(EffectClass)
			{
				
			}
		}
	}
	
}

void AGASActor::GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const
{
	TagContainer = ASC->GetOwnedGameplayTags();
}

// Called every frame
void AGASActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

