#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Vehicles/GalsenVehiclePawn.h"
#include "DakarTrafficManager.generated.h"

class USplineComponent;
class ADakarCityGeoJsonActor;

USTRUCT(BlueprintType)
struct FDakarTrafficAgent
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<AActor> VehicleActor = nullptr;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USplineComponent> CurrentSpline = nullptr;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	EGalsenVehicleType Type = EGalsenVehicleType::Taxi;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float DistanceAlongSpline = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float SpeedCmPerSec = 950.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bForward = true;
};

/**
 * Gestionnaire de trafic dense dakarois (Full iOS 60 FPS) :
 * - Suit les splines OSM réelles de Dakar (ADakarCityGeoJsonActor)
 * - Mélange authentique : Taxis, Cars Rapides, Ndiaga, Bus Tata, SunuBRT, Tiak-Tiak, Charrettes, Police
 * - Recyclage dynamique autour du joueur (type GTA) + appel taxi instantané
 */
UCLASS()
class GALSENLIFE_API ADakarTrafficManager : public AActor
{
	GENERATED_BODY()

public:
	ADakarTrafficManager();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dakar|Traffic")
	int32 MaxActiveVehicles = 48;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dakar|Traffic")
	float RecycleRadiusCm = 19000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dakar|Traffic")
	float RightLaneOffsetCm = 165.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dakar|Traffic")
	TMap<EGalsenVehicleType, TSubclassOf<AActor>> VehicleClassMap;

	UFUNCTION(BlueprintCallable, Category = "Dakar|Traffic")
	void RefreshRoadSplines();

	UFUNCTION(BlueprintCallable, Category = "Dakar|Traffic")
	AActor* DispatchTaxiToPlayer();

protected:
	void SpawnInitialTraffic();
	void RecycleAgentNearPlayer(FDakarTrafficAgent& Agent, const FVector& PlayerPos);
	EGalsenVehicleType PickWeightedDakarVehicleType(int32 Index) const;
	float GetCruiseSpeedForType(EGalsenVehicleType Type) const;

	UPROPERTY()
	TArray<TObjectPtr<USplineComponent>> RoadSplines;

	UPROPERTY()
	TArray<FDakarTrafficAgent> ActiveAgents;
};
