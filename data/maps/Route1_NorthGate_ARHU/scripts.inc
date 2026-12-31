@ Gate between ROUTE 2 (north door) and ROUTE 1 (south door).
@ The clerk gives directions both ways, then an evergreen tip (no flags).
Route1_NorthGate_ARHU_MapScripts::
	.byte 0

Route1_NorthGate_ARHU_EventScript_Clerk::
	lock
	faceplayer
	msgbox Route1_NorthGate_ARHU_Text_Directions, MSGBOX_DEFAULT
	msgbox Route1_NorthGate_ARHU_Text_Tip, MSGBOX_DEFAULT
	release
	end

Route1_NorthGate_ARHU_Text_Directions:
	.string "North of here is ROUTE 2.\n"
	.string "Quiet road, plenty of tall grass,\l"
	.string "and WILLOWSVILLE at the far end.\p"
	.string "South is ROUTE 1. FERVOR FIELD CITY\n"
	.string "is east of it, and the CYCLING\l"
	.string "ROAD runs off to the south.$"

Route1_NorthGate_ARHU_Text_Tip:
	.string "Here's something I tell everyone.\p"
	.string "If the grass is wearing you down,\n"
	.string "a REPEL keeps weaker POKéMON\l"
	.string "away for a good while.$"
