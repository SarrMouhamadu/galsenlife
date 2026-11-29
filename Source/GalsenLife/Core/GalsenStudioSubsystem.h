#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GalsenStudioSubsystem.generated.h"

USTRUCT(BlueprintType)
struct FGalsenOutfitSelection
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Studio")
	FString TopColorId = TEXT("bazin_or");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Studio")
	FString BottomColorId = TEXT("bazin_or");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Studio")
	FString HatId = TEXT("kufi_bazin");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Studio")
	FString HairStyleId = TEXT("court");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Studio")
	FString HairColorId = TEXT("noir");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Studio")
	FString SkinToneId = TEXT("teint_ebene");

	FString ToCode() const
	{
		return FString::Printf(TEXT("%s,%s,%s,%s,%s,%s"), *TopColorId, *BottomColorId, *HatId, *HairStyleId, *HairColorId, *SkinToneId);
	}
};

/**
 * Studio 3D de personnalisation persistant :
 * - Tissus sénégalais (bazin_or, bazin_bleu, bazin_blanc, wax_soleil, terracotta, emeraude, violet_royal)
 * - Couvre-chefs (kufi_bazin, kufi_noir, kufi_bleu, casquette_blanche, casquette_or, chapeau_peul)
 * - Sauvegarde locale automatique sur disque (persiste avant et pendant la partie)
 */
UCLASS()
class GALSENLIFE_API UGalsenStudioSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Galsen|Studio")
	FGalsenOutfitSelection CurrentSelection;

	UFUNCTION(BlueprintPure, Category = "Galsen|Studio")
	TArray<FString> GetAvailableFabricIds() const;

	UFUNCTION(BlueprintPure, Category = "Galsen|Studio")
	TArray<FString> GetAvailableHatIds() const;

	UFUNCTION(BlueprintPure, Category = "Galsen|Studio")
	FLinearColor GetColorForFabricId(const FString& FabricId) const;

	UFUNCTION(BlueprintCallable, Category = "Galsen|Studio")
	void SaveOutfitSelection(const FGalsenOutfitSelection& NewSelection);

	UFUNCTION(BlueprintCallable, Category = "Galsen|Studio")
	bool LoadOutfitSelection();

protected:
	FString GetOutfitFilePath() const;
};
