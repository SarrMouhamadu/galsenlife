#include "World/DakarStreetEventsSubsystem.h"
#include "Core/GalsenGameInstance.h"
#include "Kismet/GameplayStatics.h"

void UDakarStreetEventsSubsystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const UWorld* World = GetWorld();
	if (!World || !World->IsGameWorld())
	{
		return;
	}

	TimeUntilNextEvent -= DeltaTime;
	if (TimeUntilNextEvent <= 0.0f)
	{
		TimeUntilNextEvent = FMath::FRandRange(MinIntervalSeconds, MaxIntervalSeconds);
		TriggerRandomStreetEvent();
	}
}

void UDakarStreetEventsSubsystem::TriggerRandomStreetEvent()
{
	const UWorld* World = GetWorld();
	if (!World) { return; }

	const APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(World, 0);
	const FVector BaseLoc = PlayerPawn ? PlayerPawn->GetActorLocation() : FVector::ZeroVector;
	const float Angle = FMath::FRandRange(0.0f, 2.0f * PI);
	const FVector EventLoc = BaseLoc + FVector(FMath::Cos(Angle) * 2800.0f, FMath::Sin(Angle) * 2800.0f, 0.0f);

	const int32 Roll = FMath::RandRange(0, 3);
	EDakarStreetEventType Type = EDakarStreetEventType::PickpocketTheft;
	FString Desc;

	switch (Roll)
	{
	case 0:
		Type = EDakarStreetEventType::PickpocketTheft;
		Desc = TEXT("🚨 « Au voleur ! Sàcc bi ! » Intercepte le voleur dans la rue pour +1 000 FCFA !");
		break;
	case 1:
		Type = EDakarStreetEventType::FakhmanMugging;
		Desc = TEXT("⚠️ Agression en cours dans la ruelle ! Protège le passant !");
		break;
	case 2:
		Type = EDakarStreetEventType::PoliceNpcChase;
		Desc = TEXT("🚓 Radio Police : Poursuite en cours près du Plateau, dégagez la voie !");
		break;
	default:
		Type = EDakarStreetEventType::TiakTiakExpressDelivery;
		Desc = TEXT("🛵 Course Tiak-Tiak Express disponible ! (+1 500 FCFA)");
		break;
	}

	OnStreetEventTriggered.Broadcast(Type, EventLoc, Desc);
	if (UGalsenGameInstance* GI = Cast<UGalsenGameInstance>(World->GetGameInstance()))
	{
		GI->OnNotify.Broadcast(Desc);
	}
}

void UDakarStreetEventsSubsystem::RewardThiefCaptured()
{
	if (const UWorld* World = GetWorld())
	{
		if (UGalsenGameInstance* GI = Cast<UGalsenGameInstance>(World->GetGameInstance()))
		{
			GI->AddMoney(1000, TEXT("Voleur intercepté — Merci du quartier !"));
		}
	}
}
