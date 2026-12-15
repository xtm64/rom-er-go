IkpeeValley_Mart_ARHU_MapScripts::
	.byte 0

IkpeeValley_Mart_ARHU_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart IkpeeValley_Mart_ARHU_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
IkpeeValley_Mart_ARHU_Pokemart:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_FULL_HEAL
	pokemartlistend

IkpeeValley_Mart_ARHU_EventScript_BlackBelt::
	msgbox IkpeeValley_Mart_ARHU_Text_SomeItemsOnlyAtMart, MSGBOX_NPC
	end

IkpeeValley_Mart_ARHU_EventScript_Man::
	msgbox IkpeeValley_Mart_ARHU_Text_GreatBallIsBetter, MSGBOX_NPC
	end


IkpeeValley_Mart_ARHU_Text_GreatBallIsBetter:
	.string "A GREAT BALL is better than a POKé BALL\n"
	.string "at catching POKéMON.\p"
	.string "With this, I should be able to get that\n"
	.string "elusive POKéMON…$"

IkpeeValley_Mart_ARHU_Text_SomeItemsOnlyAtMart:
	.string "We stock extra BURN HEALS and FULL\n"
	.string "HEALS for Trainers taking VICTORIA's\l"
	.string "challenge.\p"
	.string "Rangers get a discount. You don't.\n"
	.string "Sorry!$"
