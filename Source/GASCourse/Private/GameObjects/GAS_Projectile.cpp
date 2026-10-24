// YtsCreate


#include "GameObjects/GAS_Projectile.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "Characters/GAS_PlayerCharacter.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "AbilitySystemComponent.h"
#include "GameplayTags/GASTags.h"
#include "Utils/GAS_BlueprintLibrary.h"

// Sets default values
AGAS_Projectile::AGAS_Projectile()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	//配置组件
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>("ProjectileMovementComponent");

	bReplicates = true;
}

void AGAS_Projectile::NotifyActorBeginOverlap(AActor* OtherActor)
{
	Super::NotifyActorBeginOverlap(OtherActor);


	AGAS_PlayerCharacter* PlayerCharacter = Cast<AGAS_PlayerCharacter>(OtherActor);
	if (!IsValid(PlayerCharacter) || !PlayerCharacter->IsAlive())return;
	UAbilitySystemComponent* AbilitySystemComponent = PlayerCharacter->GetAbilitySystemComponent();
	if (!IsValid(AbilitySystemComponent) || !HasAuthority())return;

	FGameplayEventData Payload;
	Payload.Instigator = GetOwner();
	Payload.Target = PlayerCharacter;
	UGAS_BlueprintLibrary::SendDamageEventToPlayer(PlayerCharacter, DamageEffect, Payload,
	                                               GASTags::SetByCaller::Projectile, Damage, GASTags::NoneTag);
	//Apply GameEffect
	// FGameplayEffectContextHandle GameplayEffectContextHandle = AbilitySystemComponent->MakeEffectContext();
	// FGameplayEffectSpecHandle GameplayEffectSpecHandle = AbilitySystemComponent->MakeOutgoingSpec(
	// 	DamageEffect, 1.f, GameplayEffectContextHandle);
	//
	// //Before apply the effect first to assign tag for spechandle
	// UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(GameplayEffectSpecHandle,GASTags::SetByCaller::Projectile,Damage);
	//
	// //Shared Ptr need to get origin ptr of spec && use * to dereference
	// AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*GameplayEffectSpecHandle.Data.Get());

	SpawnImpactEffect();
	Destroy();
}
