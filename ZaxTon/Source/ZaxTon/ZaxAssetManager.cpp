// Fill out your copyright notice in the Description page of Project Settings.


#include "ZaxAssetManager.h"
#include "Engine/StreamableManager.h"
#include "Engine/DataTable.h"
#include "Engine/AssetManager.h"
#include "UObject/UObjectGlobals.h"

static UZaxAssetManager* GZaxAssetManager = nullptr;

UZaxAssetManager* UZaxAssetManager::Get()
{
    // Se il GameInstance custom non e' attivo (config diversa), crea comunque
    // un'istanza di riserva ancorata al package transiente.
    if (!GZaxAssetManager || !IsValid(GZaxAssetManager))
    {
        GZaxAssetManager = NewObject<UZaxAssetManager>(GetTransientPackage(), NAME_None, RF_Standalone);
    }
    return GZaxAssetManager;
}

void UZaxAssetManager::RegisterInstance()
{
    GZaxAssetManager = this;
}

void UZaxAssetManager::UnregisterInstance()
{
    //CachedAssets.Empty();
    if (GZaxAssetManager == this)
    {
        GZaxAssetManager = nullptr;
        // in uno shutdown pulito si potrebbe fare MarkAsGarbage(); qui basta mollare il reference globale
    }
}

/*
UObject* UZaxAssetManager::LoadAssetInternal(const FSoftObjectPath& InPath)
{
    if (!InPath.IsValid())
    {
        UE_LOG(LogTemp, Error, TEXT("[ZaxAssetManager] path non valido: %s"), *InPath.ToString());
        return nullptr;
    }

    // 1) cache locale
    if (const TObjectPtr<UObject>* Found = CachedAssets.Find(InPath))
    {
        if (IsValid(*Found)) return *Found;
    }

    UObject* Loaded = nullptr;

    // 2) prova caricamento sincrono tramite lo streamable manager.
    //    E' il percorso supportato sia in editor sia nella build impacchettata
    //    (asset dentro i .pak). LoadObject/StaticLoadObject invece nell packaged
    //    falliscono silenziosamente se l'oggetto non era gia' referenziato/cooked.
    FStreamableManager& Streamable = UAssetManager::GetStreamableManager();
    Loaded = Streamable.LoadSynchronous(InPath, false);   //bManageActiveHandle

    // 3) fallback: oggetto gia' residente (editor / asset di sistema come
    //    /Engine/BasicShapes/Sphere che non passano dal cook)
    if (!Loaded)
    {
        Loaded = InPath.ResolveObject();
    }
    if (!Loaded)
    {
        Loaded = StaticLoadObject(UObject::StaticClass(), nullptr, *InPath.ToString());
    }

    if (!Loaded)
    {
        // Errore visibile e immediato: in packaged questo e' il caso classico di
        // asset non cucinato (Directory To Cook / Always Cook mancante).
        UE_LOG(LogTemp, Error,
            TEXT("[ZaxAssetManager] IMPOSSIBILE CARICARE '%s' - verificare che la cartella sia nelle ")
            TEXT("DirectoriesToAlwaysCook e/o l'asset in AdditionalNonUFS/AlwaysCookPackages"),
            *InPath.ToString());
        return nullptr;
    }

    CachedAssets.Add(InPath, Loaded);
    return Loaded;
}
*/

UObject* UZaxAssetManager::LoadAssetInternal(const FSoftObjectPath& InPath)
{
    if (!InPath.IsValid())
    {
        UE_LOG(LogTemp, Error, TEXT("[ZaxAssetManager] path non valido: %s"), *InPath.ToString());
        return nullptr;
    }

    UObject* Loaded = nullptr;

    // 2) prova caricamento sincrono tramite lo streamable manager.
    //    E' il percorso supportato sia in editor sia nella build impacchettata
    //    (asset dentro i .pak). LoadObject/StaticLoadObject invece nell packaged
    //    falliscono silenziosamente se l'oggetto non era gia' referenziato/cooked.
    FStreamableManager& Streamable = UAssetManager::GetStreamableManager();
    Loaded = Streamable.LoadSynchronous(InPath, /*bManageActiveHandle*/ false);

    // 3) fallback: oggetto gia' residente (editor / asset di sistema come
    //    /Engine/BasicShapes/Sphere che non passano dal cook)
    if (!Loaded)
    {
        Loaded = InPath.ResolveObject();
    }
    if (!Loaded)
    {
        Loaded = StaticLoadObject(UObject::StaticClass(), nullptr, *InPath.ToString());
    }

    if (!Loaded)
    {
        // Errore visibile e immediato: in packaged questo e' il caso classico di
        // asset non cucinato (Directory To Cook / Always Cook mancante).
        UE_LOG(LogTemp, Error,
            TEXT("[ZaxAssetManager] IMPOSSIBILE CARICARE '%s' - verificare che la cartella sia nelle ")
            TEXT("DirectoriesToAlwaysCook e/o l'asset in AdditionalNonUFS/AlwaysCookPackages"),
            *InPath.ToString());
        return nullptr;
    }

    return Loaded;
}



void UZaxAssetManager::ValidateDataTables()
{
    auto CheckTable = [this](const TCHAR* TableName, const TArray<FName>& Rows, auto FindRowLambda)
        {
          //  UDataTable* DT = LoadAssetInternal(FSoftObjectPath(TableName));

            UDataTable* DT = Cast<UDataTable>(LoadAssetInternal(FSoftObjectPath(TableName)));

            if (!DT)
            {
                UE_LOG(LogTemp, Error, TEXT("[ZaxAssetManager] DataTable MISSING: %s"), TableName);
                return;
            }
            for (const FName& RowName : Rows)
            {
                if (!FindRowLambda(DT, RowName))
                {
                    UE_LOG(LogTemp, Error, TEXT("[ZaxAssetManager] riga '%s' NON TROVATA in %s"),
                        *RowName.ToString(), TableName);
                }
            }
        };

    CheckTable(UZaxAssetManager::DTEnemyPath, ZaxTables::GetEnemyRows(),
        [](UDataTable* DT, const FName& R) { return DT->FindRow<FTableRowBase>(R, TEXT("ZaxValidation"), false) != nullptr; });

    CheckTable(UZaxAssetManager::DTPlayerBulletPath, ZaxTables::GetPlayerBulletRows(),
        [](UDataTable* DT, const FName& R) { return DT->FindRow<FTableRowBase>(R, TEXT("ZaxValidation"), false) != nullptr; });

    CheckTable(UZaxAssetManager::DTEnemyBulletPath, ZaxTables::GetEnemyBulletRows(),
        [](UDataTable* DT, const FName& R) { return DT->FindRow<FTableRowBase>(R, TEXT("ZaxValidation"), false) != nullptr; });
}