@ Ported from SafariZone_West_Frlg by arhu_maps.pl; labels renamed SafariZone_West_Frlg/SafariZone_West_* -> FervorFieldCity_SafariZone_West_ARHU_*
FervorFieldCity_SafariZone_West_ARHU_MapScripts::
	.byte 0

FervorFieldCity_SafariZone_West_ARHU_EventScript_RestHouseSign::
	msgbox FervorFieldCity_SafariZone_West_ARHU_Text_RestHouse, MSGBOX_SIGN
	end

FervorFieldCity_SafariZone_West_ARHU_EventScript_LostTeethNotice::
	msgbox FervorFieldCity_SafariZone_West_ARHU_Text_PleaseFindWardensLostTeeth, MSGBOX_SIGN
	end

FervorFieldCity_SafariZone_West_ARHU_EventScript_TrainerTips::
	msgbox FervorFieldCity_SafariZone_West_ARHU_Text_SearchForSecretHouse, MSGBOX_SIGN
	end

FervorFieldCity_SafariZone_West_ARHU_EventScript_AreaSign::
	msgbox FervorFieldCity_SafariZone_West_ARHU_Text_AreaSign, MSGBOX_SIGN
	end

FervorFieldCity_SafariZone_West_ARHU_Text_RestHouse::
	.string "REST HOUSE$"

FervorFieldCity_SafariZone_West_ARHU_Text_PleaseFindWardensLostTeeth::
	.string "REQUEST NOTICE\p"
	.string "Please find the SAFARI WARDEN's\n"
	.string "lost GOLD TEETH.\l"
	.string "They're around here somewhere.\p"
	.string "Reward offered!\n"
	.string "Contact: WARDEN$"

FervorFieldCity_SafariZone_West_ARHU_Text_SearchForSecretHouse::
	.string "TRAINER TIPS\p"
	.string "Zone Exploration Campaign!\n"
	.string "The Search for the SECRET HOUSE!$"

FervorFieldCity_SafariZone_West_ARHU_Text_AreaSign::
	.string "AREA 3\n"
	.string "EAST: CENTER AREA$"

FervorFieldCity_SafariZone_West_ARHU_EventScript_DirectionsSign::
	msgbox FervorFieldCity_SafariZone_West_ARHU_Text_Directions, MSGBOX_SIGN
	end

FervorFieldCity_SafariZone_West_ARHU_Text_Directions::
	.string "NORTH: AREA 2\n"
	.string "SOUTH: CENTER AREA$"


FervorFieldCity_SafariZone_West_ARHU_EventScript_Girl::
	msgbox FervorFieldCity_SafariZone_West_ARHU_Text_Girl, MSGBOX_NPC
	end

FervorFieldCity_SafariZone_West_ARHU_Text_Girl::
	.string "I've thrown half my Poké Balls\n"
	.string "already, and they keep popping\l"
	.string "right back out!\p"
	.string "I'm saving the rest for the one\n"
	.string "I really want.$"

FervorFieldCity_SafariZone_West_ARHU_EventScript_Camper::
	msgbox FervorFieldCity_SafariZone_West_ARHU_Text_Camper, MSGBOX_NPC
	end

FervorFieldCity_SafariZone_West_ARHU_Text_Camper::
	.string "They say the shyest ones hide way\n"
	.string "out here, far from the gate.\p"
	.string "I'm not leaving until I see one!$"
