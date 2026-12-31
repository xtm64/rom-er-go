IkpeeValley_ARHU_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, IkpeeValley_ARHU_OnTransition
	.byte 0

@ It rains in the valley until VICTORIA is beaten; then the gate opens and the sky clears.
IkpeeValley_ARHU_OnTransition:
	call_if_set FLAG_BADGE02_GET, IkpeeValley_ARHU_EventScript_ClearSkies
	end

IkpeeValley_ARHU_EventScript_ClearSkies::
	setweather WEATHER_SUNNY
	setvar VAR_TEMP_1, 1
	return

IkpeeValley_ARHU_EventScript_GateRanger::
	lock
	faceplayer
	msgbox IkpeeValley_ARHU_Text_GateClosed, MSGBOX_DEFAULT
	release
	end

IkpeeValley_ARHU_EventScript_GateTrigger::
	lockall
	applymovement LOCALID_IKPEE_GATE_RANGER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox IkpeeValley_ARHU_Text_GateClosed, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, IkpeeValley_ARHU_Movement_StepBack
	waitmovement 0
	releaseall
	end

IkpeeValley_ARHU_Movement_StepBack:
	walk_left
	step_end

IkpeeValley_ARHU_EventScript_Wren::
	lock
	faceplayer
	goto_if_set FLAG_BADGE02_GET, IkpeeValley_ARHU_EventScript_WrenAfter
	msgbox IkpeeValley_ARHU_Text_Wren, MSGBOX_DEFAULT
	release
	end

IkpeeValley_ARHU_EventScript_WrenAfter::
	msgbox IkpeeValley_ARHU_Text_WrenAfter, MSGBOX_DEFAULT
	release
	end

IkpeeValley_ARHU_EventScript_Growlithe::
	lock
	playmoncry SPECIES_GROWLITHE, CRY_MODE_WEAK
	waitmoncry
	msgbox IkpeeValley_ARHU_Text_Growlithe, MSGBOX_DEFAULT
	release
	end

IkpeeValley_ARHU_EventScript_TownSign::
	msgbox IkpeeValley_ARHU_Text_TownSign, MSGBOX_SIGN
	end

IkpeeValley_ARHU_EventScript_GymSign::
	msgbox IkpeeValley_ARHU_Text_GymSign, MSGBOX_SIGN
	end

IkpeeValley_ARHU_EventScript_HouseSign::
	msgbox IkpeeValley_ARHU_Text_HouseSign, MSGBOX_SIGN
	end

IkpeeValley_ARHU_Text_GateClosed:
	.string "RANGER: Sorry, the GENEVIEVE trail\n"
	.string "is closed.\p"
	.string "VICTORIA's orders. Nobody climbs\n"
	.string "until they've passed her GYM.\p"
	.string "If you want the reason, she's\n"
	.string "explaining it at the RANGER LODGE.$"

IkpeeValley_ARHU_Text_Wren:
	.string "I'm WREN. Junior ranger.\p"
	.string "This GROWLITHE's trainer told it to\n"
	.string "wait here. Said he'd be right back.\p"
	.string "That was three days ago.\p"
	.string "It won't come inside. It won't eat\n"
	.string "unless I hold the bowl.\p"
	.string "It's still watching the road.$"

IkpeeValley_ARHU_Text_WrenAfter:
	.string "GROWLITHE ate on its own today.\p"
	.string "It still watches the road...\n"
	.string "but it wags when I come back now.\p"
	.string "I think it's deciding who it waits\n"
	.string "for. That's its choice to make.$"

IkpeeValley_ARHU_Text_Growlithe:
	.string "GROWLITHE is soaked through.\n"
	.string "It doesn't take its eyes off the road.$"

IkpeeValley_ARHU_Text_TownSign:
	.string "IKPEE VALLEY\n"
	.string "Where the GENEVIEVE trail begins.$"

IkpeeValley_ARHU_Text_GymSign:
	.string "IKPEE VALLEY POKéMON GYM\n"
	.string "LEADER: VICTORIA\p"
	.string "The ranger who heals what the\n"
	.string "wild breaks.$"

IkpeeValley_ARHU_Text_HouseSign:
	.string "THE OKAFOR HOUSE$"

IkpeeValley_ARHU_EventScript_OldTimer::
	msgbox IkpeeValley_ARHU_Text_OldTimer, MSGBOX_NPC
	end

IkpeeValley_ARHU_Text_OldTimer:
	.string "Up on the peak there's a man who\n"
	.string "fells trees with one swing. ABRAMS.\p"
	.string "He hasn't come down since winter.\n"
	.string "Folks say his partner took sick.\p"
	.string "VICTORIA's been packing medicine\n"
	.string "for weeks. She'll carry it up\l"
	.string "herself, you watch.$"

IkpeeValley_ARHU_EventScript_Gentleman::
	msgbox IkpeeValley_ARHU_Text_Gentleman, MSGBOX_NPC
	end

IkpeeValley_ARHU_Text_Gentleman:
	.string "Strangers in silver jackets came\n"
	.string "through last month buying trail maps.\p"
	.string "Every map. Every copy.\p"
	.string "The rangers say they've been bolting\n"
	.string "cameras into the trees.$"

IkpeeValley_ARHU_EventScript_TrailSign::
	msgbox IkpeeValley_ARHU_Text_TrailSign, MSGBOX_SIGN
	end

IkpeeValley_ARHU_EventScript_LockedDoor::
	msgbox IkpeeValley_ARHU_Text_LockedDoor, MSGBOX_SIGN
	end

IkpeeValley_ARHU_EventScript_OldMineShaft::
	msgbox IkpeeValley_ARHU_Text_OldMineShaft, MSGBOX_SIGN
	end

IkpeeValley_ARHU_Text_TrailSign:
	.string "WEST: ROUTE 3\n"
	.string "EAST: GENEVIEVE MTN. TRAIL$"

IkpeeValley_ARHU_Text_LockedDoor:
	.string "The door is locked.$"

IkpeeValley_ARHU_Text_OldMineShaft:
	.string "An old mine shaft, boarded up\n"
	.string "from the inside.$"

