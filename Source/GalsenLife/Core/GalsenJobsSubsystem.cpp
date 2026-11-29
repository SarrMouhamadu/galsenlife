#include "Core/GalsenJobsSubsystem.h"
#include "Core/GalsenGameInstance.h"

void UGalsenJobsSubsystem::StartJob(EGalsenJobType NewJob)
{
	CurrentJob = NewJob;
	ActiveMission.Job = NewJob;
	ActiveMission.bInProgress = (NewJob != EGalsenJobType::None);

	switch (NewJob)
	{
	case EGalsenJobType::Taximan:
		ActiveMission.Title = TEXT("Course Taxi : Place de l'Indépendance → Marché Sandaga");
		ActiveMission.RewardFCFA = 1500;
		break;
	case EGalsenJobType::LivreurTiakTiak:
		ActiveMission.Title = TEXT("Livraison Tiak-Tiak : Thiéboudienne chaud Chez Adja");
		ActiveMission.RewardFCFA = 1200;
		break;
	case EGalsenJobType::VendeurCafeTouba:
		ActiveMission.Title = TEXT("Service Café Touba matinal à Petersen");
		ActiveMission.RewardFCFA = 1000;
		break;
	case EGalsenJobType::KiosqueWave:
		ActiveMission.Title = TEXT("Transactions Wave / Orange Money au kiosque");
		ActiveMission.RewardFCFA = 1800;
		break;
	case EGalsenJobType::PoliceDakar:
		ActiveMission.Title = TEXT("Patrouille Police Plateau & Médina");
		ActiveMission.RewardFCFA = 2200;
		break;
	case EGalsenJobType::SAMU:
		ActiveMission.Title = TEXT("Intervention Urgence SAMU Dakar");
		ActiveMission.RewardFCFA = 2500;
		break;
	case EGalsenJobType::LutteurLamb:
		ActiveMission.Title = TEXT("Entraînement & Combat Mbappat au Stade Iba Mar Diop");
		ActiveMission.RewardFCFA = 3000;
		break;
	default:
		ActiveMission.Title = TEXT("");
		ActiveMission.RewardFCFA = 0;
		break;
	}

	if (UGalsenGameInstance* GI = Cast<UGalsenGameInstance>(GetGameInstance()))
	{
		if (ActiveMission.bInProgress)
		{
			GI->OnNotify.Broadcast(FString::Printf(TEXT("💼 Mission démarrée : %s (+%d FCFA)"), *ActiveMission.Title, ActiveMission.RewardFCFA));
		}
	}
}

void UGalsenJobsSubsystem::CompleteActiveMission()
{
	if (!ActiveMission.bInProgress)
	{
		return;
	}
	const int32 Reward = ActiveMission.RewardFCFA;
	const FString Title = ActiveMission.Title;
	ActiveMission.bInProgress = false;

	if (UGalsenGameInstance* GI = Cast<UGalsenGameInstance>(GetGameInstance()))
	{
		GI->AddMoney(Reward, Title);
	}
}

void UGalsenJobsSubsystem::QuitJob()
{
	CurrentJob = EGalsenJobType::None;
	ActiveMission = FGalsenActiveMission();
}
