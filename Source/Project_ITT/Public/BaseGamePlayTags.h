 #pragma once

#include "NativeGameplayTags.h"

namespace BaseGamePlayTags
{
	//Input Tags
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Look)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Move)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Sprint)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Jump)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Dash)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_GroundPound)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Interact)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Ping)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Weapon_Zoom)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Weapon_Collect)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Weapon_Attack)

	//Weapon Tags
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Weapon_None)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Weapon_Nail)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Weapon_Hammer)
	
	//Weapon Equip Tags
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Equip_Weapon_None)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Equip_Weapon_Nail)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Equip_Weapon_Hammer)

	//Weapon Action Tags
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Action_Weapon_Attack)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Action_Weapon_Destroy)

	//Nail Action Tags
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Action_Weapon_Nail_Collecting)
}