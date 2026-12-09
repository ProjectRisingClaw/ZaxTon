// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/StaticMeshComponent.h"
#include "ZaxMesh.generated.h"

/**
 * 
 */
UCLASS()
class ZAXTON_API UZaxMesh : public UStaticMeshComponent
{
	GENERATED_BODY()
	
public:

	UPROPERTY()
	uint8 mode{ 0 }; // 0 = static //1 = turn //2 = recoil


	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;


	virtual void BeginPlay() override;

};
