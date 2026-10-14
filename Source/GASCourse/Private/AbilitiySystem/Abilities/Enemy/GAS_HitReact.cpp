// YtsCreate


#include "AbilitiySystem/Abilities/Enemy/GAS_HitReact.h"

void UGAS_HitReact::CacheHitDirectionVectors(AActor* Instigator)
{
	AvatarForward = GetAvatarActorFromActorInfo()->GetActorForwardVector();
	const FVector ActorLocation = GetAvatarActorFromActorInfo()->GetActorLocation();
	const FVector InstigatorLocation = Instigator->GetActorLocation();

	ToInstigator = InstigatorLocation - ActorLocation;
	ToInstigator.Normalize();
}
