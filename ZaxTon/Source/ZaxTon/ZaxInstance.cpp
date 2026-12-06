// Fill out your copyright notice in the Description page of Project Settings.


#include "ZaxInstance.h"
#include "ZaxAssetManager.h"
#include "Engine/DataTable.h"
#include "Engine/StaticMesh.h"

void UZaxInstance::Init()
{
    Super::Init();

    // L'asset manager vive quanto il GameInstance (Outer = this => referenziato dal GC)
    AssetManager = NewObject<UZaxAssetManager>(this, NAME_None, RF_Standalone);
    AssetManager->RegisterInstance();

    PreloadAssets();

#if !UE_BUILD_SHIPPING
    // In development: segnala subito righe mancanti invece di spawnare oggetti vuoti
    if (AssetManager)
    {
        AssetManager->ValidateDataTables();
    }
#endif
}


void UZaxInstance::PreloadAssets()
{
    if (!AssetManager) return;

    EnemyTable        = AssetManager->LoadAsset<UDataTable>(UZaxAssetManager::DTEnemyPath);
    EnemyBulletTable  = AssetManager->LoadAsset<UDataTable>(UZaxAssetManager::DTEnemyBulletPath);
    PlayerTable       = AssetManager->LoadAsset<UDataTable>(UZaxAssetManager::DTPlayerPath);
    PlayerBulletTable = AssetManager->LoadAsset<UDataTable>(UZaxAssetManager::DTPlayerBulletPath);
    PowerUpMesh       = AssetManager->LoadAsset<UStaticMesh>(UZaxAssetManager::MeshPowerUpPath);

    const bool bAllLoaded = EnemyTable && EnemyBulletTable && PlayerTable && PlayerBulletTable;

    UE_LOG(LogTemp, Display, TEXT("[UZaxInstance] preload DataTable %s"),
        bAllLoaded ? TEXT("OK") : TEXT("PARZIALE - vedi errori sopra"));
}



