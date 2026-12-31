@ Gate between WILLOW WOODS (west door) and WILLOWSVILLE (east door).
@ The clerk gives directions both ways, then an evergreen tip (no flags).
WillowWoods_EastGate_ARHU_MapScripts::
	.byte 0

WillowWoods_EastGate_ARHU_EventScript_Clerk::
	lock
	faceplayer
	msgbox WillowWoods_EastGate_ARHU_Text_Directions, MSGBOX_DEFAULT
	msgbox WillowWoods_EastGate_ARHU_Text_Tip, MSGBOX_DEFAULT
	release
	end

WillowWoods_EastGate_ARHU_Text_Directions:
	.string "East is WILLOWSVILLE.\p"
	.string "West is WILLOW WOODS. The trail\n"
	.string "winds and the grass grows thick.\p"
	.string "There are bears in there, so stay\n"
	.string "on the path. Make it through and\l"
	.string "you'll come out at WILLOW RANCH.$"

WillowWoods_EastGate_ARHU_Text_Tip:
	.string "One more thing.\p"
	.string "Plenty of bugs in those woods\n"
	.string "bite with poison. Keep a few\l"
	.string "ANTIDOTES in your BAG.$"
