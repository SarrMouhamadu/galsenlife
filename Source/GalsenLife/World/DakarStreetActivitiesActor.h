#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DakarStreetActivitiesActor.generated.h"

UENUM(BlueprintType)
enum class EDakarActivityType : uint8
{
	FootballRue,
	Streetball,
	Skateboarding,
	LutteMbappat
};

USTRUCT(BlueprintType)
struct FDakarActivitySpot
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EDakarActivityType ActivityType = EDakarActivityType::FootballRue;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector Location = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bDynamicFollowPlayer = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bIsActive = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<AActor> SpawnedGroupActor = nullptr;
};

/**
 * Gère les activités vivantes de la jeunesse dakaroise dans les rues :
 * - Football de rue (Navétanes), Streetball (Basket), Skateboarding, Lutte sénégalaise (Mbappat)
 * - Activation par distance (< 95 m) + recyclage dynamique autour du joueur (0 coût CPU hors portée)
 */
UCLASS()
class GALSENLIFE_API ADakarStreetActivitiesActor : public AActor
{
	GENERATED_BODY()

public:
	ADakarStreetActivitiesActor();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dakar|Activities")
	float ActiveRadiusCm = 9500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dakar|Activities")
	float DynamicRecycleRadiusCm = 12500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dakar|Activities")
	TMap<EDakarActivityType, TSubclassOf<AActor>> ActivityGroupClasses;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dakar|Activities")
	TArray<FDakarActivitySpot> Spots;

protected:
	void EnsureDefaultDynamicSpots();
};
