@ Roadside diner on the CYCLING ROAD, run by a retired racer's old pit crew.
Route1_CyclingRoad_Diner_ARHU_MapScripts::
	.byte 0

Route1_CyclingRoad_Diner_ARHU_EventScript_Cook::
	lock
	faceplayer
	message Route1_CyclingRoad_Diner_ARHU_Text_WhatllItBe
	waitmessage
	pokemart Route1_CyclingRoad_Diner_ARHU_Pokemart_Menu
	msgbox Route1_CyclingRoad_Diner_ARHU_Text_ComeBackHungry, MSGBOX_DEFAULT
	release
	end

	.align 2
Route1_CyclingRoad_Diner_ARHU_Pokemart_Menu:
	.2byte ITEM_FRESH_WATER
	.2byte ITEM_SODA_POP
	.2byte ITEM_LEMONADE
	.2byte ITEM_MOOMOO_MILK
	.2byte ITEM_BERRY_JUICE
	pokemartlistend

@ The retired racer has heard something new every time you sit down.
Route1_CyclingRoad_Diner_ARHU_EventScript_RetiredRacer::
	lock
	faceplayer
	msgbox Route1_CyclingRoad_Diner_ARHU_Text_RacerIntro, MSGBOX_DEFAULT
	random 4
	switch VAR_RESULT
	case 0, Route1_CyclingRoad_Diner_ARHU_EventScript_TipFarfetchd
	case 1, Route1_CyclingRoad_Diner_ARHU_EventScript_TipUrsaring
	case 2, Route1_CyclingRoad_Diner_ARHU_EventScript_TipGoomy
	goto Route1_CyclingRoad_Diner_ARHU_EventScript_TipLapras
	end

Route1_CyclingRoad_Diner_ARHU_EventScript_TipFarfetchd::
	msgbox Route1_CyclingRoad_Diner_ARHU_Text_TipFarfetchd, MSGBOX_DEFAULT
	release
	end

Route1_CyclingRoad_Diner_ARHU_EventScript_TipUrsaring::
	msgbox Route1_CyclingRoad_Diner_ARHU_Text_TipUrsaring, MSGBOX_DEFAULT
	release
	end

Route1_CyclingRoad_Diner_ARHU_EventScript_TipGoomy::
	msgbox Route1_CyclingRoad_Diner_ARHU_Text_TipGoomy, MSGBOX_DEFAULT
	release
	end

Route1_CyclingRoad_Diner_ARHU_EventScript_TipLapras::
	msgbox Route1_CyclingRoad_Diner_ARHU_Text_TipLapras, MSGBOX_DEFAULT
	release
	end

Route1_CyclingRoad_Diner_ARHU_EventScript_Cyclist::
	msgbox Route1_CyclingRoad_Diner_ARHU_Text_Cyclist, MSGBOX_NPC
	end

Route1_CyclingRoad_Diner_ARHU_EventScript_Regular::
	msgbox Route1_CyclingRoad_Diner_ARHU_Text_Regular, MSGBOX_NPC
	end

Route1_CyclingRoad_Diner_ARHU_Text_WhatllItBe:
	.string "Welcome to the PIT STOP!\n"
	.string "What'll it be, hon?$"

Route1_CyclingRoad_Diner_ARHU_Text_ComeBackHungry:
	.string "Ride safe out there!$"

Route1_CyclingRoad_Diner_ARHU_Text_RacerIntro:
	.string "I raced this road for twenty years.\n"
	.string "Now I just sit here and listen.\p"
	.string "Riders talk. Want to hear the\n"
	.string "latest?$"

Route1_CyclingRoad_Diner_ARHU_Text_TipFarfetchd:
	.string "A rider swears she saw a FARFETCH'D\n"
	.string "at WILLOW LAKE carrying a leek as\l"
	.string "big as a sword.\p"
	.string "Tough-looking thing. Not like the\n"
	.string "usual ones.$"

Route1_CyclingRoad_Diner_ARHU_Text_TipUrsaring:
	.string "Folks keep spotting little TEDDIURSA\n"
	.string "in WILLOW WOODS.\p"
	.string "Where there are cubs, there's a\n"
	.string "mama URSARING. Watch yourself.$"

Route1_CyclingRoad_Diner_ARHU_Text_TipGoomy:
	.string "The WILLOW RANCH hands found a GOOMY\n"
	.string "in the tall grass after the rain.\p"
	.string "Slimy little guy. Hard to find.$"

Route1_CyclingRoad_Diner_ARHU_Text_TipLapras:
	.string "Fishermen say a LAPRAS surfaces on\n"
	.string "WILLOW LAKE once in a blue moon.\p"
	.string "You'd need to be out on the water\n"
	.string "to ever see it.$"

Route1_CyclingRoad_Diner_ARHU_Text_Cyclist:
	.string "Forty laps of the CYCLING ROAD, then\n"
	.string "a LEMONADE. That's the routine.$"

Route1_CyclingRoad_Diner_ARHU_Text_Regular:
	.string "I don't even ride. I just come for\n"
	.string "the MOOMOO MILK.$"
