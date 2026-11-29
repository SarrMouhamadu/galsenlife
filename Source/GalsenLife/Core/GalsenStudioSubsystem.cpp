#include "Core/GalsenStudioSubsystem.h"
#include "Core/GalsenGameInstance.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"

void UGalsenStudioSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	LoadOutfitSelection();
}

FString UGalsenStudioSubsystem::GetOutfitFilePath() const
{
	return FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("GalsenOutfit.txt"));
}

TArray<FString> UGalsenStudioSubsystem::GetAvailableFabricIds() const
{
	return {
		TEXT("bazin_or"), TEXT("bazin_bleu"), TEXT("bazin_blanc"),
		TEXT("wax_soleil"), TEXT("terracotta"), TEXT("emeraude"),
		TEXT("violet_royal"), TEXT("noir_urbain"), TEXT("rouge_lions")
	};
}

TArray<FString> UGalsenStudioSubsystem::GetAvailableHatIds() const
{
	return {
		TEXT("aucun"), TEXT("kufi_bazin"), TEXT("kufi_noir"), TEXT("kufi_bleu"),
		TEXT("casquette_blanche"), TEXT("casquette_or"), TEXT("chapeau_peul")
	};
}

FLinearColor UGalsenStudioSubsystem::GetColorForFabricId(const FString& FabricId) const
{
	if (FabricId == TEXT("bazin_or"))     return FLinearColor::FromSRGBColor(FColor::FromHex(TEXT("D4AF37")));
	if (FabricId == TEXT("bazin_bleu"))   return FLinearColor::FromSRGBColor(FColor::FromHex(TEXT("1E40AF")));
	if (FabricId == TEXT("bazin_blanc"))  return FLinearColor::FromSRGBColor(FColor::FromHex(TEXT("F8FAFC")));
	if (FabricId == TEXT("wax_soleil"))   return FLinearColor::FromSRGBColor(FColor::FromHex(TEXT("F59E0B")));
	if (FabricId == TEXT("terracotta"))   return FLinearColor::FromSRGBColor(FColor::FromHex(TEXT("C2410C")));
	if (FabricId == TEXT("emeraude"))     return FLinearColor::FromSRGBColor(FColor::FromHex(TEXT("059669")));
	if (FabricId == TEXT("violet_royal")) return FLinearColor::FromSRGBColor(FColor::FromHex(TEXT("6D28D9")));
	if (FabricId == TEXT("rouge_lions"))  return FLinearColor::FromSRGBColor(FColor::FromHex(TEXT("DC2626")));
	return FLinearColor::FromSRGBColor(FColor::FromHex(TEXT("18181B")));
}

void UGalsenStudioSubsystem::SaveOutfitSelection(const FGalsenOutfitSelection& NewSelection)
{
	CurrentSelection = NewSelection;
	const FString Code = CurrentSelection.ToCode();
	FFileHelper::SaveStringToFile(Code, *GetOutfitFilePath());
	if (UGalsenGameInstance* GI = Cast<UGalsenGameInstance>(GetGameInstance()))
	{
		GI->CurrentOutfitCode = Code;
	}
}

bool UGalsenStudioSubsystem::LoadOutfitSelection()
{
	FString SavedCode;
	if (!FFileHelper::LoadFileToString(SavedCode, *GetOutfitFilePath()))
	{
		return false;
	}
	SavedCode.TrimStartAndEndInline();
	TArray<FString> Parts;
	SavedCode.ParseIntoArray(Parts, TEXT(","), false);
	if (Parts.Num() >= 6)
	{
		CurrentSelection.TopColorId = Parts[0];
		CurrentSelection.BottomColorId = Parts[1];
		CurrentSelection.HatId = Parts[2];
		CurrentSelection.HairStyleId = Parts[3];
		CurrentSelection.HairColorId = Parts[4];
		CurrentSelection.SkinToneId = Parts[5];
		if (UGalsenGameInstance* GI = Cast<UGalsenGameInstance>(GetGameInstance()))
		{
			GI->CurrentOutfitCode = SavedCode;
		}
		return true;
	}
	return false;
}
