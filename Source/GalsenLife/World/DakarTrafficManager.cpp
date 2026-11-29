#include "World/DakarTrafficManager.h"
#include "World/DakarCityGeoJsonActor.h"
#include "Components/SplineComponent.h"
#include "Kismet/GameplayStatics.h"

ADakarTrafficManager::ADakarTrafficManager()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickInterval = 0.033f; // 30 Hz IA fluide & économe sur iPhone
}

void ADakarTrafficManager::BeginPlay()
{
	Super::BeginPlay();
	RefreshRoadSplines();
	SpawnInitialTraffic();
}

void ADakarTrafficManager::RefreshRoadSplines()
{
	RoadSplines.Empty();
	TArray<AActor*> CityActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ADakarCityGeoJsonActor::StaticClass(), CityActors);
	for (AActor* CityActor : CityActors)
	{
		TArray<USplineComponent*> Splines;
		CityActor->GetComponents<USplineComponent>(Splines);
		for (USplineComponent* Spline : Splines)
		{
			if (Spline && Spline->GetSplineLength() > 2500.0f)
			{
				RoadSplines.Add(Spline);
			}
		}
	}
	UE_LOG(LogTemp, Log, TEXT("[DakarTraffic] %d routes chargées pour le trafic dakarois."), RoadSplines.Num());
}

EGalsenVehicleType ADakarTrafficManager::PickWeightedDakarVehicleType(int32 Index) const
{
	static const EGalsenVehicleType Pool[] = {
		EGalsenVehicleType::Taxi,
		EGalsenVehicleType::MotoTiakTiak,
		EGalsenVehicleType::CarRapide,
		EGalsenVehicleType::BusTata,
		EGalsenVehicleType::Clando,
		EGalsenVehicleType::Charrette,
		EGalsenVehicleType::SunuBRT,
		EGalsenVehicleType::MotoJakarta,
		EGalsenVehicleType::NdiagaNdiaye,
		EGalsenVehicleType::SUV,
		EGalsenVehicleType::Taxi,
		EGalsenVehicleType::MotoTiakTiak,
		EGalsenVehicleType::Police,
		EGalsenVehicleType::CarRapide
	};
	return Pool[Index % UE_ARRAY_COUNT(Pool)];
}

float ADakarTrafficManager::GetCruiseSpeedForType(EGalsenVehicleType Type) const
{
	switch (Type)
	{
	case EGalsenVehicleType::Charrette:     return 380.0f;
	case EGalsenVehicleType::CarRapide:
	case EGalsenVehicleType::NdiagaNdiaye:  return 780.0f;
	case EGalsenVehicleType::BusTata:
	case EGalsenVehicleType::SunuBRT:       return 860.0f;
	case EGalsenVehicleType::MotoTiakTiak:
	case EGalsenVehicleType::MotoJakarta:   return 1220.0f;
	case EGalsenVehicleType::Police:        return 1150.0f;
	default:                                return 1020.0f;
	}
}

void ADakarTrafficManager::SpawnInitialTraffic()
{
	if (RoadSplines.IsEmpty() || VehicleClassMap.IsEmpty())
	{
		return;
	}

	const APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	const FVector PlayerPos = PlayerPawn ? PlayerPawn->GetActorLocation() : FVector::ZeroVector;

	for (int32 i = 0; i < MaxActiveVehicles; ++i)
	{
		const EGalsenVehicleType VType = PickWeightedDakarVehicleType(i);
		TSubclassOf<AActor>* ClassPtr = VehicleClassMap.Find(VType);
		if (!ClassPtr || !(*ClassPtr))
		{
			ClassPtr = VehicleClassMap.Find(EGalsenVehicleType::Taxi);
		}
		if (!ClassPtr || !(*ClassPtr))
		{
			continue;
		}

		FDakarTrafficAgent Agent;
		Agent.Type = VType;
		Agent.SpeedCmPerSec = GetCruiseSpeedForType(VType);
		Agent.bForward = (i % 2 == 0);
		Agent.CurrentSpline = RoadSplines[i % RoadSplines.Num()];
		Agent.DistanceAlongSpline = FMath::FRandRange(0.0f, Agent.CurrentSpline->GetSplineLength());

		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
		Agent.VehicleActor = GetWorld()->SpawnActor<AActor>(*ClassPtr, PlayerPos + FVector(0, 0, 120.0f), FRotator::ZeroRotator, Params);
		if (Agent.VehicleActor)
		{
			RecycleAgentNearPlayer(Agent, PlayerPos);
			ActiveAgents.Add(Agent);
		}
	}
}

void ADakarTrafficManager::RecycleAgentNearPlayer(FDakarTrafficAgent& Agent, const FVector& PlayerPos)
{
	if (RoadSplines.IsEmpty() || !IsValid(Agent.VehicleActor))
	{
		return;
	}

	USplineComponent* BestSpline = RoadSplines[FMath::RandRange(0, RoadSplines.Num() - 1)];
	float BestDistSq = TNumericLimits<float>::Max();
	for (int32 Try = 0; Try < 12; ++Try)
	{
		USplineComponent* Candidate = RoadSplines[FMath::RandRange(0, RoadSplines.Num() - 1)];
		const FVector Mid = Candidate->GetLocationAtDistanceAlongSpline(Candidate->GetSplineLength() * 0.5f, ESplineCoordinateSpace::World);
		const float DistSq = FVector::DistSquared2D(Mid, PlayerPos);
		if (DistSq > FMath::Square(3500.0f) && DistSq < BestDistSq)
		{
			BestDistSq = DistSq;
			BestSpline = Candidate;
		}
	}

	Agent.CurrentSpline = BestSpline;
	Agent.DistanceAlongSpline = FMath::FRandRange(0.0f, BestSpline->GetSplineLength());
}

void ADakarTrafficManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (ActiveAgents.IsEmpty())
	{
		return;
	}

	const APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	const FVector PlayerPos = PlayerPawn ? PlayerPawn->GetActorLocation() : FVector::ZeroVector;

	for (FDakarTrafficAgent& Agent : ActiveAgents)
	{
		if (!IsValid(Agent.VehicleActor) || !IsValid(Agent.CurrentSpline))
		{
			continue;
		}

		const float Len = Agent.CurrentSpline->GetSplineLength();
		Agent.DistanceAlongSpline += (Agent.bForward ? 1.0f : -1.0f) * Agent.SpeedCmPerSec * DeltaTime;
		if (Agent.DistanceAlongSpline > Len) Agent.DistanceAlongSpline = 0.0f;
		if (Agent.DistanceAlongSpline < 0.0f) Agent.DistanceAlongSpline = Len;

		FVector Pos = Agent.CurrentSpline->GetLocationAtDistanceAlongSpline(Agent.DistanceAlongSpline, ESplineCoordinateSpace::World);
		FVector Dir = Agent.CurrentSpline->GetDirectionAtDistanceAlongSpline(Agent.DistanceAlongSpline, ESplineCoordinateSpace::World);
		if (!Agent.bForward) Dir = -Dir;

		const FVector Right = FVector::CrossProduct(FVector::UpVector, Dir).GetSafeNormal();
		Pos += Right * RightLaneOffsetCm;

		if (FVector::Dist2D(Pos, PlayerPos) > RecycleRadiusCm)
		{
			RecycleAgentNearPlayer(Agent, PlayerPos);
			continue;
		}

		Agent.VehicleActor->SetActorLocationAndRotation(Pos, Dir.Rotation(), false, nullptr, ETeleportType::TeleportPhysics);
	}
}

AActor* ADakarTrafficManager::DispatchTaxiToPlayer()
{
	const APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	if (!PlayerPawn)
	{
		return nullptr;
	}

	const FVector SpawnLoc = PlayerPawn->GetActorLocation() + PlayerPawn->GetActorForwardVector() * 550.0f + FVector(0, 0, 40.0f);
	const FRotator SpawnRot = PlayerPawn->GetActorRotation();
	if (TSubclassOf<AActor>* TaxiClass = VehicleClassMap.Find(EGalsenVehicleType::Taxi))
	{
		if (*TaxiClass)
		{
			FActorSpawnParameters Params;
			Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
			return GetWorld()->SpawnActor<AActor>(*TaxiClass, SpawnLoc, SpawnRot, Params);
		}
	}
	return nullptr;
}
