#include "UI/GalsenMobileHUDWidget.h"
#include "Core/GalsenGameInstance.h"
#include "World/DakarTrafficManager.h"
#include "World/DakarTransitSubsystem.h"
#include "Kismet/GameplayStatics.h"

UGalsenGameInstance* UGalsenMobileHUDWidget::GetGalsenGI() const
{
	return Cast<UGalsenGameInstance>(GetGameInstance());
}

FText UGalsenMobileHUDWidget::GetFormattedMoneyFCFA() const
{
	const UGalsenGameInstance* GI = GetGalsenGI();
	const int32 Money = GI ? GI->MoneyFCFA : 0;
	return FText::FromString(FString::Printf(TEXT("%d FCFA"), Money));
}

float UGalsenMobileHUDWidget::GetHealthNormalized() const
{
	const UGalsenGameInstance* GI = GetGalsenGI();
	return GI ? FMath::Clamp(GI->Health / 100.0f, 0.0f, 1.0f) : 1.0f;
}

float UGalsenMobileHUDWidget::GetEnergyNormalized() const
{
	const UGalsenGameInstance* GI = GetGalsenGI();
	return GI ? FMath::Clamp(GI->Energy / 100.0f, 0.0f, 1.0f) : 1.0f;
}

int32 UGalsenMobileHUDWidget::GetWantedStars() const
{
	const UGalsenGameInstance* GI = GetGalsenGI();
	return GI ? GI->WantedStars : 0;
}

void UGalsenMobileHUDWidget::RequestTaxiToPlayer()
{
	TArray<AActor*> Managers;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ADakarTrafficManager::StaticClass(), Managers);
	if (!Managers.IsEmpty())
	{
		if (ADakarTrafficManager* TM = Cast<ADakarTrafficManager>(Managers[0]))
		{
			TM->DispatchTaxiToPlayer();
			if (UGalsenGameInstance* GI = GetGalsenGI())
			{
				GI->OnNotify.Broadcast(TEXT("🚕 Un Taxi Dakar vient d'arriver devant toi !"));
			}
		}
	}
}

void UGalsenMobileHUDWidget::TriggerPassengerChat(int32 TopicIndex)
{
	if (UGalsenGameInstance* GI = GetGalsenGI())
	{
		if (UDakarTransitSubsystem* Transit = GI->GetSubsystem<UDakarTransitSubsystem>())
		{
			GI->OnNotify.Broadcast(Transit->GetPassengerChatReply(TopicIndex));
		}
	}
}
