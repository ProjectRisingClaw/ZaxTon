// Fill out your copyright notice in the Description page of Project Settings.


#include "PCamera.h"
#include "Components/BoxComponent.h"
#include "Components/SphereComponent.h"
#include "ZaxTon/Enemies/BaseFoe.h"
#include "Camera/CameraComponent.h"

void APCamera::EndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	// qui controllo che sia uscito dal Box della Camera, un nemico
	// nel qaul caso, su di lui eseguo DeActivate
	auto OutFoe{ Cast<ABaseFoe>(OtherActor) };
	if (!OutFoe) return;

	//UE_LOG(LogTemp, Error, TEXT("Exit %s"), *OutFoe->GetName());

	if (!Cast<USphereComponent>(OtherComp)) return;

	// passando per questa funzione, il nemico
	// prima di sparire, controllera a sua volta l'overlap con la camera

	FTimerHandle DestroyTime;

	GetWorldTimerManager().SetTimer(DestroyTime, OutFoe, &ABaseFoe::CanDeactivate, 0.1f);
	//OutFoe->CanDeactivate();

}

// Sets default values
APCamera::APCamera()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
	SetRootComponent(Body);

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(Body);

	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	TriggerBox->SetupAttachment(Body);
	
	//memorizzo in una variabile il path dell'asset
	auto Path = TEXT("StaticMesh'/Game/Import/StarSparrow/Meshes/Modules/SM_Thruster.SM_Thruster'");

	// per sicurezza (ad esempio aver dato un path sbagliato) controllo con un cast
	// che il puntatore restituito sia effettivamente a StaticMesh
	auto MyMesh = Cast<UStaticMesh>(StaticLoadObject(UStaticMesh::StaticClass(),  // tipo dell'oggetto da trovare
		nullptr,                                  // riferimeto ad oggetto se serve
		Path));                                    // path dell'asset

	if (MyMesh)
	{
		Body->SetStaticMesh(MyMesh);
		// l'oggetto è soltanto il mio punto
		// di vista non deve essere visibile
		Body->SetHiddenInGame(true);
		Body->SetCastShadow(false);
	}


}

// Called when the game starts or when spawned
void APCamera::BeginPlay()
{
	Super::BeginPlay();
	TriggerBox->OnComponentEndOverlap.AddDynamic(this,&APCamera::EndOverlap);

	// in teoria la camera è il primo oggetto a muoversi nello schermo
	SetTickGroup(TG_PrePhysics);

}

// Called every frame
void APCamera::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//SetActorLocation(GetActorLocation() + FVector(100, 0, 0) * DeltaTime);
	SetActorLocation(GetActorLocation() + GetActorUpVector() * Vel * DeltaTime);

	//SetActorLocation(GetActorLocation() + GetActorForwardVector() * 50 * DeltaTime);
	//SetActorLocation(GetActorLocation() + GetActorRightVector() * Vel * DeltaTime);
}

