// Fill out your copyright notice in the Description page of Project Settings.


#include "Gun.h"

#include "Kismet/GameplayStatics.h"

// Sets default values
AGun::AGun()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	SceneRoot = CreateDefaultSubobject<USceneComponent>("SceneRoot");
	SetRootComponent(SceneRoot);

	Mesh = CreateDefaultSubobject<USkeletalMeshComponent>("Mesh");
	Mesh->SetupAttachment(SceneRoot);

	MuzzleFlashParticleSystem = CreateDefaultSubobject<UNiagaraComponent>(TEXT("MuzzleFlash"));
	MuzzleFlashParticleSystem->SetupAttachment(Mesh);
}

// Called when the game starts or when spawned
void AGun::BeginPlay()
{
	Super::BeginPlay();
	MuzzleFlashParticleSystem->Deactivate();
}

// Called every frame
void AGun::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AGun::PullTrigger()
{
	MuzzleFlashParticleSystem->Activate(true);
	if(OwnerController)
	{
		FVector ViewPointLocation;
		FRotator ViewPointRotation;
		
		OwnerController->GetPlayerViewPoint(ViewPointLocation, ViewPointRotation);

		DrawDebugCamera(GetWorld(),
			ViewPointLocation,
			ViewPointRotation,
			90.0f,
			2.0f,
			FColor::Yellow,
			true);
		FHitResult HitResult;
		FVector EndLocation = ViewPointLocation + ViewPointRotation.Vector() * MaxRange;
		FCollisionQueryParams Params;

		Params.AddIgnoredActor(this);
		Params.AddIgnoredActor(GetOwner());
		
		bool bIsHit = GetWorld()->LineTraceSingleByChannel(HitResult,
			ViewPointLocation,
			EndLocation,
			ECC_GameTraceChannel2,
			Params);

		if(bIsHit)
		{
			UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(),
				ImpactParticleSystem,
				HitResult.ImpactPoint,
				HitResult.ImpactPoint.Rotation());

			AActor* HitActor = HitResult.GetActor();

			if(HitActor)
			{
				UGameplayStatics::ApplyDamage(HitActor,
					BulletDamage,
					OwnerController,
					this,
					UDamageType::StaticClass());
			}
		}
	}
}

