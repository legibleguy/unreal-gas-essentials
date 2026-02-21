// Fill out your copyright notice in the Description page of Project Settings.

#include "GameplayEffectVolume.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "Components/BoxComponent.h"

AGameplayEffectVolume::AGameplayEffectVolume()
{
	PrimaryActorTick.bCanEverTick = false;

	CollisionComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionComponent"));
	RootComponent = CollisionComponent;

	CollisionComponent->SetBoxExtent(FVector(100.0f, 100.0f, 100.0f));
	CollisionComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	CollisionComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	CollisionComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
}

void AGameplayEffectVolume::BeginPlay()
{
	Super::BeginPlay();

	if (CollisionComponent)
	{
		CollisionComponent->OnComponentBeginOverlap.AddDynamic(this, &AGameplayEffectVolume::OnOverlapBegin);
		CollisionComponent->OnComponentEndOverlap.AddDynamic(this, &AGameplayEffectVolume::OnOverlapEnd);
	}
}

void AGameplayEffectVolume::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || OtherActor == this)
	{
		return;
	}

	ApplyEffectsToActor(OtherActor);
}

void AGameplayEffectVolume::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!OtherActor || OtherActor == this)
	{
		return;
	}

	if (bRemoveEffectsOnEndOverlap)
	{
		RemoveEffectsFromActor(OtherActor);
	}
}

void AGameplayEffectVolume::ApplyEffectsToActor(AActor* TargetActor)
{
	if (!TargetActor)
	{
		return;
	}

	IAbilitySystemInterface* ASI = Cast<IAbilitySystemInterface>(TargetActor);
	if (!ASI)
	{
		return;
	}

	UAbilitySystemComponent* TargetASC = ASI->GetAbilitySystemComponent();
	if (!TargetASC)
	{
		return;
	}

	TArray<FActiveGameplayEffectHandle> AppliedHandles;

	for (const TSubclassOf<UGameplayEffect>& EffectClass : GameplayEffectsToApply)
	{
		if (!EffectClass)
		{
			continue;
		}

		FGameplayEffectContextHandle EffectContext = TargetASC->MakeEffectContext();
		EffectContext.AddInstigator(this, this);

		FGameplayEffectSpecHandle EffectSpecHandle = TargetASC->MakeOutgoingSpec(
			EffectClass, EffectLevel, EffectContext);

		if (EffectSpecHandle.IsValid())
		{
			FActiveGameplayEffectHandle ActiveHandle = TargetASC->ApplyGameplayEffectSpecToSelf(
				*EffectSpecHandle.Data.Get());

			if (ActiveHandle.IsValid())
			{
				AppliedHandles.Add(ActiveHandle);
			}
		}
	}

	if (AppliedHandles.Num() > 0 && bRemoveEffectsOnEndOverlap)
	{
		ActiveEffectHandles.Add(TargetActor, AppliedHandles);
	}
}

void AGameplayEffectVolume::RemoveEffectsFromActor(AActor* TargetActor)
{
	if (!TargetActor)
	{
		return;
	}

	TWeakObjectPtr<AActor> WeakActor(TargetActor);
	TArray<FActiveGameplayEffectHandle>* HandleArray = ActiveEffectHandles.Find(WeakActor);

	if (!HandleArray)
	{
		return;
	}

	IAbilitySystemInterface* ASI = Cast<IAbilitySystemInterface>(TargetActor);
	if (!ASI)
	{
		ActiveEffectHandles.Remove(WeakActor);
		return;
	}

	UAbilitySystemComponent* TargetASC = ASI->GetAbilitySystemComponent();
	if (!TargetASC)
	{
		ActiveEffectHandles.Remove(WeakActor);
		return;
	}

	for (const FActiveGameplayEffectHandle& Handle : *HandleArray)
	{
		if (Handle.IsValid())
		{
			TargetASC->RemoveActiveGameplayEffect(Handle);
		}
	}

	ActiveEffectHandles.Remove(WeakActor);
}
