@ Ported from SafariZone_East_Frlg by arhu_maps.pl; labels renamed SafariZone_East_Frlg/SafariZone_East_* -> FervorFieldCity_SafariZone_East_ARHU_*
FervorFieldCity_SafariZone_East_ARHU_MapScripts::
	.byte 0

FervorFieldCity_SafariZone_East_ARHU_EventScript_RestHouseSign::
	msgbox FervorFieldCity_SafariZone_East_ARHU_Text_RestHouse, MSGBOX_SIGN
	end

FervorFieldCity_SafariZone_East_ARHU_EventScript_TrainerTips::
	msgbox FervorFieldCity_SafariZone_East_ARHU_Text_TimeDeclinesOnlyWhileYouWalk, MSGBOX_SIGN
	end

FervorFieldCity_SafariZone_East_ARHU_EventScript_AreaSign::
	msgbox FervorFieldCity_SafariZone_East_ARHU_Text_AreaSign, MSGBOX_SIGN
	end

FervorFieldCity_SafariZone_East_ARHU_Text_RestHouse::
	.string "REST HOUSE$"

FervorFieldCity_SafariZone_East_ARHU_Text_TimeDeclinesOnlyWhileYouWalk::
	.string "TRAINER TIPS\p"
	.string "The remaining time declines only\n"
	.string "while you walk.$"

FervorFieldCity_SafariZone_East_ARHU_Text_AreaSign::
	.string "AREA 1\n"
	.string "WEST: CENTER AREA$"

FervorFieldCity_SafariZone_East_ARHU_EventScript_DirectionsSign::
	msgbox FervorFieldCity_SafariZone_East_ARHU_Text_Directions, MSGBOX_SIGN
	end

FervorFieldCity_SafariZone_East_ARHU_Text_Directions::
	.string "NORTH: AREA 2\n"
	.string "SOUTH: CENTER AREA$"


FervorFieldCity_SafariZone_East_ARHU_EventScript_Lass::
	msgbox FervorFieldCity_SafariZone_East_ARHU_Text_Lass, MSGBOX_NPC
	end

FervorFieldCity_SafariZone_East_ARHU_Text_Lass::
	.string "I've let three Fire types walk\n"
	.string "right past me already.\p"
	.string "We only get to keep one, right?\n"
	.string "I want to feel it when I meet\l"
	.string "the right one.$"

FervorFieldCity_SafariZone_East_ARHU_EventScript_BugCatcher::
	msgbox FervorFieldCity_SafariZone_East_ARHU_Text_BugCatcher, MSGBOX_NPC
	end

FervorFieldCity_SafariZone_East_ARHU_Text_BugCatcher::
	.string "Shh! Something rustled in there!\p"
	.string "If it's a Grass type, it's mine.\n"
	.string "I saw it first!$"
