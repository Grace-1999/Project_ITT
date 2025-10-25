// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/EquipmentBase.h"

// Sets default values
AEquipmentBase::AEquipmentBase()
{
	PrimaryActorTick.bCanEverTick = false;

	WeaponMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponMesh"));
	SetRootComponent(WeaponMesh);
}
