Earnest_CollectorsHouse_ARHU_MapScripts::
	.byte 0

Earnest_CollectorsHouse_ARHU_EventScript_Collector::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_EARNEST_EVERSTONE, Earnest_CollectorsHouse_ARHU_EventScript_Collector_Done
	msgbox Earnest_CollectorsHouse_ARHU_Text_CollectorFirst, MSGBOX_DEFAULT
	giveitem ITEM_EVERSTONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_EARNEST_EVERSTONE
	release
	end

Earnest_CollectorsHouse_ARHU_EventScript_Collector_Done::
	msgbox Earnest_CollectorsHouse_ARHU_Text_CollectorAfter, MSGBOX_DEFAULT
	release
	end

Earnest_CollectorsHouse_ARHU_EventScript_Girl::
	msgbox Earnest_CollectorsHouse_ARHU_Text_Girl, MSGBOX_NPC
	end

Earnest_CollectorsHouse_ARHU_Text_CollectorFirst:
	.string "I collect odd little treasures\n"
	.string "from all over the country.\p"
	.string "The SAFARI rookies keep bringing\n"
	.string "me their duplicates. Here, you\l"
	.string "take this one. It never changes.$"

Earnest_CollectorsHouse_ARHU_Text_CollectorAfter:
	.string "Some things are best left exactly\n"
	.string "as they are. An EVERSTONE keeps a\l"
	.string "POKéMON from evolving.$"

Earnest_CollectorsHouse_ARHU_Text_Girl:
	.string "Grandpa's shelves are full of\n"
	.string "junk. But the shiny stones are\l"
	.string "really pretty!$"
