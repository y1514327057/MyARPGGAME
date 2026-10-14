// YtsCreate


#include "UI/GAS_WidgetComponent.h"

#include "AbilitiySystem/GAS_AbilitySystemComponent.h"
#include "AbilitiySystem/GAS_AttributeSet.h"
#include "Blueprint/WidgetTree.h"
#include "Characters/GAS_BaseCharacter.h"
#include "UI/GAS_AttributeWidget.h"


void UGAS_WidgetComponent::BeginPlay()
{
	Super::BeginPlay();


	//必须等待所有的内容准备完成后 才能进行UI的操作 需要进行委托声明 进行传播
	InitAbilitySystemData();
	//3无效的话就去绑定第一个委托
	if (!IsASCInitialized())
	{
		//如果没又准备好，调用一个回调函数，等完成后通知、
		//参数 谁要接受通知，收到通知后调用什么函数
		CrashCharacter->OnAscInitialized.AddDynamic(this, &ThisClass::OnASCInitialized);
		return;
	}
	//3.1有效就去绑定第二个委托
	InitializeAttributeDelegete();
}

//1获取所有的属性 Character,ASC,AS
void UGAS_WidgetComponent::InitAbilitySystemData()
{
	CrashCharacter = Cast<AGAS_BaseCharacter>(GetOwner());
	AttributeSet = Cast<UGAS_AttributeSet>(CrashCharacter->GetAttributeSet());
	AbilitySystemComponent = Cast<UGAS_AbilitySystemComponent>(CrashCharacter->GetAbilitySystemComponent());
}

//2判断是否有效都
bool UGAS_WidgetComponent::IsASCInitialized() const
{
	return AbilitySystemComponent.IsValid() && AttributeSet.IsValid();
}

//4检查 是否GE被初始化
void UGAS_WidgetComponent::InitializeAttributeDelegete()
{
	if (!AttributeSet->bAttributesInitialized)
	{
		//无效就去绑定第二个委托 等待广播
		AttributeSet->OnAttributesInitialized.AddDynamic(this, &ThisClass::BindToAttributeChanges);
	}
	else
	{
		BindToAttributeChanges();
	}
}


//回调函数  第一个委托 等到收到广播后就会执行这个同时检测是否GE被初始化
void UGAS_WidgetComponent::OnASCInitialized(UAbilitySystemComponent* ASC, UAttributeSet* AS)
{
	AttributeSet = Cast<UGAS_AttributeSet>(AS);
	AbilitySystemComponent = Cast<UGAS_AbilitySystemComponent>(ASC);
	if (!IsASCInitialized())return;

	//检查 AttributeSet 中的 bAttributesInitialized 状态。
	InitializeAttributeDelegete();
}

void UGAS_WidgetComponent::BindToAttributeChanges()
{
	//收到广播后的值
	for (const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair : AttributeMap)
	{
		BindWidgetToAttributeChanges(GetUserWidgetObject(),Pair);
		GetUserWidgetObject()->WidgetTree->ForEachWidget([this,&Pair](UWidget* ChildWidget)
		{
			BindWidgetToAttributeChanges(ChildWidget,Pair);
		});
	}
}

//拆开减少代码臃肿量
void UGAS_WidgetComponent::BindWidgetToAttributeChanges(UWidget* WidgetObject,
                                                        const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair)
const
{
	/**Character
	│
	└── WidgetComponent
		   │
		   └── UserWidget
				  │
				  └── HealthBar / ManaBar / Text...
	**/
	UGAS_AttributeWidget* AttributeWidget = Cast<UGAS_AttributeWidget>(WidgetObject);
	if (!IsValid(AttributeWidget))return;
	if (!AttributeWidget->MatchesAttributes(Pair))return;
	//传入值
	AttributeWidget->OnAttributeChange(Pair, AttributeSet.Get());
	
	//回调委托函数
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(Pair.Key).AddLambda(
		[this,AttributeWidget,&Pair](const FOnAttributeChangeData& AttributeChangeData)
		{
			AttributeWidget->OnAttributeChange(Pair, AttributeSet.Get());
		});
}
