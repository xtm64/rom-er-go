Route3_ARHU_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route3_ARHU_OnTransition
	.byte 0

@ The roadblock lifts once Earnest's badge is earned (by the Gym or by the Contest Hall).
Route3_ARHU_OnTransition:
	call_if_set FLAG_BADGE01_GET, Route3_ARHU_EventScript_OpenRoad
	end

Route3_ARHU_EventScript_OpenRoad::
	setvar VAR_TEMP_0, 1
	return

Route3_ARHU_EventScript_Guard::
	lockall
	faceplayer
	msgbox Route3_ARHU_Text_NoTrainersAllowed, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Route3_ARHU_EventScript_GuardTrigger::
	lockall
	applymovement LOCALID_ROUTE3_ARHU_GUARD, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_ROUTE3_ARHU_GUARD, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox Route3_ARHU_Text_NoTrainersAllowed, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Route3_ARHU_Movement_PushPlayerBack
	waitmovement 0
	releaseall
	end

Route3_ARHU_Movement_PushPlayerBack:
	walk_left
	step_end

Route3_ARHU_EventScript_DirectionsSign::
	msgbox Route3_ARHU_Text_Directions, MSGBOX_SIGN
	end

Route3_ARHU_Text_NoTrainersAllowed:
	.string "Hold it right there, Trainer!\p"
	.string "Past here the road climbs to IKPEE\n"
	.string "VALLEY and the GENEVIEVE range.\p"
	.string "The rangers only let Trainers pass\n"
	.string "once they've earned a badge in\l"
	.string "EARNEST.$"

Route3_ARHU_Text_Directions:
	.string "EAST: IKPEE VALLEY\n"
	.string "WEST: EARNEST TOWNSHIP$"

Route3_ARHU_EventScript_Cody::
	trainerbattle_single TRAINER_ROUTE3_ARHU_CODY, Route3_ARHU_Text_CodyIntro, Route3_ARHU_Text_CodyDefeat
	msgbox Route3_ARHU_Text_CodyPost, MSGBOX_AUTOCLOSE
	end

Route3_ARHU_Text_CodyIntro:
	.string "You beat THRESH? Cool. So did I.\n"
	.string "So did half the people on this road.\p"
	.string "The badge was the easy part!$"

Route3_ARHU_Text_CodyDefeat:
	.string "Okay, okay!\n"
	.string "You're not half the people.$"

Route3_ARHU_Text_CodyPost:
	.string "Everybody got serious after THRESH.\n"
	.string "Nobody wants to be the one who stalls\lat badge one.$"

Route3_ARHU_EventScript_Tess::
	trainerbattle_single TRAINER_ROUTE3_ARHU_TESS, Route3_ARHU_Text_TessIntro, Route3_ARHU_Text_TessDefeat
	msgbox Route3_ARHU_Text_TessPost, MSGBOX_AUTOCLOSE
	end

Route3_ARHU_Text_TessIntro:
	.string "I'm training for the contest up on the\n"
	.string "GENEVIEVE peak!\p"
	.string "You look like a good warm-up!$"

Route3_ARHU_Text_TessDefeat:
	.string "That was NOT a warm-up!$"

Route3_ARHU_Text_TessPost:
	.string "The peak contest only happens when\n"
	.string "the snow melts off the pass.\p"
	.string "If I miss it, I wait a whole year.$"

Route3_ARHU_EventScript_Marcus::
	trainerbattle_single TRAINER_ROUTE3_ARHU_MARCUS, Route3_ARHU_Text_MarcusIntro, Route3_ARHU_Text_MarcusDefeat
	msgbox Route3_ARHU_Text_MarcusPost, MSGBOX_AUTOCLOSE
	end

Route3_ARHU_Text_MarcusIntro:
	.string "Thresh told me I fight angry.\n"
	.string "I've been working on it.\p"
	.string "Let's see if it shows.$"

Route3_ARHU_Text_MarcusDefeat:
	.string "Calm. I stayed calm.\n"
	.string "I still lost. Huh.$"

Route3_ARHU_Text_MarcusPost:
	.string "Two badges in Earnest last month.\n"
	.string "Now everybody's on this road at once.\lFeels like a race.$"

Route3_ARHU_EventScript_Jolene::
	trainerbattle_single TRAINER_ROUTE3_ARHU_JOLENE, Route3_ARHU_Text_JoleneIntro, Route3_ARHU_Text_JoleneDefeat
	msgbox Route3_ARHU_Text_JolenePost, MSGBOX_AUTOCLOSE
	end

Route3_ARHU_Text_JoleneIntro:
	.string "Darling, I have a contest to win\n"
	.string "and a mountain in the way.\p"
	.string "Don't scuff my SEVIPER.$"

Route3_ARHU_Text_JoleneDefeat:
	.string "Scuffed. Completely scuffed.$"

Route3_ARHU_Text_JolenePost:
	.string "VICTORIA won't let anyone climb who\n"
	.string "can't handle a burn or a poisoning.\pSo I'm carrying a whole bag of\l"
	.string "BURN HEALS. Style AND sense.$"

Route3_ARHU_EventScript_Dwight::
	trainerbattle_single TRAINER_ROUTE3_ARHU_DWIGHT, Route3_ARHU_Text_DwightIntro, Route3_ARHU_Text_DwightDefeat
	msgbox Route3_ARHU_Text_DwightPost, MSGBOX_AUTOCLOSE
	end

Route3_ARHU_Text_DwightIntro:
	.string "Shh! There's a SCYTHER in this grass.\n"
	.string "...You scared it off.\p"
	.string "Now you owe me a battle.$"

Route3_ARHU_Text_DwightDefeat:
	.string "My bugs! My beautiful bugs!$"

Route3_ARHU_Text_DwightPost:
	.string "HERACROSS and SCYTHER fight over the\n"
	.string "same trees out here.\pThe ones that win get the honey.\l"
	.string "The ones that lose get stronger.$"

Route3_ARHU_EventScript_ContestFan::
	msgbox Route3_ARHU_Text_ContestFan, MSGBOX_NPC
	end

Route3_ARHU_Text_ContestFan:
	.string "They say the stage on top of the\n"
	.string "GENEVIEVE MOUNTAINS is open to the\lsky.\pSnow on the rafters. Fog rolling\l"
	.string "under the curtain. I'd climb a\lmountain for that too.$"
