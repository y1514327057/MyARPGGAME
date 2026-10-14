// YtsCreate

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "GAS_AttributeChangeTask.generated.h"

/**
 * 
 */

struct FOnAttributeChangeData;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnAttributeChanged, FGameplayAttribute, Attribute, float, NewValue,
                                               float, OldValue);

//创建 蓝图中可以监听的异步执行节点
UCLASS(BlueprintType,meta=(ExposedAsyncProxy=AsyncTask))
class GASCOURSE_API UGAS_AttributeChangeTask : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable)
	FOnAttributeChanged OnAttributeChanged;

	//用来创建和配置负责监听属性变化的任务
	UFUNCTION(BlueprintCallable, meta=(BlueprintInternalUseOnly="true"))
	static UGAS_AttributeChangeTask* ListenForAttributeChange(UAbilitySystemComponent* AbilitySystemComponent,
	                                                          FGameplayAttribute Attribute);

	UFUNCTION(BlueprintCallable)
	void EndTask();

	void AttributeChanged(const FOnAttributeChangeData&Data);
	
	TWeakObjectPtr<UAbilitySystemComponent> ASC;
	FGameplayAttribute AttributeToListenFor;
};
