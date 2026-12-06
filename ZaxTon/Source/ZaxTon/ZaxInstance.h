// UZaxInstance - GameInstance custom
//
// Perche' serve per la build impacchettata:
//  - crea UZaxAssetManager (rootato sul GameInstance => mai raccolto dal GC)
//  - PRECARICA tutte le DataTable e le mesh usate via path, ancorandole con
//    UPROPERTY: da questo momento ogni actor del pool le trova gia' in memoria,
//    senza LoadObject/StaticLoadObject a runtime (che nel packaged falliscono
//    silenziosamente se l'asset non e' cookato/referenziato)


#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "ZaxInstance.generated.h"

class UZaxAssetManager;
class UDataTable;
class UStaticMesh;

UCLASS()
class ZAXTON_API UZaxInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:

    virtual void Init() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Zax")
    TObjectPtr<UZaxAssetManager> AssetManager{ nullptr };

    /* Riferimenti hard agli asset caricati all'avvio.
       Senza UPROPERTY qui, dopo l'Init il GC li distruggerebbe e nella build
       impacchettata si materializzerebbero gli "oggetti che non ci sono". */
    UPROPERTY()
    TObjectPtr<UDataTable>  EnemyTable{ nullptr };

    UPROPERTY()
    TObjectPtr<UDataTable>  EnemyBulletTable{ nullptr };

    UPROPERTY()
    TObjectPtr<UDataTable>  PlayerTable{ nullptr };

    UPROPERTY()
    TObjectPtr<UDataTable>  PlayerBulletTable{ nullptr };

    UPROPERTY()
    TObjectPtr<UStaticMesh> PowerUpMesh{ nullptr };

protected:

    void PreloadAssets();




};
