@ Gate between WILLOW RANCH (west door) and WILLOW WOODS (east door).
@ The clerk gives directions both ways, then an evergreen tip (no flags).
WillowWoods_WestGate_ARHU_MapScripts::
	.byte 0

WillowWoods_WestGate_ARHU_EventScript_Clerk::
	lock
	faceplayer
	msgbox WillowWoods_WestGate_ARHU_Text_Directions, MSGBOX_DEFAULT
	msgbox WillowWoods_WestGate_ARHU_Text_Tip, MSGBOX_DEFAULT
	release
	end

WillowWoods_WestGate_ARHU_Text_Directions:
	.string "West is WILLOW RANCH. Berry\n"
	.string "fields, a seed shop, and the\l"
	.string "DAY CARE.\p"
	.string "Keep heading north past the ranch\n"
	.string "and you'll reach WILLOW LAKE.\p"
	.string "East is WILLOW WOODS, with\n"
	.string "WILLOWSVILLE on the far side.$"

WillowWoods_WestGate_ARHU_Text_Tip:
	.string "The ranch folks swear by this.\p"
	.string "Give your POKéMON a BERRY to hold.\n"
	.string "It'll eat it on its own the\l"
	.string "moment it needs it.$"
