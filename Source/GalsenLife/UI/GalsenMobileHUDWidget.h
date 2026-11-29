#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GalsenMobileHUDWidget.generated.h"

class UGalsenGameInstance;

/**
 * Widget HUD tactile Full iOS (compatible encoche & barre Home Safe Area via UMG).
 * Expose les données joueur (FCFA, Santé, Énergie, Faim, Étoiles Police, Notifications)
 * et les actions rapides (Appel Taxi, Discussion Passagers, Studio 3D).
 */
UCLASS()
class GALSENLIFE_API UGalsenMobileHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category = "Galsen|HUD")
	FText GetFormattedMoneyFCFA() const;

	UFUNCTION(BlueprintPure, Category = "Galsen|HUD")
	float GetHealthNormalized() const;

	UFUNCTION(BlueprintPure, Category = "Galsen|HUD")
	float GetEnergyNormalized() const;

	UFUNCTION(BlueprintPure, Category = "Galsen|HUD")
	int32 GetWantedStars() const;

	UFUNCTION(BlueprintCallable, Category = "Galsen|HUD")
	void RequestTaxiToPlayer();

	UFUNCTION(BlueprintCallable, Category = "Galsen|HUD")
	void TriggerPassengerChat(int32 TopicIndex);

protected:
	UGalsenGameInstance* GetGalsenGI() const;
};
