IkpeeValley_PokemonCenter_1F_ARHU_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, IkpeeValley_PokemonCenter_1F_ARHU_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

IkpeeValley_PokemonCenter_1F_ARHU_OnTransition:
	setrespawn HEAL_LOCATION_IKPEE_VALLEY
	end

IkpeeValley_PokemonCenter_1F_ARHU_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_IKPEE_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

IkpeeValley_PokemonCenter_1F_ARHU_EventScript_Sailor::
	msgbox IkpeeValley_PokemonCenter_1F_ARHU_Text_RaiseDifferentTypesOfPokemon, MSGBOX_NPC
	end

IkpeeValley_PokemonCenter_1F_ARHU_EventScript_Woman::
	msgbox IkpeeValley_PokemonCenter_1F_ARHU_Text_TradedMonWithFriend, MSGBOX_NPC
	end

IkpeeValley_PokemonCenter_1F_ARHU_Text_RaiseDifferentTypesOfPokemon:
	.string "VICTORIA doesn't hit hard. She doesn't\n"
	.string "have to.\p"
	.string "Burns, poison, paralysis... by turn\n"
	.string "five your whole team is limping.\p"
	.string "Pack heals. Lots of heals.$"

IkpeeValley_PokemonCenter_1F_ARHU_Text_TradedMonWithFriend:
	.string "Two kids came through before you. A\n"
	.string "girl with an EEVEE, all questions...\p"
	.string "...and a quiet boy who stared at the\n"
	.string "trail map like it owed him money.\p"
	.string "Both went up the mountain.$"
