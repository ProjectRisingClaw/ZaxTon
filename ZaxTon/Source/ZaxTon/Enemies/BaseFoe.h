// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ZaxTon/Headers/DataTables.h"
#include "BaseFoe.generated.h"

class USphereComponent;
class AZaxMode;
class APCamera;
class AEBullet;


//DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFire, float, Value);


UCLASS()
class ZAXTON_API ABaseFoe : public AActor
{
	GENERATED_BODY()
	


	

	// puntatori vuoti per i componenti da aggiungere
	// un solo putatore creato non vuol dire
	// avere il componente, è solo il contenitore
	// componente static mesh
	UPROPERTY(VisibleAnyWhere)
	TObjectPtr <UStaticMeshComponent> Body{ nullptr };
	//UStaticMeshComponent* Body = nullptr;

	//UPROPERTY(VisibleAnyWhere)
	//TArray<TObjectPtr<UStaticMeshComponent>> ExtraMesh;

	UPROPERTY(VisibleAnyWhere)
	TObjectPtr <class UZaxMesh> Item{ nullptr };


	UPROPERTY(VisibleAnyWhere)
	TObjectPtr <USphereComponent> Collision{ nullptr };

	UPROPERTY(VisibleAnyWhere)
	TObjectPtr <UNiagaraSystem> ExplosionEffect;

	float Vel{ 300.f };

	// puntatore alla Data Table da cui prelevare le informazioni
	TObjectPtr <UDataTable> MyDT{ nullptr };

	// puntatore dove memorizzare un riferimento alla camera in gioco
	TObjectPtr <APCamera>   MyCamera{ nullptr };

	EWaveMode  WaveMode{ EWaveMode::EWM_Straight };

	FVector StartLocation{ 0,0,0 }; // locazione iniziale

	// variabili per calcolo rotazioni in Quat
	FQuat BaseOrientation; // memorizzo orientamento inziale 
	// della nave , per poter mantenere la direzione
	// durante il flip 

	// per salvare asse (vettore) attorno a cui
	// ruotare sfruttando i calcoli in Quat
	FVector LoopAxis;

	// angolo da cui iniziare a ruotare
	float CurrentLoopAngle;
	// angolo dove vogliamo arrivare
	float TargetLoopAngle;
	// entrambi da memorizzare subito in radianti


	// set di variabili custom da utilizzare per diversi
	// scopi a seconda del tipo di ondata
	float Customf1{ 0.f }; // ampiezza curva	
	float Customf2{ 0.f }; // vel curva
	float Customf3{ 0.f }; // utilizzo per gradi attuali
	float Customf4{ 0.f };

	float Counter{ 0.f };// una variabile da utilizzare in tutti i cicli
	// in cui si scala un valore e si esegue qualcosa quando va
	//a zero


	int8  Customi1{ 0   }; //-128 + 128
	uint8 Customui1{ 0 }; // 0 / 255

	uint8 SubState{ 0 }; // utilizzato per switch dei "sotto stati" di un singolo comportamento

	FName BulletName{ "NormalBullet" };

	bool  bCustomBool{ false };

	// Vita dei nemici
	uint8 HitPoint{ 1 };

	UPROPERTY()
	TObjectPtr <UMaterialInstance> HitMaterial{ nullptr };
	UPROPERTY()
	TObjectPtr <UMaterialInstance> StandardMaterial{ nullptr };
	UPROPERTY()
	TObjectPtr <UMaterialInstanceDynamic> HitDynamic{ nullptr };

	FTimerHandle TempTimer;

	void ResetMaterial();

	float ContLum{ 1.f };

	// memorizzo in questo pointer l'ultimo proiettile sparato
	TObjectPtr <AEBullet> LastBullet{ nullptr };

	int BaseScore;

public:	

	~ABaseFoe();

	// delegato per 
//	UPROPERTY(BlueprintAssignable, Category = "MyEvents")
//	FOnFire OnFire;


	FORCEINLINE void SetCustom3(float NewVal) { Customf3 = NewVal; };

	TObjectPtr <AZaxMode> MyGM{ nullptr };

	// Sets default values for this actor's properties
	ABaseFoe();

	void DeActivate();

	void Activate(FVector SpawnLocation, FRotator SpawnRotation, FName NewType);
	
	FORCEINLINE void SetVel(float NewVel) { Vel = NewVel; };
	
	void SpawnDieEffect();

	// funzione di controllo su uscita dalla camera
	// per risolvere bug di sincronizzazione
	void CanDeactivate();


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Caricamento cook-safe dei dati dalla DataTable (dopo il preload del GameInstance)
	virtual void PostInitializeComponents() override;



public:	
	
	bool Hitted(uint8 PlayerDamage);

	void UpdateLoc(float DeltaTime);

	void WaveStraight(float DeltaTime);

	void WaveSinus(float DeltaTime);

	void WaveWait(float DeltaTime);

	void WaveSpin(float DeltaTime);

	void FireBullet();

	void WaveBack(float DeltaTime);
};
