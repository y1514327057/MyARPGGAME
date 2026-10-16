// YtsCreate


#include "AbilitiySystem/Abilities/AbilityTask/WaitGameplayEvent.h"

UWaitGameplayEvent* UWaitGameplayEvent::WaitGameplayEventToActorProxy(AActor* TargetActor, FGameplayTag EventTag,
                                                                      bool OnlyTriggerOnce, bool OnlyMatchExact)
{
	UWaitGameplayEvent* MyObj = NewObject<UWaitGameplayEvent>();
	MyObj->SetAbilityActor(TargetActor);
	MyObj->Tag = EventTag;
	MyObj->OnlyTriggerOnce = OnlyTriggerOnce;
	MyObj->OnlyMatchExact = OnlyMatchExact;
	return MyObj;
}

void UWaitGameplayEvent::StartActivation()
{
	Activate();
}
