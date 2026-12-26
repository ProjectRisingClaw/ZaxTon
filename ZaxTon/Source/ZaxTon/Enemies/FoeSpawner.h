// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ZaxTon/Headers/Enumerators.h"
#include "FoeSpawner.generated.h"

class AZaxMode;
class USphereComponent;
class UArrowComponent;

UCLASS()
class ZAXTON_API AFoeSpawner : public AActor
{
	GENERATED_BODY()
	
	UPROPERTY(VisibleAnyWhere)
	TObjectPtr <USphereComponent> SpawnPoint{ nullptr };
	
	UPROPERTY(VisibleAnyWhere)
	TObjectPtr <UArrowComponent> Direction{ nullptr };

public:	
	// Sets default values for this actor's properties
	AFoeSpawner();

	/* Numero Di Nemici da creare  */
	UPROPERTY(EditAnyWhere, Category = "Spawn")
	int   NumFoe{ 1 };

	/* Velcoita di base di movimento */
	UPROPERTY(EditAnyWhere, Category = "Spawn")
	float Vel{ 300.f };

	/* Distanza tra un nemico e l'altro */
	UPROPERTY(EditAnyWhere, Category = "Spawn")
	float Gap{ 200.f };

	/* Eventuale sfasamento tra i nemici (in caso di sinusoidi o similari */
	UPROPERTY(EditAnyWhere, Category = "Spawn")
	float Phase{ 30.f };


	UPROPERTY(EditAnyWhere, Category = "Spawn")
	EEnemyType EnemyType{ EEnemyType::EET_Striker };


	// list ofnames for the foes (maybe I can straight use the  AssetManager Stuff
	UPROPERTY()
	//FName TipiNemici[10]{ "Striker","Eagle","Bomber","Ambush","Flip","Killer","Lobster","XX","YY","ZZ" };
	FName TipiNemici[10]{ "Striker","Eagle","Bomber","Ambush","Flip","Killer","Lobster" };

	UFUNCTION()
	void Overlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void EndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	UPROPERTY(EditAnywhere, Category = "Spawn")
	bool bBackAttack{ false };

	// 0 should be in front , 90 horizontal 
	UPROPERTY(EditAnywhere, Category = "Spawn")
	float SpawnAngle{ 0 }; 

	//UPROPERTY(EditAnywhere, Category = "Spawn")
	//bool { false };

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY()
	TObjectPtr <AZaxMode> MyGameMode;

// Called every frame
//	virtual void Tick(float DeltaTime) override;

};
