// Fill out your copyright notice in the Description page of Project Settings.


#include "GASActor.h"
#include "Engine/AssetManager.h"
#include "Engine/StreamableManager.h"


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

		// Apply Startup Tags
		if (StartupTags.Num() > 0)
		{
			MyASC->AddLooseGameplayTags(StartupTags);
		}

		// Collect all soft references to load
		TArray<FSoftObjectPath> AssetsToLoad;
		for(const TSoftClassPtr<UGameplayAbility>& AbilityClass : StartupAbilities)
		{
			if(!AbilityClass.IsNull())
			{
				AssetsToLoad.Add(AbilityClass.ToSoftObjectPath());
			}
		}

		for(const TSoftClassPtr<UGameplayEffect>& EffectClass : StartupEffects)
		{
			if(!EffectClass.IsNull())
			{
				AssetsToLoad.Add(EffectClass.ToSoftObjectPath());
			}
		}

		// Async load all assets
		if(AssetsToLoad.Num() > 0)
		{
			UAssetManager& AssetManager = UAssetManager::Get();
			AssetLoadHandle = AssetManager.GetStreamableManager().RequestAsyncLoad(
				AssetsToLoad,
				FStreamableDelegate::CreateUObject(this, &AGASActor::OnAbilitiesAndEffectsLoaded)
			);
		}
	}

}

void AGASActor::OnAbilitiesAndEffectsLoaded()
{
	UAbilitySystemComponent* MyASC = GetAbilitySystemComponent();
	if(!MyASC)
	{
		return;
	}

	// Grant abilities
	for(const TSoftClassPtr<UGameplayAbility>& AbilityClass : StartupAbilities)
	{
		if(UClass* LoadedClass = AbilityClass.Get())
		{
			MyASC->GiveAbility(FGameplayAbilitySpec(LoadedClass));
		}
	}

	// Apply effects
	for(const TSoftClassPtr<UGameplayEffect>& EffectClass : StartupEffects)
	{
		if(UClass* LoadedClass = EffectClass.Get())
		{
			FGameplayEffectContextHandle EffectContext = MyASC->MakeEffectContext();
			EffectContext.AddInstigator(this, this);

			FGameplayEffectSpecHandle EffectSpecHandle = MyASC->MakeOutgoingSpec(LoadedClass, 1.0f, EffectContext);
			if (EffectSpecHandle.IsValid())
			{
				MyASC->ApplyGameplayEffectSpecToSelf(*EffectSpecHandle.Data.Get());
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

