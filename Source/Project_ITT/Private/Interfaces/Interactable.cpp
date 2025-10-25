// Fill out your copyright notice in the Description page of Project Settings.


#include "Interfaces/Interactable.h"

DEFINE_LOG_CATEGORY(LogInteractable)


void IInteractable::LogConsole(const UObject* WorldContextObject, const FString& Message)
{
	if (not WorldContextObject) return;
	UE_LOG(LogInteractable, Warning, TEXT("%s : %s"), *WorldContextObject->GetName(), *Message);
}

void IInteractable::LogScreen(const UObject* WorldContextObject, const FString& Message)
{
	if (not WorldContextObject) return;

	if (GEngine)
	{
		FString LogMsg = FString::Printf(TEXT("%s : %s"), *WorldContextObject->GetName(), *Message);
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, LogMsg);
	}
}

void IInteractable::LogConsoleWithScreen(const UObject* WorldContextObject, const FString& Message)
{
	if (not WorldContextObject) return;

	UE_LOG(LogInteractable, Warning, TEXT("%s : %s"), *WorldContextObject->GetName(), *Message);
	if (GEngine)
	{
		FString LogMsg = FString::Printf(TEXT("%s : %s"), *WorldContextObject->GetName(), *Message);
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, LogMsg);
	}
}
