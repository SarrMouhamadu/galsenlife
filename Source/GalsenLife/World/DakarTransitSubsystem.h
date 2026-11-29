#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Vehicles/GalsenVehiclePawn.h"
#include "DakarTransitSubsystem.generated.h"

/**
 * Gère les trajets en transport en commun (Car Rapide, Ndiaga, Bus Tata, SunuBRT, TER, Taxi)
 * et les discussions interactives en Wolof/Français avec les passagers et l'apprenti.
 */
UCLASS()
class GALSENLIFE_API UDakarTransitSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Galsen|Transit")
	bool BoardTransitVehicle(EGalsenVehicleType VehicleType, int32 FareFCFA);

	UFUNCTION(BlueprintCallable, Category = "Galsen|Transit")
	void ExitTransitVehicle();

	UFUNCTION(BlueprintCallable, Category = "Galsen|Transit")
	FString GetPassengerChatReply(int32 TopicIndex) const;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Galsen|Transit")
	bool bIsRidingTransit = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Galsen|Transit")
	EGalsenVehicleType CurrentTransitType = EGalsenVehicleType::CarRapide;
};
