WillowRanch_DayCare_ARHU_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, WillowRanch_DayCare_ARHU_OnTransition
	.byte 0

WillowRanch_DayCare_ARHU_OnTransition:
	setflag FLAG_LANDMARK_POKEMON_DAYCARE
	end

WillowRanch_DayCare_ARHU_EventScript_Keeper::
	lock
	faceplayer
	msgbox WillowRanch_DayCare_ARHU_Text_Keeper, MSGBOX_DEFAULT
	goto_if_set FLAG_WILLOW_DAYCARE_BETTY_MET, Route117_PokemonDayCare_EventScript_DaycareWoman
	release
	end

WillowRanch_DayCare_ARHU_Text_Keeper::
	.string "I'm afraid I'm just watching over\n"
	.string "the place till my wife gets back\l"
	.string "to me...\p"
	.string "BETTY would've known what to do...$"
