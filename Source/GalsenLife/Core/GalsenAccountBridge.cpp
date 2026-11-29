#include "Core/GalsenAccountBridge.h"
#include "Core/GalsenGameInstance.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"

bool UGalsenAccountBridge::ImportLegacySaveJson(const FString& JsonString, UGalsenGameInstance* TargetInstance)
{
	if (!TargetInstance || JsonString.IsEmpty())
	{
		return false;
	}

	TSharedPtr<FJsonObject> RootObj;
	const TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString);
	if (!FJsonSerializer::Deserialize(Reader, RootObj) || !RootObj.IsValid())
	{
		return false;
	}

	int32 Money = TargetInstance->MoneyFCFA;
	if (RootObj->TryGetNumberField(TEXT("money"), Money))
	{
		TargetInstance->MoneyFCFA = Money;
	}

	double Val = 100.0;
	if (RootObj->TryGetNumberField(TEXT("health"), Val)) TargetInstance->Health = static_cast<float>(Val);
	if (RootObj->TryGetNumberField(TEXT("energy"), Val)) TargetInstance->Energy = static_cast<float>(Val);
	if (RootObj->TryGetNumberField(TEXT("hunger"), Val)) TargetInstance->Hunger = static_cast<float>(Val);

	int32 Stars = 0;
	if (RootObj->TryGetNumberField(TEXT("wanted"), Stars)) TargetInstance->WantedStars = Stars;

	FString Outfit;
	if (RootObj->TryGetStringField(TEXT("tenue"), Outfit) && !Outfit.IsEmpty())
	{
		TargetInstance->CurrentOutfitCode = Outfit;
	}

	FString Home;
	if (RootObj->TryGetStringField(TEXT("starter_home"), Home) && !Home.IsEmpty())
	{
		TargetInstance->StarterHomeId = Home;
	}

	return true;
}

FString UGalsenAccountBridge::ExportLegacySaveJson(const UGalsenGameInstance* SourceInstance)
{
	if (!SourceInstance)
	{
		return TEXT("{}");
	}

	const TSharedRef<FJsonObject> RootObj = MakeShared<FJsonObject>();
	RootObj->SetNumberField(TEXT("money"), SourceInstance->MoneyFCFA);
	RootObj->SetNumberField(TEXT("health"), SourceInstance->Health);
	RootObj->SetNumberField(TEXT("energy"), SourceInstance->Energy);
	RootObj->SetNumberField(TEXT("hunger"), SourceInstance->Hunger);
	RootObj->SetNumberField(TEXT("wanted"), SourceInstance->WantedStars);
	RootObj->SetStringField(TEXT("tenue"), SourceInstance->CurrentOutfitCode);
	RootObj->SetStringField(TEXT("starter_home"), SourceInstance->StarterHomeId);

	FString OutStr;
	const TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&OutStr);
	FJsonSerializer::Serialize(RootObj, Writer);
	return OutStr;
}
