#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GalsenJobsSubsystem.generated.h"

UENUM(BlueprintType)
enum class EGalsenJobType : uint8
{
	None,
	Taximan,
	LivreurTiakTiak,
	VendeurCafeTouba,
	KiosqueWave,
	PoliceDakar,
	SAMU,
	LutteurLamb
};

USTRUCT(BlueprintType)
struct FGalsenActiveMission
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	EGalsenJobType Job = EGalsenJobType::None;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FString Title;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	int32 RewardFCFA = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bInProgress = false;
};

/**
 * Système de métiers et missions économiques en FCFA pour Dakar V2.
 */
UCLASS()
class GALSENLIFE_API UGalsenJobsSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Galsen|Jobs")
	EGalsenJobType CurrentJob = EGalsenJobType::None;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Galsen|Jobs")
	FGalsenActiveMission ActiveMission;

	UFUNCTION(BlueprintCallable, Category = "Galsen|Jobs")
	void StartJob(EGalsenJobType NewJob);

	UFUNCTION(BlueprintCallable, Category = "Galsen|Jobs")
	void CompleteActiveMission();

	UFUNCTION(BlueprintCallable, Category = "Galsen|Jobs")
	void QuitJob();
};
