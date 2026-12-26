// ZaxAssetManager - caricamento centralizzato e "cook-safe" degli asset
//
// In editor LoadObject/StaticLoadObject funzionano sempre perche' gli oggetti
// sono gia' nella UObject array. Nella build impacchettata NO:
//   1) se l'asset non e' nelle Directory To Cook -> non finisce nel .pak -> load nullo
//   2) se l'asset viene referenziato SOLO da path stringa hardcoded, il cook non
//      lo scopre tramite l'asset registry e rischia di escluderlo
//   3) i caricamenti vanno fatti via FStreamableManager (async loader), che e'
//      l'unico percorso supportato a runtime per asset dentro i pak
//
// Questo manager centralizza i path, espone le righe di DataTable effettivamente
// usate dal C++ (per aggiungerle alle Always Cook) e fa da unico punto di accesso.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "Templates/SubclassOf.h"
#include "ZaxAssetManager.generated.h"

class UGameInstance;

/* Righe di DataTablereferenziate per nome dal codice C++.
   Se rinominate una riga nella tabella, aggiungetela qui: un test in
   Development assicura che tutte queste righe vengano trovate a runtime. */
namespace ZaxTables
{
    inline const TArray<FName>& GetEnemyRows()
    {
        static const TArray<FName> Rows
        {
                TEXT("Striker"), TEXT("Eagle"), TEXT("Bomber"), TEXT("Ambush"), TEXT("Flip"), TEXT("Killer"), TEXT("Lobster")          
              //  TEXT("Ambush"),
              //  TEXT("Flip"),    TEXT("Killer")
                
                //, TEXT("Destroyer"), TEXT("XX"),
               // TEXT("YY"),      TEXT("ZZ")
        };
        return Rows;
    }

    inline const TArray<FName>& GetPlayerBulletRows()
    {
        static const TArray<FName> Rows{ TEXT("NormalBullet"), TEXT("SpecialBullet") };
        return Rows;
    }

    inline const TArray<FName>& GetEnemyBulletRows()
    {
        // qui ogni tipo di attacco nemico presente in BPEnemyBulletTable
        static const TArray<FName> Rows{ TEXT("NormalBullet") };
        return Rows;
    }
}

UCLASS()
class ZAXTON_API UZaxAssetManager : public UObject
{
    GENERATED_BODY()

   // friend class UZaxInstance;

public:

    /* Singleton: creato dal GameInstance (Init) e distrutto con esso. */
    static UZaxAssetManager* Get();

    void RegisterInstance();
    void UnregisterInstance();

    /* Carica (o restituisce dalla cache) un asset hard-loaded.
       Funziona identicamente in editor e nella build impacchettata. */
    template <typename T>
    T* LoadAsset(const TCHAR* Path)
    {
        UObject* Loaded = LoadAssetInternal(FSoftObjectPath(Path));
        return Cast<T>(Loaded);
    }

    UObject* LoadAssetInternal(const FSoftObjectPath& InPath);

    /* Verifica in fase di gioco che tutte le righe di DataTable usate dal C++
       esistano davvero (sviluppo): fallisce subito invece di spawnare "oggetti
       che non ci sono". */
    void ValidateDataTables();

    /* Classi native referenziate solo dal C++ (pool spawn). Esposte come
       UPROPERTY cosi' il ReferencesCollector le vede e i CDO vengono mantenuti. */
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Zax|Pool")
    TArray<TSubclassOf<AActor>> PoolActorClasses;

private:

    /* Cache degli asset gia' caricati (TObjectPtr => referenziati dal GC,
       quindi vivi per tutta la sessione di gioco) */
   // UPROPERTY()
   // TMap<FSoftObjectPath, TObjectPtr<UObject>> CachedAssets;

public:


    /* Percorsi degli asset usati dal gioco (unici punti definiti in C++) */
    inline static const TCHAR* DTEnemyPath = TEXT("/Game/DataTables/BPEnemyTable.BPEnemyTable");
    inline static const TCHAR* DTEnemyBulletPath = TEXT("/Game/DataTables/BPEnemyBulletTable.BPEnemyBulletTable");
    inline static const TCHAR* DTPlayerPath = TEXT("/Game/DataTables/BPPlayerTable.BPPlayerTable");
    inline static const TCHAR* DTPlayerBulletPath = TEXT("/Game/DataTables/BPPlayerBulletTable.BPPlayerBulletTable");
    inline static const TCHAR* MeshPowerUpPath = TEXT("/Game/Meshes/Items/SM_PowerUp.SM_PowerUp");



    /* Asset di sistema (non passano dal cook del progetto) */
    inline static const TCHAR* MeshShieldPath = TEXT("/Engine/BasicShapes/Sphere.Sphere");
};