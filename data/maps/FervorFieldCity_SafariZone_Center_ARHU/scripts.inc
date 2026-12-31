@ Ported from SafariZone_Center_Frlg by arhu_maps.pl; labels renamed SafariZone_Center_Frlg/SafariZone_Center_* -> FervorFieldCity_SafariZone_Center_ARHU_*
FervorFieldCity_SafariZone_Center_ARHU_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FervorFieldCity_SafariZone_Center_ARHU_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FervorFieldCity_SafariZone_Center_ARHU_OnFrame
	.byte 0

FervorFieldCity_SafariZone_Center_ARHU_OnTransition::
	setflag FLAG_HIDE_FERVOR_SAFARI_TUTORIAL_CAST
	call_if_eq VAR_FERVOR_FIELD_SAFARI_TUTORIAL_STATE, 1, FervorFieldCity_SafariZone_Center_ARHU_EventScript_ShowDemoCast
	end

FervorFieldCity_SafariZone_Center_ARHU_EventScript_ShowDemoCast::
	clearflag FLAG_HIDE_FERVOR_SAFARI_TUTORIAL_CAST
	return

FervorFieldCity_SafariZone_Center_ARHU_OnFrame::
	map_script_2 VAR_FERVOR_FIELD_SAFARI_TUTORIAL_STATE, 1, FervorFieldCity_SafariZone_Center_ARHU_EventScript_TanglewoodDemo
	.2byte 0

@ Tanglewood's catch demo, part of his speech at the Safari gate (FervorFieldCity_ARHU).
@ Before the challenge starts the group follows him in: the player arrives at (26,29) behind
@ Tanglewood (26,28). Ellis, the eager challenger from the gate (Wally's sprite),
@ stands at (25,28); Mira (24,29) and Westin (27,29) watch.
@ Ellis steps into the grass at (24,27) with Tanglewood coaching from behind him at (24,28), and meets
@ a FUECOCO (StartFervorSafariTutorialBattle: a scripted Safari battle that always ends with it fleeing).
@ Then everyone heads back to the gate, where FervorFieldCity_ARHU_EventScript_TanglewoodSpeech_AfterDemo
@ picks up. Safari mode is off the whole time, so no steps or balls are counted.
FervorFieldCity_SafariZone_Center_ARHU_EventScript_TanglewoodDemo::
	lockall
	delay 30
	msgbox FervorFieldCity_SafariZone_Center_ARHU_Text_Demo_Steps, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FERVOR_SAFARI_CENTER_ELLIS, FervorFieldCity_SafariZone_Center_ARHU_Movement_EllisIntoGrass
	waitmovement 0
	applymovement LOCALID_FERVOR_SAFARI_CENTER_TANGLEWOOD, FervorFieldCity_SafariZone_Center_ARHU_Movement_TanglewoodBehindEllis
	waitmovement 0
	applymovement LOCALID_PLAYER, FervorFieldCity_SafariZone_Center_ARHU_Movement_PlayerWatch
	applymovement LOCALID_FERVOR_SAFARI_CENTER_WESTIN, FervorFieldCity_SafariZone_Center_ARHU_Movement_WestinWatch
	waitmovement 0
	msgbox FervorFieldCity_SafariZone_Center_ARHU_Text_Demo_StayQuiet, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FERVOR_SAFARI_CENTER_ELLIS, FervorFieldCity_SafariZone_Center_ARHU_Movement_EllisLookAround
	waitmovement 0
	applymovement LOCALID_FERVOR_SAFARI_CENTER_ELLIS, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox FervorFieldCity_SafariZone_Center_ARHU_Text_Demo_ThereOne, MSGBOX_DEFAULT
	closemessage
	special StartFervorSafariTutorialBattle
	applymovement LOCALID_FERVOR_SAFARI_CENTER_ELLIS, Common_Movement_FaceDown
	waitmovement 0
	msgbox FervorFieldCity_SafariZone_Center_ARHU_Text_Demo_EllisAwMan, MSGBOX_DEFAULT
	closemessage
	msgbox FervorFieldCity_SafariZone_Center_ARHU_Text_Demo_NeverLikedCatching, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_FERVOR_SAFARI_CENTER_TANGLEWOOD, Common_Movement_FaceRight
	waitmovement 0
	msgbox FervorFieldCity_SafariZone_Center_ARHU_Text_Demo_BackToTheGate, MSGBOX_DEFAULT
	closemessage
	setvar VAR_FERVOR_FIELD_SAFARI_TUTORIAL_STATE, 2
	warp MAP_FERVOR_FIELD_CITY_ARHU, 28, 5
	waitstate
	releaseall
	end

@ (25,28) -> into the tall grass at (24,27)
FervorFieldCity_SafariZone_Center_ARHU_Movement_EllisIntoGrass:
	walk_left
	walk_up
	step_end

@ (26,28) -> (24,28), right behind Ellis
FervorFieldCity_SafariZone_Center_ARHU_Movement_TanglewoodBehindEllis:
	walk_left
	walk_left
	face_up
	step_end

@ (26,29) -> (25,28), beside Tanglewood
FervorFieldCity_SafariZone_Center_ARHU_Movement_PlayerWatch:
	walk_up
	walk_left
	face_left
	step_end

@ (27,29) -> (27,28) for a better look
FervorFieldCity_SafariZone_Center_ARHU_Movement_WestinWatch:
	walk_up
	face_left
	step_end

FervorFieldCity_SafariZone_Center_ARHU_Movement_EllisLookAround:
	delay_16
	face_left
	delay_16
	delay_16
	face_right
	delay_16
	delay_16
	face_up
	delay_16
	step_end

FervorFieldCity_SafariZone_Center_ARHU_Text_Demo_Steps::
	.string "Tanglewood: Welcome to the\n"
	.string "Safari Grounds!\p"
	.string "The staff here count every step\n"
	.string "you take. After 500, they'll call\l"
	.string "you back to the gate, partner\l"
	.string "or not.\p"
	.string "So don't dawdle… but don't rush,\n"
	.string "either. Pokémon can tell when\l"
	.string "you're in a hurry.$"

FervorFieldCity_SafariZone_Center_ARHU_Text_Demo_StayQuiet::
	.string "Tanglewood: Most Pokémon here keep\n"
	.string "to the tall grass.\p"
	.string "Go on, Ellis. Nice and quiet.\n"
	.string "I'll be right behind you.$"

FervorFieldCity_SafariZone_Center_ARHU_Text_Demo_ThereOne::
	.string "Ellis: There's one!$"

FervorFieldCity_SafariZone_Center_ARHU_Text_Demo_EllisAwMan::
	.string "Ellis: Aw, man…\n"
	.string "It got away…$"

FervorFieldCity_SafariZone_Center_ARHU_Text_Demo_NeverLikedCatching::
	.string "Tanglewood: Hah! Chin up.\p"
	.string "…Welp. I never really liked\n"
	.string "catching Pokémon anyway.$"

FervorFieldCity_SafariZone_Center_ARHU_Text_Demo_BackToTheGate::
	.string "Tanglewood: Ahem! Back to the\n"
	.string "gate, everyone!$"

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
