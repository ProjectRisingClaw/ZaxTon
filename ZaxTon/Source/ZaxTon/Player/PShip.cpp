// Fill out your copyright notice in the Description page of Project Settings.


#include "PShip.h"
// qui includo effettivamente i dati
// della capsula
#include "Components/SphereComponent.h"
#include "EngineUtils.h" // per poter utilizzare gli iteratori
#include "PCamera.h"     // includo l'oggetto a cui passare la visuale
#include "GameFramework/PlayerInput.h" // per selezione tasti input
#include "ZaxTon/Effects/Explosion.h"
#include "PBullet.h"
#include "ZaxTon/Enemies/BaseFoe.h"
#include "ZaxTon/Enemies/EBullet.h"
#include "ZaxTon/ZaxMode.h"
#include "Kismet/GameplayStatics.h"  // libreria funzioni per il gameplay
#include "ZaxTon/Enemies/Fuel.h"
#include "ZaxTon/ZaxTon.h"


// funzione di init input
static void InitDefaultKeys()
{
	// comandi direzione avanti e indietro
	UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("MoveFW", EKeys::Gamepad_LeftY));
	UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("MoveFW", EKeys::W, 1));
	UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("MoveFW", EKeys::S, -1));
	UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("MoveFW", EKeys::Gamepad_DPad_Down , -1));
	UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("MoveFW", EKeys::Gamepad_DPad_Up,    1));

	// comandi sinistra destra
	UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("MoveRT", EKeys::Gamepad_LeftX));
	UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("MoveRT", EKeys::A, -1));
	UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("MoveRT", EKeys::D, 1));
	UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("MoveRT", EKeys::Gamepad_DPad_Left, -1));
	UPlayerInput::AddEngineDefinedAxisMapping(FInputAxisKeyMapping("MoveRT", EKeys::Gamepad_DPad_Right, 1));

	// tasto di fuoco
	UPlayerInput::AddEngineDefinedActionMapping(FInputActionKeyMapping("Fire", EKeys::LeftMouseButton));
	UPlayerInput::AddEngineDefinedActionMapping(FInputActionKeyMapping("Fire", EKeys::SpaceBar));
	UPlayerInput::AddEngineDefinedActionMapping(FInputActionKeyMapping("Fire", EKeys::Gamepad_FaceButton_Bottom));


	// tasto per l'attacco speciale (solo ad energia massima)
	UPlayerInput::AddEngineDefinedActionMapping(FInputActionKeyMapping("Special", EKeys::RightMouseButton));
	UPlayerInput::AddEngineDefinedActionMapping(FInputActionKeyMapping("Special", EKeys::LeftShift));
	UPlayerInput::AddEngineDefinedActionMapping(FInputActionKeyMapping("Special", EKeys::Gamepad_LeftTrigger));
	UPlayerInput::AddEngineDefinedActionMapping(FInputActionKeyMapping("Special", EKeys::Gamepad_RightTrigger));

	// Tasto scudo speciale
	UPlayerInput::AddEngineDefinedActionMapping(FInputActionKeyMapping("SpecialShield", EKeys::MiddleMouseButton));
	UPlayerInput::AddEngineDefinedActionMapping(FInputActionKeyMapping("Special", EKeys::Gamepad_FaceButton_Top));
}

FLinearColor APShip::GetBarColor()
{
	static float ValueHsv{ 0.f };
	static bool  Grow{ true };

	if (GetPowerPercent() >= 1.f)
	{
		float DT_plus{ GetWorld()->GetDeltaSeconds()*300 };

		if (Grow)
		{ ValueHsv < 310 ? ValueHsv += DT_plus : Grow = false; }
		else
		{ ValueHsv > 225 ? ValueHsv -= DT_plus : Grow = true;  }
		
		return FLinearColor::MakeFromHSV8(uint8(ValueHsv), 254, 254);
	}
	else return FLinearColor(0,0.2f,1.f,1.f);
}



void APShip::OverlapShield(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	//UE_LOG(LogTemp, Error, TEXT("SUCA SPECIALE"));

	if (Cast<AEBullet>(OtherActor)) {
		AEBullet* EnemyBullet{ Cast<AEBullet>(OtherActor) };

		auto Path = TEXT("/Game/DataTables/BPPlayerTable.BPPlayerTable");

		MyDT = LoadObject<UDataTable>(nullptr, Path);

		FPlayerTableRaw* MyRow{ MyDT->FindRow<FPlayerTableRaw>(FName("PlayerA"),TEXT("Context")) };

		if (MyRow) AddPower(MyRow->AddPowerShield);

		EnemyBullet->DeActivate();
	}
}

// Sets default values
APShip::APShip()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// pointer                         tipo da creare          // nome scelto
	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	SetRootComponent(Collision);

	Collision->SetCollisionProfileName(TEXT("Custom"));
	Collision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	//Collision->SetCollisionObjectType(ECC_WorldDynamic); // o quello che usi
	Collision->SetCollisionResponseToAllChannels(ECR_Ignore); // parti da zero

	// per subire un line tracing il canale corrispondente va su block
	Collision->SetCollisionResponseToChannel(ECC_PLAYER_TRACE, ECR_Block);
	// in overlap l'object type "nemico"
	Collision->SetCollisionResponseToChannel(ECC_ENEMY_OBJ, ECR_Overlap);
	// mi inserisco nella lista oggetti di tipo player
	Collision->SetCollisionObjectType(ECC_PLAYER_OBJ);

	//Collision->SetCollisionResponseToChannel(ECC_PLAYER,ECollisionResponse::ECR_Block);
	

	Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
	Body->SetupAttachment(Collision);
	Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Body->SetCollisionResponseToAllChannels(ECR_Ignore);

	auto Path = TEXT("StaticMesh'/Engine/BasicShapes/Sphere.Sphere'");

	auto MyShieldMesh = Cast<UStaticMesh>(StaticLoadObject(UStaticMesh::StaticClass(),  // tipo dell'oggetto da trovare
		nullptr,                                  // riferimeto ad oggetto se serve
		Path));

	if (MyShieldMesh) {
		ShieldMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Shield Mesh"));
		ShieldMesh->SetupAttachment(Collision);
		ShieldMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		ShieldMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
		//ShieldMesh->SetHiddenInGame(true);
		ShieldMesh->SetStaticMesh(MyShieldMesh);
		ShieldMesh->SetRelativeScale3D(FVector(4.f));
		ShieldMesh->CastShadow = false;
	}

	ShieldMesh->OnComponentBeginOverlap.AddDynamic(this, &APShip::OverlapShield);

	Path = TEXT("/Game/DataTables/BPPlayerTable.BPPlayerTable");

	MyDT = LoadObject<UDataTable>(nullptr, Path);

	FPlayerTableRaw* MyRow{ MyDT->FindRow<FPlayerTableRaw>(FName("PlayerA"),TEXT("Context")) };

	if (MyRow) {

		//UE_LOG(LogTemp, Error, TEXT("Entro nella data Table"));


		Body->SetStaticMesh(MyRow->Mesh);     // copio valore della mesh da DT
		ExplosionEffect = MyRow->ExplosionFX;
		Vel             = MyRow->Vel;
		Collision->SetSphereRadius(MyRow->CollisionRadius);
		Collision->SetHiddenInGame(!SHOW_COLLISION);
		//Body->SetStaticMesh(MyMesh);
		Body->SetRelativeScale3D(FVector(MyRow->Scale));
		Body->CastShadow = false;
		FireRate    = MyRow->FireRateMin;
		FireRateMin = MyRow->FireRateMin;
		FireRateMax = MyRow->FireRateMax;
		//ShieldMaterial = MyRow->ShieldMaterial;
		ShieldDynamic = ShieldMesh->CreateDynamicMaterialInstance(0, MyRow->ShieldMaterial);
		ShieldMesh->SetMaterial(0, ShieldDynamic);
		ShieldDynamic->SetScalarParameterValue("Opacity", OpacityShield);
	}

	//auto Path = TEXT("StaticMesh'/Game/StarSparrow/Meshes/Examples/SM_StarSparrow01.SM_StarSparrow01'"); // funziona ugualmente ma non più necessario
	//auto Path = TEXT("/Game/StarSparrow/Meshes/Examples/SM_StarSparrow01");
	//auto Path = TEXT("SM_StarSparrow01");
	// 
	// per sicurezza (ad esempio aver dato un path sbagliato) controllo con un cast
	// che il puntatore restituito sia effettivamente a StaticMesh


	//auto MyMesh = Cast<UStaticMesh>(StaticLoadObject(UStaticMesh::StaticClass(),  // tipo dell'oggetto da trovare
		//nullptr,                                  // riferimeto ad oggetto se serve
		//Path));

	

	 // recupero la DT tramite Path
	// vado a trovare la riga che mi interessa sulla DT
	

	                               // path dell'asset
	/*if (MyMesh)
	{
		Collision->SetSphereRadius(64);
		Collision->SetHiddenInGame(false); 
		Body->SetStaticMesh(MyMesh);
		Body->SetRelativeScale3D(FVector(0.2, 0.2, 0.2));
		Body->CastShadow = false;
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT(" no mesh "));
	}*/
	
	
}

// Called when the game starts or when spawned
void APShip::BeginPlay()
{
	Super::BeginPlay();

	auto Path = TEXT("/Game/DataTables/BPPlayerTable.BPPlayerTable");

	MyDT = LoadObject<UDataTable>(nullptr, Path);

	FPlayerTableRaw* MyRow{ MyDT->FindRow<FPlayerTableRaw>(FName("PlayerA"),TEXT("Context")) };
	
	if (MyRow->HUDWidgetClass)
	{
		UUserWidget* HUD = CreateWidget<UUserWidget>(GetWorld()->GetFirstPlayerController(), MyRow->HUDWidgetClass);

		if (HUD)
		{
			HUD->AddToViewport();
		}
	}

	// Verifica subito dopo
	//UE_LOG(LogTemp, Warning, TEXT("Response dopo set: %d"),
		//(int32)Collision->GetCollisionResponseToChannel(ECC_PLAYER_TRACE));
	// il fire rate messo come vaolre iniziale si intende in 
	// proiettil ial secondo. qui lo ricaloclolo come 1/ numero di proiettili
	//FireRate = 1 / FireRate;

	FireRate = 1 / FireRateMin;

	//FireRate = 1 / (FireRateMin + FireRateMax*GetPowerPercent());


	Collision->OnComponentBeginOverlap.AddDynamic(this, &APShip::ColpitoFromFOE);

	/*auto Path = TEXT("/Game/GrenadePack/Niagara/NS_ExplosionA.NS_ExplosionA");

	ExplosionEffect = Cast<UNiagaraSystem>(StaticLoadObject(UNiagaraSystem::StaticClass(),  // tipo dell'oggetto da trovare
		nullptr,           
		Path));*/ // rimosso perchè adesso caricato dalla Data Table

	MyGM = Cast<AZaxMode>(GetWorld()->GetAuthGameMode());

	// inizializzo il mio array "pool"
// creao 15 proiettili e li inserisco tra quelli disponibili per essere sparati
	for (int i = 0; i < 24; i++)
	{
		// creo istanza
		auto bull{ GetWorld()->SpawnActor<APBullet>(APBullet::StaticClass()) };
		bull->SetOwner(this); // come creo il proiettile
		// gli lascio un riferimento all'oggetto che lo ha creato
		bull->DeActivate(); // disattivo istanza
		bull->MyGM = MyGM;  // passo al bullet riferimento al game mode.
	}

	for (TActorIterator<APCamera> CamList(GetWorld()); CamList; ++CamList)
	{
		MyCamera = *CamList;

		if (MyCamera) // il primo oggetto pcam della lista, va bene dato che ne metto solo uno
		{
			// devo passare la visuale dal giocatore a questo oggetto
			auto MyController{ Cast<APlayerController>(GetController()) };
			MyController->SetViewTargetWithBlend(MyCamera, 1.f);
			// primo argomento, oggetto a cui voglio passare la visuale
			// secondo argomento, in quanto tempo
			// memorizzo la distanza iniziale in z tra spawn point della nave
			// e oggetto camera, questa distanza (salvo necessita di gameplay)
			// dovrà essere mantenuta
			CamOffset.Z = GetActorLocation().Z - MyCamera->GetActorLocation().Z;
			PosizioneZ = GetActorLocation().Z;
			return;
		}
	}
}

// Called every frame
void APShip::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (ShieldAnim) {
		if (OpacityShield < 0.8f) {
			OpacityShield += DeltaTime * 2.5f;
		}
		else {
			OpacityShield = 0.8f;
		}
	}
	else {
		if (OpacityShield > 0.f) {
			OpacityShield -= DeltaTime * 2.5f;
		}
		else {
			OpacityShield = 0.f;
		}
	}

	//UE_LOG(LogTemp, Error, TEXT("Opacity: %f"), OpacityShield);
	ShieldDynamic->SetScalarParameterValue("Opacity", OpacityShield);

	ManageMove(DeltaTime);
	ManageFire(DeltaTime);

	if (InUse.Num() <= 0) return;

	for (int i = 0; i < InUse.Num(); i++)
	{InUse[i]->UpdateLoc(DeltaTime);}
}

void APShip::ManageFire(float DeltaTime)
{
	if (bFireOn)
	{
		// FireTime parte da 0 e quando raggiunge il valore di fire rat, rilascio un proiettile e lo azzero nuovamente
		if (FireTime < FireRate) FireTime += DeltaTime;
		else
		{
			FireTime = 0;
			SpawnBullet();
		}
	}
}

void APShip::SpawnBullet()
{
	// dovendo far spawn di una classe che ha già in CPP grafica
	// e tutto il necessario, non serve avere un riferimento da BP
	// in questo caso UClass si crea con Nomeclass::StaticClass()
	FVector SpawnLocation{ GetActorLocation() + GetActorForwardVector() * 100 }; // trovo posizione spawn
	//classe  // riferimento uclass    // locazione   // rotazione di spawn
	//GetWorld()->SpawnActor<APBullet>(APBullet::StaticClass(), SpawnLocation, GetActorRotation());

	// per eseguire spawn dalla pool controllo che ci siano elementi disponibili e 
	// nel caso li attivo posizionandoli nella locazione giusta

	if (Available.Num() > 0) // se c'è almeno un elemento
	{
		auto NewBull{ Available.Pop() }; // tramite pop estraggo elemento dall'array
		NewBull->Activate(SpawnLocation, GetActorRotation()); // attivo oggetto posizionandolo
		// nella locazione desiderata
		InUse.AddUnique(NewBull); // memorizzo l'indirizzo dell'istanza nella lista "in uso"
	
	
	}

	FireRate = 1 / (FireRateMin + FireRateMax * GetPowerPercent());
}


/*
void APShip::ManageMove(float DeltaTime)
{
	FVector Position{ GetActorLocation() }; // salvo posizione attuale
	// creo vettore temporaneo utilizzando i valori 
	// catturati in input
	FVector Direction{ front,left,0 };
	Direction.Normalize(); // normalizzo il vettore portandol oa dimensione 1

	// aggiorno la posizione, seguendo il vettore combinato 
	SetActorLocation(Position + (Direction * Vel * DeltaTime), true);
}*/


void APShip::ManageMove(float DeltaTime)
{
	if (death) return;

	FVector Direction{ front,left,0 };
	Direction.Normalize(); // normalizzo il vettore portandol oa dimensione 1


	
	if (left < -0.05)
	{
		//if (MyRoll > -30) MyRoll -= 60 * DeltaTime;
		MyRoll = FMath::FInterpTo(MyRoll, -30, DeltaTime, 20);
	}
	else if (left > 0.05)
	{
		//if (MyRoll < 30) MyRoll += 60 * DeltaTime;
		MyRoll = FMath::FInterpTo(MyRoll, 30, DeltaTime, 20);
	}
	else
	{
		MyRoll = FMath::FInterpTo(MyRoll, 0, DeltaTime, 20);


	}

	FRotator Rot = GetActorRotation();
	Rot.Roll     = MyRoll;
	SetActorRotation(Rot);


	// non baso più la posizione della nave su la propria locazione 
	//+  (Direction * Vel * DeltaTime), ma utilizzo questi valori
	// per modificare lo scarto tra ca,era e nave
	
	CamOffset += (Direction * Vel * DeltaTime);
	
	// sequenza di CLAMP per impedire all'offset (ovvero la distanza tra nave e camera)
	// di superare certi range pre impostati 
	if (CamOffset.X >  YLimit) CamOffset.X =  YLimit;
	if (CamOffset.X < -YLimit) CamOffset.X = -YLimit;
	if (CamOffset.Y >  XLimit) CamOffset.Y =  XLimit;
	if (CamOffset.Y < -XLimit) CamOffset.Y = -XLimit;
	
	// la nuova locazione sarà uguale alla posizione della camera + lo
	// scarto attuale

	SetActorLocation(MyCamera->GetActorLocation() + CamOffset,true);


	//FVector Position{ GetActorLocation() }; // salvo posizione attuale
	// creo vettore temporaneo utilizzando i valori 
	// catturati in input
	

	// aggiorno la posizione, seguendo il vettore combinato 
	//SetActorLocation(Position + (Direction * Vel * DeltaTime), true);
}


// Called to bind functionality to input
void APShip::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	InitDefaultKeys(); 
	// bind di evento pressione con funzioni corrispondenti
	InputComponent->BindAxis("MoveFW", this, &APShip::MoveForward);
	InputComponent->BindAxis("MoveRT", this, &APShip::MoveRight);

	InputComponent->BindAction("Fire", EInputEvent::IE_Pressed, this, &APShip::FireBullet);
	InputComponent->BindAction("Fire", EInputEvent::IE_Released, this, &APShip::FireBulletRelease);
	//GetWorld()->SpawnActor<APBullet>(APBullet::StaticClass(),,)
	InputComponent->BindAction("Special", EInputEvent::IE_Pressed, this, &APShip::SpecialBullet);
	InputComponent->BindAction("SpecialShield", EInputEvent::IE_Pressed, this, &APShip::SpecialShield);
}


void APShip::SpecialBullet()
{
	if (PowerUp < PowerMax) return; // manca l'energia per l'attacco

	PowerUp = 0;


	/*
	auto Path = TEXT("/Game/DataTables/BPPlayerTable.BPPlayerTable");

	MyDT = LoadObject<UDataTable>(nullptr, Path);

	FPlayerTableRaw* MyRow{ MyDT->FindRow<FPlayerTableRaw>(FName("PlayerA"),TEXT("Context")) };
	*/
	/*if (MyRow) {
		FireRate = MyRow->FireRateMin;
	}*/

	FVector SpawnLocation{ GetActorLocation() + GetActorForwardVector() *20 }; // trovo posizione spawn
	//classe  // riferimento uclass    // locazione   // rotazione di spawn
	//GetWorld()->SpawnActor<APBullet>(APBullet::StaticClass(), SpawnLocation, GetActorRotation());

	// per eseguire spawn dalla pool controllo che ci siano elementi disponibili e 
	// nel caso li attivo posizionandoli nella locazione giusta

	FRotator StartRot{ GetActorRotation() };

	if (Available.Num() > 0) // se c'è almeno un elemento
	{
		//FRotator SpecificRot { StartRot +   }

		auto NewBull{ Available.Pop() }; // tramite pop estraggo elemento dall'array
		NewBull->Activate(SpawnLocation, GetActorRotation()+FRotator(60,40,0), "SpecialBullet"); // attivo oggetto posizionandolo
		// nella locazione desiderata
		InUse.AddUnique(NewBull); // memorizzo l'indirizzo dell'istanza nella lista "in uso"
	}

	if (Available.Num() > 0) // se c'è almeno un elemento
	{
		auto NewBull{ Available.Pop() }; // tramite pop estraggo elemento dall'array
		NewBull->Activate(SpawnLocation, GetActorRotation() + FRotator(60, -40, 0), "SpecialBullet"); // attivo oggetto posizionandolo
		// nella locazione desiderata
		InUse.AddUnique(NewBull); // memorizzo l'indirizzo dell'istanza nella lista "in uso"
	}

	if (Available.Num() > 0) // se c'è almeno un elemento
	{
		auto NewBull{ Available.Pop() }; // tramite pop estraggo elemento dall'array
		NewBull->Activate(SpawnLocation, GetActorRotation() + FRotator(-50, 80, 0), "SpecialBullet"); // attivo oggetto posizionandolo
		// nella locazione desiderata
		InUse.AddUnique(NewBull); // memorizzo l'indirizzo dell'istanza nella lista "in uso"
	}

	if (Available.Num() > 0) // se c'è almeno un elemento
	{
		auto NewBull{ Available.Pop() }; // tramite pop estraggo elemento dall'array
		NewBull->Activate(SpawnLocation, GetActorRotation() + FRotator(-50, -80, 0), "SpecialBullet"); // attivo oggetto posizionandolo
		// nella locazione desiderata
		InUse.AddUnique(NewBull); // memorizzo l'indirizzo dell'istanza nella lista "in uso"
	}


	if (Available.Num() > 0) // se c'è almeno un elemento
	{
		auto NewBull{ Available.Pop() }; // tramite pop estraggo elemento dall'array
		NewBull->Activate(SpawnLocation, GetActorRotation() + FRotator(0, 30, 0), "SpecialBullet"); // attivo oggetto posizionandolo
		// nella locazione desiderata
		InUse.AddUnique(NewBull); // memorizzo l'indirizzo dell'istanza nella lista "in uso"
	}

	if (Available.Num() > 0) // se c'è almeno un elemento
	{
		auto NewBull{ Available.Pop() }; // tramite pop estraggo elemento dall'array
		NewBull->Activate(SpawnLocation, GetActorRotation() + FRotator( 0, -30, 0), "SpecialBullet"); // attivo oggetto posizionandolo
		// nella locazione desiderata
		InUse.AddUnique(NewBull); // memorizzo l'indirizzo dell'istanza nella lista "in uso"
	}


	FireRate = 1 / (FireRateMin + FireRateMax * GetPowerPercent());	// Reset Fire Rate
}

void APShip::SpecialShield()
{
	//UE_LOG(LogTemp, Error, TEXT("SUCA"));

	if (PowerUp < PowerMax) return; // manca l'energia per l'attacco

	PowerUp = 0;

	ShieldMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	ShieldMesh->SetCollisionResponseToAllChannels(ECR_Block);

	ShieldAnim = true;

	GetWorld()->GetTimerManager().SetTimer(FtimerHandleShield, this, &APShip::ShielOFF, 1, false);
}

void APShip::ShielOFF()
{
	ShieldAnim = false;

	ShieldMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	ShieldMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
}



void APShip::ColpitoFromFOE(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// nel caso di hit da corpo di un nemico o proiettile
	// ricevo lo stesso danno 
	if ((Cast<ABaseFoe>(OtherActor) || Cast<AEBullet>(OtherActor)) && !DPhase)
	{ 	
		HitGeneral();
	}
	else if (Cast<AFuel>(OtherActor)) {
		AddPower(2.f);
		Cast<AFuel>(OtherActor)->DeActivate();
	}
}

void APShip::HitGeneral()
{
	// per un overlap non è necessario ma siccome il trace prende anche oggetti in "no collsion"
	// faccio in modo di uscire manualmente dalla gestione danni fin quando non ho ripristinato Query & Physics
	if (DPhase) return;

	DPhase = true;
	death = true;
	SpawnDieEffect();

	numVit--;
	SetActorLocation(FVector(MyCamera->GetActorLocation().X, MyCamera->GetActorLocation().Y, CamOffset.Z), true);
	CamOffset = FVector(0, 0, CamOffset.Z);

	//SetActorLocation(CamOffset);
	//death = true;

	//Collision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	invs = true;
	Body->SetHiddenInGame(invs);

	GetWorld()->GetTimerManager().SetTimer(FtimerHandleRespawn, this, &APShip::Respawn, 0.5);

	

}


 // questa funzione alterna visibile e non visibile per 20 volte
void APShip::Respawn()
{
	MyGM->MultiplyScore = 1;

	if (numVit > 0)
	{
		death = false;
		invs  = !invs;
		Body->SetHiddenInGame(invs);
		sec++;

		if (sec < 20) {

			GetWorld()->GetTimerManager().SetTimer(FtimerHandleRespawn, this, &APShip::Respawn, 0.1f);
		}
		else {

			//Collision->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
			DPhase = false;
			Body->SetHiddenInGame(false);
			sec = 0;
		}
	}
	else
	{ // level restart
		UGameplayStatics::OpenLevel(GetWorld(), FName("LevelTest"));

	}
}

// nelle funzioni input semplicemente memorizzo l'ultimo valore
void  APShip::MoveForward(float Input)
{
	front = Input;
}
	

void  APShip::MoveRight(float Input)
{ 
	left = Input; 	
}

void APShip::SpawnDieEffect()
{

	if (!ExplosionEffect) { UE_LOG(LogTemp, Error, TEXT("missing"));  return; }// controllo di sicurezza se non ho definito il particellare esco

	if (MyGM)
	{
		auto NewEffect{ MyGM->AvailableEffects.Pop() };
		if (!NewEffect) { return; }
		NewEffect->Activate(GetActorLocation(), FRotator(0), ExplosionEffect);
	}

}

