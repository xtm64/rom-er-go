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
	.string "My wife BETTY went back to visit\n"
	.string "her hometown for a spell.\p"
	.string "I'm afraid I'm just watching over\n"
	.string "the place till she gets back to me…\p"
	.string "BETTY would've known what to do…$"

WillowRanch_DayCare_ARHU_EventScript_RanchHand::
	msgbox WillowRanch_DayCare_ARHU_Text_RanchHand, MSGBOX_NPC
	end

WillowRanch_DayCare_ARHU_EventScript_Grandson::
	msgbox WillowRanch_DayCare_ARHU_Text_Grandson, MSGBOX_NPC
	end

WillowRanch_DayCare_ARHU_Text_RanchHand::
	.string "I help out around the ranch.\p"
	.string "Ever since BETTY left to see her\n"
	.string "family, he's been moping around.\p"
	.string "He writes her a letter every night.\n"
	.string "Never mails a single one, though.\p"
	.string "Between you and me, he can't tell\n"
	.string "an EGG from a river stone.$"

WillowRanch_DayCare_ARHU_Text_Grandson::
	.string "Grandma says her hometown has the\n"
	.string "biggest POKéMON she's ever seen.\p"
	.string "When she comes back, she promised\n"
	.string "to bring me a souvenir!\p"
	.string "Grandpa says she'll be back soon.\n"
	.string "He says that every day.$"
