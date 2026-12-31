Earnest_ContestFansHouse_ARHU_MapScripts::
	.byte 0

Earnest_ContestFansHouse_ARHU_EventScript_Fan::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_EARNEST_BLUE_SCARF, Earnest_ContestFansHouse_ARHU_EventScript_Fan_Done
	msgbox Earnest_ContestFansHouse_ARHU_Text_FanFirst, MSGBOX_DEFAULT
	giveitem ITEM_BLUE_SCARF
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_EARNEST_BLUE_SCARF
	release
	end

Earnest_ContestFansHouse_ARHU_EventScript_Fan_Done::
	msgbox Earnest_ContestFansHouse_ARHU_Text_FanAfter, MSGBOX_DEFAULT
	release
	end

Earnest_ContestFansHouse_ARHU_EventScript_Friend::
	msgbox Earnest_ContestFansHouse_ARHU_Text_Friend, MSGBOX_NPC
	end

Earnest_ContestFansHouse_ARHU_Text_FanFirst:
	.string "I never miss a show at the\n"
	.string "CONTEST HALL!\p"
	.string "A COOL appeal turns heads. Take this\n"
	.string "BLUE SCARF. It suits a COOL\l"
	.string "POKéMON.$"

Earnest_ContestFansHouse_ARHU_Text_FanAfter:
	.string "A scarf and a smile win half the\n"
	.string "crowd before the first move.$"

Earnest_ContestFansHouse_ARHU_Text_Friend:
	.string "Mira is my favorite performer.\p"
	.string "Her EEVEE hits every beat!$"
