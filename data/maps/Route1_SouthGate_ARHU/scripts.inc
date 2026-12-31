@ Gate between ROUTE 1 (north door) and the CYCLING ROAD (south door).
@ The clerk gives directions both ways, then an evergreen tip (no flags).
Route1_SouthGate_ARHU_MapScripts::
	.byte 0

Route1_SouthGate_ARHU_EventScript_Clerk::
	lock
	faceplayer
	msgbox Route1_SouthGate_ARHU_Text_Directions, MSGBOX_DEFAULT
	msgbox Route1_SouthGate_ARHU_Text_Tip, MSGBOX_DEFAULT
	release
	end

Route1_SouthGate_ARHU_Text_Directions:
	.string "Heading north? That's ROUTE 1.\n"
	.string "Follow it east and you'll be back\n"
	.string "in FERVOR FIELD CITY.\p"
	.string "South is the CYCLING ROAD. It runs\n"
	.string "all the way to EARNEST TOWNSHIP.\p"
	.string "The college campus sits off its\n"
	.string "west side, if you're curious.$"

Route1_SouthGate_ARHU_Text_Tip:
	.string "A tip, free of charge.\p"
	.string "A worn-out POKéMON is easier\n"
	.string "to catch. One that's fast asleep\l"
	.string "is easier still.$"
