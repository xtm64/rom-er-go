@ Gate between WILLOWSVILLE (north door) and ROUTE 2 (south door).
@ The clerk gives directions both ways, then an evergreen tip (no flags).
Willowsville_SouthGate_ARHU_MapScripts::
	.byte 0

Willowsville_SouthGate_ARHU_EventScript_Clerk::
	lock
	faceplayer
	msgbox Willowsville_SouthGate_ARHU_Text_Directions, MSGBOX_DEFAULT
	msgbox Willowsville_SouthGate_ARHU_Text_Tip, MSGBOX_DEFAULT
	release
	end

Willowsville_SouthGate_ARHU_Text_Directions:
	.string "North is WILLOWSVILLE. Small town,\n"
	.string "but the lab there sees its share\l"
	.string "of travelers.\p"
	.string "The road to WILLOW WOODS leaves\n"
	.string "from the west side of town.\p"
	.string "South is ROUTE 2. It'll take you\n"
	.string "back toward ROUTE 1 and\l"
	.string "FERVOR FIELD CITY.$"

Willowsville_SouthGate_ARHU_Text_Tip:
	.string "Word of advice from an old\n"
	.string "gatekeeper.\p"
	.string "Talk to everyone you meet.\n"
	.string "Folks around here know more than\l"
	.string "they let on.$"
