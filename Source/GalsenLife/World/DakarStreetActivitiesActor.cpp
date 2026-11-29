#include "World/DakarStreetActivitiesActor.h"
#include "Kismet/GameplayStatics.h"

ADakarStreetActivitiesActor::ADakarStreetActivitiesActor()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickInterval = 0.5f; // LOD check 2 fois par seconde (ultra léger sur iPhone)
}

void ADakarStreetActivitiesActor::BeginPlay()
{
	Super::BeginPlay();
	EnsureDefaultDynamicSpots();
}

void ADakarStreetActivitiesActor::EnsureDefaultDynamicSpots()
{
	if (!Spots.IsEmpty())
	{
		return;
	}

	const APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	const FVector BasePos = PlayerPawn ? PlayerPawn->GetActorLocation() : FVector::ZeroVector;
	const EDakarActivityType Types[4] = {
		EDakarActivityType::FootballRue,
		EDakarActivityType::Streetball,
		EDakarActivityType::Skateboarding,
		EDakarActivityType::LutteMbappat
	};

	for (int32 i = 0; i < 4; ++i)
	{
		const float Angle = i * (PI * 0.5f);
		FDakarActivitySpot Spot;
		Spot.ActivityType = Types[i];
		Spot.Location = BasePos + FVector(FMath::Cos(Angle) * 3200.0f, FMath::Sin(Angle) * 3200.0f, 0.0f);
		Spot.bDynamicFollowPlayer = true;
		Spots.Add(Spot);
	}
}

void ADakarStreetActivitiesActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	if (!PlayerPawn)
	{
		return;
	}
	const FVector PlayerPos = PlayerPawn->GetActorLocation();

	for (int32 i = 0; i < Spots.Num(); ++i)
	{
		FDakarActivitySpot& Spot = Spots[i];
		float Dist = FVector::Dist2D(Spot.Location, PlayerPos);

		if (Spot.bDynamicFollowPlayer && Dist > DynamicRecycleRadiusCm)
		{
			const float Angle = (i % 4) * (PI * 0.5f) + FMath::FRandRange(-0.35f, 0.35f);
			Spot.Location = PlayerPos + FVector(FMath::Cos(Angle) * 3800.0f, FMath::Sin(Angle) * 3800.0f, 0.0f);
			if (IsValid(Spot.SpawnedGroupActor))
			{
				Spot.SpawnedGroupActor->SetActorLocation(Spot.Location);
			}
			Dist = FVector::Dist2D(Spot.Location, PlayerPos);
		}

		const bool bShouldBeActive = (Dist <= ActiveRadiusCm);
		if (bShouldBeActive && !IsValid(Spot.SpawnedGroupActor))
		{
			if (TSubclassOf<AActor>* GroupClass = ActivityGroupClasses.Find(Spot.ActivityType))
			{
				if (*GroupClass)
				{
					FActorSpawnParameters Params;
					Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
					Spot.SpawnedGroupActor = GetWorld()->SpawnActor<AActor>(*GroupClass, Spot.Location, FRotator::ZeroRotator, Params);
				}
			}
		}

		if (IsValid(Spot.SpawnedGroupActor) && Spot.bIsActive != bShouldBeActive)
		{
			Spot.bIsActive = bShouldBeActive;
			Spot.SpawnedGroupActor->SetActorHiddenInGame(!bShouldBeActive);
			Spot.SpawnedGroupActor->SetActorTickEnabled(bShouldBeActive);
		}
	}
}
