@ Ported from SafariZone_Center_Frlg by arhu_maps.pl; labels renamed SafariZone_Center_Frlg/SafariZone_Center_* -> FervorFieldCity_SafariZone_Center_ARHU_*
FervorFieldCity_SafariZone_Center_ARHU_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FervorFieldCity_SafariZone_Center_ARHU_OnTransition
	.byte 0

FervorFieldCity_SafariZone_Center_ARHU_OnTransition::
	end

FervorFieldCity_SafariZone_Center_ARHU_EventScript_RestHouseSign::
	msgbox FervorFieldCity_SafariZone_Center_ARHU_Text_RestHouse, MSGBOX_SIGN
	end

FervorFieldCity_SafariZone_Center_ARHU_EventScript_TrainerTips::
	msgbox FervorFieldCity_SafariZone_Center_ARHU_Text_PressStartToCheckTime, MSGBOX_SIGN
	end

FervorFieldCity_SafariZone_Center_ARHU_EventScript_AreaSign::
	msgbox FervorFieldCity_SafariZone_Center_ARHU_Text_CenterArea, MSGBOX_SIGN
	end

FervorFieldCity_SafariZone_Center_ARHU_Text_RestHouse::
	.string "REST HOUSE$"

FervorFieldCity_SafariZone_Center_ARHU_Text_PressStartToCheckTime::
	.string "TRAINER TIPS\p"
	.string "Press START to check\n"
	.string "remaining time.$"

FervorFieldCity_SafariZone_Center_ARHU_Text_CenterArea::
	.string "CENTER AREA$"

FervorFieldCity_SafariZone_Center_ARHU_EventScript_DirectionsSign::
	msgbox FervorFieldCity_SafariZone_Center_ARHU_Text_Directions, MSGBOX_SIGN
	end

FervorFieldCity_SafariZone_Center_ARHU_Text_Directions::
	.string "NORTH: AREA 2\n"
	.string "EAST: AREA 1\p"
	.string "WEST: AREA 3$"


FervorFieldCity_SafariZone_Center_ARHU_EventScript_Swimmer::
	msgbox FervorFieldCity_SafariZone_Center_ARHU_Text_Swimmer, MSGBOX_NPC
	end

@ The swimmer sits in the pond (elevation 1) and the bank is elevation 3, so a player on land
@ can't talk to the object directly. This elevation-0 sign on the swimmer's tile catches that.
FervorFieldCity_SafariZone_Center_ARHU_EventScript_SwimmerFromShore::
	lock
	applymovement LOCALID_FERVOR_SAFARI_CENTER_SWIMMER, Common_Movement_FaceDown
	waitmovement 0
	msgbox FervorFieldCity_SafariZone_Center_ARHU_Text_Swimmer, MSGBOX_DEFAULT
	release
	end

FervorFieldCity_SafariZone_Center_ARHU_Text_Swimmer::
	.string "Whoa, careful! Don't scare 'em off!\p"
	.string "The Fishing Guru lent me his\n"
	.string "Old Rod, but nothing stayed on\l"
	.string "the line long enough to meet.\p"
	.string "So I dove right in! If my Water\n"
	.string "partner is in this pond, I'll\l"
	.string "find it face to face.\p"
	.string "...So far it's all been Psyduck.\n"
	.string "Lots and lots of Psyduck.$"

FervorFieldCity_SafariZone_Center_ARHU_EventScript_Youngster::
	msgbox FervorFieldCity_SafariZone_Center_ARHU_Text_Youngster, MSGBOX_NPC
	end

FervorFieldCity_SafariZone_Center_ARHU_Text_Youngster::
	.string "Everybody sprinted straight for\n"
	.string "the tall grass.\p"
	.string "Not me. The Professor said we're\n"
	.string "here to understand them, not to\l"
	.string "chase them down.\p"
	.string "So I'm watching first. My partner\n"
	.string "will show itself.$"
