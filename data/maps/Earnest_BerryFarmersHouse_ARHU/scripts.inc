Earnest_BerryFarmersHouse_ARHU_MapScripts::
	.byte 0

Earnest_BerryFarmersHouse_ARHU_EventScript_Farmer::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_EARNEST_SITRUS_BERRY, Earnest_BerryFarmersHouse_ARHU_EventScript_Farmer_Done
	msgbox Earnest_BerryFarmersHouse_ARHU_Text_FarmerFirst, MSGBOX_DEFAULT
	giveitem ITEM_SITRUS_BERRY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_EARNEST_SITRUS_BERRY
	release
	end

Earnest_BerryFarmersHouse_ARHU_EventScript_Farmer_Done::
	msgbox Earnest_BerryFarmersHouse_ARHU_Text_FarmerAfter, MSGBOX_DEFAULT
	release
	end

Earnest_BerryFarmersHouse_ARHU_EventScript_Boy::
	msgbox Earnest_BerryFarmersHouse_ARHU_Text_Boy, MSGBOX_NPC
	end

Earnest_BerryFarmersHouse_ARHU_Text_FarmerFirst:
	.string "The soil around EARNEST is\n"
	.string "wonderful for BERRIES.\p"
	.string "Take a SITRUS BERRY. Plant it, or\n"
	.string "blend it into a {POKEBLOCK} at the\l"
	.string "CONTEST HALL.$"

Earnest_BerryFarmersHouse_ARHU_Text_FarmerAfter:
	.string "Water your BERRIES every day.\n"
	.string "Patience makes the sweetest\l"
	.string "{POKEBLOCK}S.$"

Earnest_BerryFarmersHouse_ARHU_Text_Boy:
	.string "Mom says berry blocks make\n"
	.string "POKéMON show off better!\p"
	.string "I just like eating the berries.$"
