Ridgeholt_RangerOutpost_ARHU_MapScripts::
	.byte 0

Ridgeholt_RangerOutpost_ARHU_EventScript_Ranger::
	lock
	faceplayer
	goto_if_ge VAR_RIDGEHOLT_STATE, 3, Ridgeholt_RangerOutpost_ARHU_EventScript_RangerAllClear
	msgbox Ridgeholt_RangerOutpost_ARHU_Text_Ranger, MSGBOX_DEFAULT
	release
	end

Ridgeholt_RangerOutpost_ARHU_EventScript_RangerAllClear::
	msgbox Ridgeholt_RangerOutpost_ARHU_Text_RangerAllClear, MSGBOX_DEFAULT
	release
	end

Ridgeholt_RangerOutpost_ARHU_EventScript_Radio::
	msgbox Ridgeholt_RangerOutpost_ARHU_Text_Radio, MSGBOX_NPC
	end

Ridgeholt_RangerOutpost_ARHU_Text_Ranger:
	.string "RANGER OUTPOST, GENEVIEVE PEAK.\p"
	.string "Half my team is down the mountain\n"
	.string "looking for lost climbers.\p"
	.string "Every year somebody thinks the\n"
	.string "Deep Pass is just a long walk.\l"
	.string "It isn't.$"

Ridgeholt_RangerOutpost_ARHU_Text_RangerAllClear:
	.string "Everyone VICTORIA asked about is\n"
	.string "accounted for. First quiet night\l"
	.string "we've had all month.\p"
	.string "...Except for the drones.$"

Ridgeholt_RangerOutpost_ARHU_Text_Radio:
	.string "Unit four, come in. Unit four...\p"
	.string "...That's not one of ours. ORION\n"
	.string "keeps calling a unit four on our\l"
	.string "channel. Nobody ever answers.$"
