#include "BaseGamePlayTags.h"

namespace BaseGamePlayTags
{
	//Input Tags
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Look, "InputTag.Look")
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Move, "InputTag.Move")
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Sprint, "InputTag.Sprint")
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Jump, "InputTag.Jump")
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Dash, "InputTag.Dash")
	UE_DEFINE_GAMEPLAY_TAG(InputTag_GroundPound, "InputTag.GroundPound")
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Interact, "InputTag.Interact")
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Ping, "InputTag.Ping")
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Weapon_Zoom, "InputTag.Weapon.Zoom")
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Weapon_Collect, "InputTag.Weapon.Collect")
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Weapon_Attack, "InputTag.Weapon.Attack")
	
	//Weapon Tags
	UE_DEFINE_GAMEPLAY_TAG(Player_Weapon_None, "Player.Weapon.None")
	UE_DEFINE_GAMEPLAY_TAG(Player_Weapon_Nail, "Player.Weapon.Nail")
	UE_DEFINE_GAMEPLAY_TAG(Player_Weapon_Hammer, "Player.Weapon.Hammer")

	//Weapon Equip Tags
	UE_DEFINE_GAMEPLAY_TAG(Player_Equip_Weapon_None, "Player.Equip.Weapon.None")
	UE_DEFINE_GAMEPLAY_TAG(Player_Equip_Weapon_Nail, "Player.Equip.Weapon.Nail")
	UE_DEFINE_GAMEPLAY_TAG(Player_Equip_Weapon_Hammer, "Player.Equip.Weapon.Hammer")

	//Weapon Action Tags
	UE_DEFINE_GAMEPLAY_TAG(Player_Action_Weapon_Attack, "Player.Action.Weapon.Attack")
	UE_DEFINE_GAMEPLAY_TAG(Player_Action_Weapon_Destroy, "Player.Action.Weapon.Destroy")

	//Nail Action Tags
	UE_DEFINE_GAMEPLAY_TAG(Player_Action_Weapon_Nail_Collecting, "Player.Action.Weapon.Nail.Collecting")
	
}
