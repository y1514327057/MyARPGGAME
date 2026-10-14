// YtsCreate


#include "Task/GAS_AttributeChangeTask.h"

#include "AbilitySystemComponent.h"
#include "Abilities/Async/AbilityAsync_WaitAttributeChanged.h"

UGAS_AttributeChangeTask* UGAS_AttributeChangeTask::ListenForAttributeChange(
	UAbilitySystemComponent* AbilitySystemComponent, FGameplayAttribute Attribute)
{
	UGAS_AttributeChangeTask* WaitForAttributeChangeTask = NewObject<UGAS_AttributeChangeTask>();
	WaitForAttributeChangeTask->ASC = AbilitySystemComponent;
	WaitForAttributeChangeTask->AttributeToListenFor = Attribute;
	if (!IsValid(AbilitySystemComponent))
	{
		WaitForAttributeChangeTask->RemoveFromRoot();
		return nullptr;
	}
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(Attribute).AddUObject(
		WaitForAttributeChangeTask, &UGAS_AttributeChangeTask::AttributeChanged);
	return WaitForAttributeChangeTask;
}

void UGAS_AttributeChangeTask::EndTask()
{
	if (ASC.IsValid())
	{
		ASC->GetGameplayAttributeValueChangeDelegate(AttributeToListenFor).RemoveAll(this);
	}
	SetReadyToDestroy();
	MarkAsGarbage();
}

void UGAS_AttributeChangeTask::AttributeChanged(const FOnAttributeChangeData& Data)
{
	OnAttributeChanged.Broadcast(Data.Attribute,Data.NewValue,Data.OldValue);
}
 