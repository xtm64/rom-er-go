Ridgeholt_Bunkhouse_ARHU_MapScripts::
	.byte 0

Ridgeholt_Bunkhouse_ARHU_EventScript_Sawyer::
	msgbox Ridgeholt_Bunkhouse_ARHU_Text_Sawyer, MSGBOX_NPC
	end

Ridgeholt_Bunkhouse_ARHU_EventScript_Axeman::
	lock
	faceplayer
	goto_if_set FLAG_BADGE03_GET, Ridgeholt_Bunkhouse_ARHU_EventScript_AxemanAfter
	msgbox Ridgeholt_Bunkhouse_ARHU_Text_Axeman, MSGBOX_DEFAULT
	release
	end

Ridgeholt_Bunkhouse_ARHU_EventScript_AxemanAfter::
	msgbox Ridgeholt_Bunkhouse_ARHU_Text_AxemanAfter, MSGBOX_DEFAULT
	release
	end

Ridgeholt_Bunkhouse_ARHU_Text_Sawyer:
	.string "This is the crew bunkhouse. Up at\n"
	.string "four, in the yard by five.\p"
	.string "ABRAMS is already out there when we\n"
	.string "get up. Never once beat him to it.$"

Ridgeholt_Bunkhouse_ARHU_Text_Axeman:
	.string "A tip for the yard? Walk the whole\n"
	.string "thing in your head before you cut\l"
	.string "anything.\p"
	.string "Trees don't move. Trainers do.$"

Ridgeholt_Bunkhouse_ARHU_Text_AxemanAfter:
	.string "You beat the boss? And you didn't\n"
	.string "waste a single cut?\p"
	.string "We should hire you.$"
