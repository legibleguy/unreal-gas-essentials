// Fill out your copyright notice in the Description page of Project Settings.

#include "GEAIController.h"
#include "GEAIControllerData.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Pawn.h"

void AGEAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (!InPawn)
	{
		return;
	}

	IAbilitySystemInterface* AbilitySystemInterface = Cast<IAbilitySystemInterface>(InPawn);
	if (AbilitySystemInterface)
	{
		UAbilitySystemComponent* AbilitySystemComponent = AbilitySystemInterface->GetAbilitySystemComponent();
		if (AbilitySystemComponent)
		{
			// Grant abilities
			for (const TSubclassOf<UGameplayAbility>& AbilityClass : AbilitiesToGrant)
			{
				if (AbilityClass)
				{
					FGameplayAbilitySpecHandle Handle = AbilitySystemComponent->GiveAbility(FGameplayAbilitySpec(AbilityClass));
					GrantedAbilityHandles.Add(Handle);
				}
			}

			// Apply gameplay effects
			for (const TSubclassOf<UGameplayEffect>& EffectClass : GameplayEffectsToApply)
			{
				if (EffectClass)
				{
					FGameplayEffectContextHandle EffectContext = AbilitySystemComponent->MakeEffectContext();
					EffectContext.AddSourceObject(this);
					FGameplayEffectSpecHandle SpecHandle = AbilitySystemComponent->MakeOutgoingSpec(EffectClass, 1.0f, EffectContext);
					if (SpecHandle.IsValid())
					{
						FActiveGameplayEffectHandle ActiveHandle = AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
						AppliedEffectHandles.Add(ActiveHandle);
					}
				}
			}

			// Add loose tags
			if (LooseTagsToGrant.Num() > 0)
			{
				AbilitySystemComponent->AddLooseGameplayTags(LooseTagsToGrant);
				GrantedLooseTags.AppendTags(LooseTagsToGrant);
			}
		}
	}

	if (DataAsset)
	{
		ApplyDataAsset(DataAsset);
	}
}

void AGEAIController::ApplyDataAsset(UGEAIControllerData* InDataAsset)
{
	if (!InDataAsset)
	{
		return;
	}

	APawn* MyPawn = GetPawn();
	if (!MyPawn)
	{
		return;
	}

	IAbilitySystemInterface* AbilitySystemInterface = Cast<IAbilitySystemInterface>(MyPawn);
	UAbilitySystemComponent* AbilitySystemComponent = AbilitySystemInterface ? AbilitySystemInterface->GetAbilitySystemComponent() : nullptr;

	if (AbilitySystemComponent)
	{
		// Grant abilities
		for (const TSubclassOf<UGameplayAbility>& AbilityClass : InDataAsset->AbilitiesToGrant)
		{
			if (AbilityClass)
			{
				FGameplayAbilitySpecHandle Handle = AbilitySystemComponent->GiveAbility(FGameplayAbilitySpec(AbilityClass));
				GrantedAbilityHandles.Add(Handle);
			}
		}

		// Apply gameplay effects
		for (const TSubclassOf<UGameplayEffect>& EffectClass : InDataAsset->GameplayEffectsToApply)
		{
			if (EffectClass)
			{
				FGameplayEffectContextHandle EffectContext = AbilitySystemComponent->MakeEffectContext();
				EffectContext.AddSourceObject(this);
				FGameplayEffectSpecHandle SpecHandle = AbilitySystemComponent->MakeOutgoingSpec(EffectClass, 1.0f, EffectContext);
				if (SpecHandle.IsValid())
				{
					FActiveGameplayEffectHandle ActiveHandle = AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
					AppliedEffectHandles.Add(ActiveHandle);
				}
			}
		}

		// Add loose tags
		if (InDataAsset->LooseTagsToGrant.Num() > 0)
		{
			AbilitySystemComponent->AddLooseGameplayTags(InDataAsset->LooseTagsToGrant);
			GrantedLooseTags.AppendTags(InDataAsset->LooseTagsToGrant);
		}
	}
}

void AGEAIController::OnUnPossess()
{
	ClearAbilitiesEffectsAndTags();

	Super::OnUnPossess();
}

void AGEAIController::ClearAbilitiesEffectsAndTags()
{
	APawn* PossessedPawn = GetPawn();

	if (PossessedPawn)
	{
		IAbilitySystemInterface* AbilitySystemInterface = Cast<IAbilitySystemInterface>(PossessedPawn);
		if (AbilitySystemInterface)
		{
			UAbilitySystemComponent* AbilitySystemComponent = AbilitySystemInterface->GetAbilitySystemComponent();
			if (AbilitySystemComponent)
			{
				// Remove abilities
				for (const FGameplayAbilitySpecHandle& Handle : GrantedAbilityHandles)
				{
					if (Handle.IsValid())
					{
						AbilitySystemComponent->ClearAbility(Handle);
					}
				}

				// Remove gameplay effects
				for (const FActiveGameplayEffectHandle& Handle : AppliedEffectHandles)
				{
					if (Handle.IsValid())
					{
						AbilitySystemComponent->RemoveActiveGameplayEffect(Handle);
					}
				}

				// Remove loose tags
				if (GrantedLooseTags.Num() > 0)
				{
					AbilitySystemComponent->RemoveLooseGameplayTags(GrantedLooseTags);
				}
			}
		}
	}

	GrantedAbilityHandles.Empty();
	AppliedEffectHandles.Empty();
	GrantedLooseTags.Reset();
}
