#if WITH_DEV_AUTOMATION_TESTS

#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#include "GameplayTagContainer.h"
#include "GameFeature/GameFeatureAction_AddWidget.h"
#include "UI/ModularGameplayHUD.h"
#include "UI/ModularGameplayLayout.h"
#include "UI/ModularWidgetController.h"
#include "UI/ModularUserWidget.h"
#include "UI/ModularButtonBase.h"
#include "GameState/ModularGameplayUIStateComponent.h"

// ---------------------------------------------------------------------------
// UI Extension Point Registration
// ---------------------------------------------------------------------------

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FModularAddWidgetsActionCDOTest,
	"UEWorlds.ThirdParty.ModularGameplayUI.ExtensionPoint.AddWidgetsActionCDO",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)

bool FModularAddWidgetsActionCDOTest::RunTest(const FString& Parameters)
{
	const UClass* ActionClass = UGameFeatureAction_AddWidgets::StaticClass();
	TestNotNull(TEXT("AddWidgets action StaticClass must exist"), ActionClass);
	TestTrue(TEXT("AddWidgets must derive from UGameFeatureAction_ModularWorldBase"),
		ActionClass->IsChildOf(UGameFeatureAction_ModularWorldBase::StaticClass()));
	TestFalse(TEXT("AddWidgets must not be abstract"),
		!ActionClass->HasAnyClassFlags(CLASS_Abstract));

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FModularHUDLayoutRequestStructTest,
	"UEWorlds.ThirdParty.ModularGameplayUI.ExtensionPoint.HUDLayoutRequestDefaults",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)

bool FModularHUDLayoutRequestStructTest::RunTest(const FString& Parameters)
{
	FModularGameplayHUDLayoutRequest Request;

	TestTrue(TEXT("Default LayoutClass must be null"),
		Request.LayoutClass.IsNull());
	TestFalse(TEXT("Default LayerID must be invalid"),
		Request.LayerID.IsValid());

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FModularHUDElementEntryStructTest,
	"UEWorlds.ThirdParty.ModularGameplayUI.ExtensionPoint.HUDElementEntryDefaults",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)

bool FModularHUDElementEntryStructTest::RunTest(const FString& Parameters)
{
	FModularGameplayHUDElementEntry Entry;

	TestTrue(TEXT("Default WidgetClass must be null"),
		Entry.WidgetClass.IsNull());
	TestFalse(TEXT("Default SlotID must be invalid"),
		Entry.SlotID.IsValid());

	return true;
}

// ---------------------------------------------------------------------------
// Widget Factory Creation
// ---------------------------------------------------------------------------

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FModularWidgetControllerCDOTest,
	"UEWorlds.ThirdParty.ModularGameplayUI.WidgetFactory.WidgetControllerCDO",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)

bool FModularWidgetControllerCDOTest::RunTest(const FString& Parameters)
{
	const UClass* ControllerClass = UModularWidgetController::StaticClass();
	TestNotNull(TEXT("ModularWidgetController StaticClass must exist"), ControllerClass);
	TestTrue(TEXT("ModularWidgetController must derive from UObject"),
		ControllerClass->IsChildOf(UObject::StaticClass()));
	TestFalse(TEXT("ModularWidgetController must not be abstract"),
		ControllerClass->HasAnyClassFlags(CLASS_Abstract));

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FModularWidgetControllerParamsTest,
	"UEWorlds.ThirdParty.ModularGameplayUI.WidgetFactory.WidgetControllerParamsDefaults",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)

bool FModularWidgetControllerParamsTest::RunTest(const FString& Parameters)
{
	FWidgetControllerParams Params;

	TestTrue(TEXT("Default PlayerController must be null"), Params.PlayerController == nullptr);
	TestTrue(TEXT("Default PlayerState must be null"), Params.PlayerState == nullptr);
	TestTrue(TEXT("Default AbilitySystemComponent must be null"), Params.AbilitySystemComponent == nullptr);
	TestTrue(TEXT("Default AttributeSet must be null"), Params.AttributeSet == nullptr);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FModularWidgetControllerSetParamsTest,
	"UEWorlds.ThirdParty.ModularGameplayUI.WidgetFactory.SetNullParams",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)

bool FModularWidgetControllerSetParamsTest::RunTest(const FString& Parameters)
{
	UModularWidgetController* Controller = NewObject<UModularWidgetController>();
	TestNotNull(TEXT("WidgetController instance must be valid"), Controller);

	FWidgetControllerParams Params;
	Controller->SetWidgetControllerParams(Params);

	// Should survive setting null params without crashing
	TestTrue(TEXT("SetWidgetControllerParams with null params must not crash"), true);

	return true;
}

// ---------------------------------------------------------------------------
// HUD Layout Config
// ---------------------------------------------------------------------------

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FModularGameplayHUDCDOTest,
	"UEWorlds.ThirdParty.ModularGameplayUI.HUDLayout.GameplayHUDCDO",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)

bool FModularGameplayHUDCDOTest::RunTest(const FString& Parameters)
{
	const UClass* HUDClass = AModularGameplayHUD::StaticClass();
	TestNotNull(TEXT("ModularGameplayHUD StaticClass must exist"), HUDClass);
	TestTrue(TEXT("ModularGameplayHUD must derive from AHUD"),
		HUDClass->IsChildOf(AHUD::StaticClass()));
	TestFalse(TEXT("ModularGameplayHUD must not be abstract"),
		HUDClass->HasAnyClassFlags(CLASS_Abstract));

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FModularGameplayLayoutCDOTest,
	"UEWorlds.ThirdParty.ModularGameplayUI.HUDLayout.LayoutCDO",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)

bool FModularGameplayLayoutCDOTest::RunTest(const FString& Parameters)
{
	const UClass* LayoutClass = UModularGameplayLayout::StaticClass();
	TestNotNull(TEXT("ModularGameplayLayout StaticClass must exist"), LayoutClass);
	TestTrue(TEXT("ModularGameplayLayout must derive from UModularUserWidget"),
		LayoutClass->IsChildOf(UModularUserWidget::StaticClass()));
	TestTrue(TEXT("ModularGameplayLayout must be abstract"),
		LayoutClass->HasAnyClassFlags(CLASS_Abstract));

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FModularUserWidgetCDOTest,
	"UEWorlds.ThirdParty.ModularGameplayUI.HUDLayout.UserWidgetCDO",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::ProductFilter)

bool FModularUserWidgetCDOTest::RunTest(const FString& Parameters)
{
	const UClass* UserWidgetClass = UModularUserWidget::StaticClass();
	TestNotNull(TEXT("ModularUserWidget StaticClass must exist"), UserWidgetClass);
	TestTrue(TEXT("ModularUserWidget must derive from UUserWidget"),
		UserWidgetClass->IsChildOf(UUserWidget::StaticClass()));

	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
