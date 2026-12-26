// Fill out your copyright notice in the Description page of Project Settings.


#include "ZaxMode.h"
#include "Enemies/BaseFoe.h"
#include "Effects/Explosion.h"
#include "Enemies/Fuel.h"
#include "Player/PCamera.h"
#include "EngineUtils.h" // per iteratore
#include "ZaxTon/Enemies/EBullet.h"

/*
void AZaxMode::StartPlay()
{
	Super::StartPlay();
	UE_LOG(LogTemp, Error, TEXT("Start"));
}*/

void AZaxMode::BeginPlay()
{
	Super::BeginPlay();
	//UE_LOG(LogTemp, Error, TEXT("Begin"));

	for (TActorIterator<APCamera> CamList(GetWorld()); CamList; ++CamList)
	{
		MyCamera = *CamList;
	}


	for (int i = 0; i < 40; i++)
	{
		// creo istanza
		ABaseFoe* Enemy{ GetWorld()->SpawnActor<ABaseFoe>(ABaseFoe::StaticClass()) };
	
		if (Enemy)
		{
		 //Enemy->SetOwner(this); // come creo il proiettile
			Enemy->MyGM = this;
			// gli lascio un riferimento all'oggetto che lo ha creato
			Enemy->DeActivate(); // disattivo istanza
		
			//Available.AddUnique(Enemy);

		   // UE_LOG(LogTemp, Error, TEXT("Size %i"), Available.Num());
		}
		//Available.AddUnique(bull); // inserisco in array dei disponibili.
		AExplosion* Effect{ GetWorld()->SpawnActor<AExplosion>(AExplosion::StaticClass()) };

		if (Effect)
		{
			Effect->SetOwner(this);	
			Effect->DeActivate(); 
			//AvailableEffects.AddUnique(Effect);
		    //UE_LOG(LogTemp, Error, TEXT("Av Effects %i"), AvailableEffects.Num());
		}

		AFuel* Benzina{ GetWorld()->SpawnActor<AFuel>(AFuel::StaticClass()) };

		if (Benzina) {

			//UE_LOG(LogTemp, Display, TEXT("Ciaoo!"));

			Benzina->SetOwner(this);
			Benzina->MyGM = this;
			Benzina->DeActivate();
		}
	}

	for (int i = 0; i < 200; i++) // creo tutti i proiettili per i nemici
	{
		AEBullet* Bullet{ GetWorld()->SpawnActor<AEBullet>(AEBullet::StaticClass()) };

		if (Bullet) // se è stato creato lo disattivo inserendolo nell'array
		{
			Bullet->MyGM = this;
			Bullet->DeActivate(); // disattiva e inserisce in array dei disponibili
		}
	}
}

void AZaxMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//aggiorno posizioni per i nemici
	for (int i = 0; i < InUse.Num(); i++)
	    {
		InUse[i]->UpdateLoc(DeltaTime);
    	}

	// agiorno posizioni proiettili nemici
	for (int i = 0; i < InUseEBullet.Num(); i++)
	    {
		InUseEBullet[i]->UpdateLoc(DeltaTime);
	    }

	if (MultiplyScore > 1) 
	    {
		TimerMultiply += DeltaTime;
		if (TimerMultiply >= 0.5) MultiplyScore = 1;
	    }

}



void AZaxMode::EndPlay(const EEndPlayReason::Type Reason)
{
	auto DestroyAll = [](auto& Arr)
		{
		for (TObjectPtr<AActor> a : Arr) if (a && !a->IsPendingKillPending()) a->Destroy(); 	
		};
	

	//UE_LOG(LogTemp, Error, TEXT("CALL END PLAY"));

	DestroyAll(AvailableFuel);
	DestroyAll(InUseFuel);

	DestroyAll(Available);
	DestroyAll(InUse);

	DestroyAll(AvailableEffects);
	DestroyAll(InUseEffects);

	DestroyAll(AvailableEBullet);
	DestroyAll(InUseEBullet);

	//DestroyAll(BulletPool);  DestroyAll(EnemyBulletPool);
	//DestroyAll(FoePool);     DestroyAll(FuelPool);   DestroyAll(PowerupPool);
	// ... anche ExplosionPool / EffectPool se esistono
	//BulletPool.Reset(); /* ...reset di tutte le altre... */
	Super::EndPlay(Reason);

}