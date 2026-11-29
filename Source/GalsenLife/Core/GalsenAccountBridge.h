#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GalsenAccountBridge.generated.h"

class UGalsenGameInstance;

/**
 * Pont de migration rétrocompatible pour les 13 255+ comptes joueurs Galsen-Life v1/v2 :
 * lit et sauvegarde le format JSON historique (galsen_life_save.json / server_accounts.json)
 * afin qu'aucun joueur ne perde ses FCFA, sa tenue, ses biens ou sa progression lors du passage à UE5.
 */
UCLASS()
class GALSENLIFE_API UGalsenAccountBridge : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/** Charge une sauvegarde JSON v1/v2 (format Godot) dans l'instance de jeu UE5 */
	UFUNCTION(BlueprintCallable, Category = "Galsen|Accounts")
	static bool ImportLegacySaveJson(const FString& JsonString, UGalsenGameInstance* TargetInstance);

	/** Exporte l'état actuel UE5 vers le format JSON compatible serveur v1/v2 */
	UFUNCTION(BlueprintCallable, Category = "Galsen|Accounts")
	static FString ExportLegacySaveJson(const UGalsenGameInstance* SourceInstance);
};
