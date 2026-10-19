// YtsCreate


#include "Notifies/GAS_MeleeAttack.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "KismetTraceUtils.h"
#include "AI/NavigationSystemBase.h"
#include "Characters/GAS_BaseCharacter.h"
#include "Characters/GAS_EnemyCharacter.h"
#include "Characters/GAS_PlayerCharacter.h"
#include "GameplayTags/GASTags.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"

void UGAS_MeleeAttack::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime,
                                  const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);

	//1.0 first to check meshcomp is valid?
	if (!IsValid(MeshComp))return;
	if (!IsValid(MeshComp->GetOwner()))return;
	//2.0 call BP_Perform Sphere Trace
	TArray<FHitResult> HitResults = PerformSphereTrace(MeshComp);
	//3.0 Send event to hit actors
	SendEventsToActors(HitResults, MeshComp);
}

TArray<FHitResult> UGAS_MeleeAttack::PerformSphereTrace(USkeletalMeshComponent* MeshComp) const
{
	TArray<FHitResult> OutHits;
	//get socket name and location that where collision to start and end
	const FTransform SocketTransform = MeshComp->GetSocketTransform(SocketName);
	const FVector Start = SocketTransform.GetLocation();
	const FVector ExtendedSocketDirection = UKismetMathLibrary::GetForwardVector(
		SocketTransform.GetRotation().Rotator()) * SocketExtensionOffset;
	const FVector End = Start - ExtendedSocketDirection;
	//multi sphere Trace by Channel

	UWorld* WorldFromContextObject = GEngine->GetWorldFromContextObject(MeshComp, EGetWorldErrorMode::LogAndReturnNull);
	if (!IsValid(WorldFromContextObject))return {};
	//only need to ignore multi actors
	// TArray<AActor*> ActorsToIgnore;
	// ActorsToIgnore.Add(MeshComp->GetOwner());
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(MeshComp->GetOwner());
	FCollisionResponseParams ResponseParams;
	ResponseParams.CollisionResponse.SetAllChannels(ECR_Ignore);
	ResponseParams.CollisionResponse.SetResponse(ECC_Pawn, ECR_Block);
	bool const bHit = WorldFromContextObject->SweepMultiByChannel(OutHits,
	                                                              Start, End,
	                                                              FQuat::Identity, ECC_Visibility,
	                                                              FCollisionShape::MakeSphere(SphereTraceRadius),
	                                                              Params, ResponseParams);
	if (bDrawDebugs)
	{
		DrawDebugSphereTraceMulti(WorldFromContextObject, Start, End, SphereTraceRadius, EDrawDebugTrace::ForDuration,
		                          bHit, OutHits, FColor::Green, FColor::Red,
		                          5.f);
	}
	return OutHits;
}

void UGAS_MeleeAttack::SendEventsToActors(TArray<FHitResult> HitResults, USkeletalMeshComponent* MeshComp) const
{
	for (auto& HitResult : HitResults)
	{
		//first, get effect context

		UAbilitySystemComponent* AbilitySystemComponent = Cast<AGAS_EnemyCharacter>(MeshComp->GetOwner())->
			GetAbilitySystemComponent();
		if (!IsValid(AbilitySystemComponent))return;
		FGameplayEffectContextHandle GameplayEffectContextHandle = AbilitySystemComponent->MakeEffectContext();

		GameplayEffectContextHandle.AddHitResult(HitResult);

		auto PlayerCharacter = Cast<AGAS_PlayerCharacter>(HitResult.GetActor());
		if (!IsValid(PlayerCharacter))continue;
		if (!PlayerCharacter->IsAlive())continue;

		FGameplayEventData PayloadData;
		PayloadData.Target = PlayerCharacter;
		PayloadData.ContextHandle = GameplayEffectContextHandle;
		PayloadData.Instigator = MeshComp->GetOwner();

		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(MeshComp->GetOwner(),
		                                                         GASTags::Events::Enemy::MeleeTraceHit, PayloadData);
		
	}
}
