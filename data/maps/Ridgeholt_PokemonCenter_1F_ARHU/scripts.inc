Ridgeholt_PokemonCenter_1F_ARHU_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Ridgeholt_PokemonCenter_1F_ARHU_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

Ridgeholt_PokemonCenter_1F_ARHU_OnTransition:
	setrespawn HEAL_LOCATION_RIDGEHOLT
	end

Ridgeholt_PokemonCenter_1F_ARHU_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_RIDGEHOLT_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

Ridgeholt_PokemonCenter_1F_ARHU_EventScript_Gentleman::
	msgbox Ridgeholt_PokemonCenter_1F_ARHU_Text_Gentleman, MSGBOX_NPC
	end

Ridgeholt_PokemonCenter_1F_ARHU_EventScript_Man::
	msgbox Ridgeholt_PokemonCenter_1F_ARHU_Text_Man, MSGBOX_NPC
	end

Ridgeholt_PokemonCenter_1F_ARHU_Text_Gentleman:
	.string "I came up here with a team built to\n"
	.string "poison and burn. It worked on\l"
	.string "VICTORIA.\p"
	.string "ABRAMS' ZANGOOSE thanked me for it.\n"
	.string "Then it knocked my whole team flat.$"

Ridgeholt_PokemonCenter_1F_ARHU_Text_Man:
	.string "That CHANSEY of his shrinks until you\n"
	.string "can't hit it, and heals until you\l"
	.string "give up.\p"
	.string "Bring moves that never miss. Or a lot\n"
	.string "of patience.$"
