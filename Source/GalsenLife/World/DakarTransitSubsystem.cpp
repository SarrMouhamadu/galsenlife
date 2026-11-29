#include "World/DakarTransitSubsystem.h"
#include "Core/GalsenGameInstance.h"

bool UDakarTransitSubsystem::BoardTransitVehicle(EGalsenVehicleType VehicleType, int32 FareFCFA)
{
	UGalsenGameInstance* GI = Cast<UGalsenGameInstance>(GetGameInstance());
	if (!GI || !GI->SpendMoney(FareFCFA))
	{
		if (GI)
		{
			GI->OnNotify.Broadcast(FString::Printf(TEXT("L'apprenti : « C'est %d FCFA, grand ! »"), FareFCFA));
		}
		return false;
	}

	bIsRidingTransit = true;
	CurrentTransitType = VehicleType;
	GI->OnNotify.Broadcast(TEXT("Tu es à bord ! Appuie sur Action pour discuter avec les passagers ou descendre."));
	return true;
}

void UDakarTransitSubsystem::ExitTransitVehicle()
{
	bIsRidingTransit = false;
	if (UGalsenGameInstance* GI = Cast<UGalsenGameInstance>(GetGameInstance()))
	{
		GI->OnNotify.Broadcast(TEXT("« Arrêt chauffeur ! » Tu descends tranquillement."));
	}
}

FString UDakarTransitSubsystem::GetPassengerChatReply(int32 TopicIndex) const
{
	switch (TopicIndex)
	{
	case 0:
		return TEXT("Un passager : « Waalekum salaam ! Nanga def ? Teranga bu baax ci Dakar ! »");
	case 1:
		return TEXT("Le voisin : « Avec le SunuBRT et le TER Dakar, on gagne un temps fou aujourd'hui ! »");
	case 2:
		return TEXT("Un jeune : « Tu as vu les jeunes faire du foot, du basket et du mbappat sur la place ? »");
	default:
		return TEXT("L'apprenti : « Astuce : va au Marché Sandaga ou prends le TER vers le Stade Abdoulaye Wade ! »");
	}
}
