#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "DakarStreetEventsSubsystem.generated.h"

UENUM(BlueprintType)
enum class EDakarStreetEventType : uint8
{
	PickpocketTheft,
	FakhmanMugging,
	PoliceNpcChase,
	TiakTiakExpressDelivery
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnDakarStreetEvent, EDakarStreetEventType, EventType, FVector, EventLocation, const FString&, Description);

/**
 * Sous-système d'événements dynamiques dans les rues de Dakar :
 * - Vols à la tire (+1 000 FCFA à l'interception)
 * - Agressions de quartier & poursuites policières PNJ
 * - Livraisons express Tiak-Tiak (+1 500 FCFA)
 */
UCLASS()
class GALSENLIFE_API UDakarStreetEventsSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override { RETURN_QUICK_DECLARE_CYCLE_STAT(UDakarStreetEventsSubsystem, STATGROUP_Tickables); }

	UPROPERTY(BlueprintAssignable, Category = "Dakar|Events")
	FOnDakarStreetEvent OnStreetEventTriggered;

	UFUNCTION(BlueprintCallable, Category = "Dakar|Events")
	void TriggerRandomStreetEvent();

	UFUNCTION(BlueprintCallable, Category = "Dakar|Events")
	void RewardThiefCaptured();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dakar|Events")
	float MinIntervalSeconds = 45.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dakar|Events")
	float MaxIntervalSeconds = 85.0f;

protected:
	float TimeUntilNextEvent = 35.0f;
};
