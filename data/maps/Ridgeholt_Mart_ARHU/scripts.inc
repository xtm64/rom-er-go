Ridgeholt_Mart_ARHU_MapScripts::
	.byte 0

Ridgeholt_Mart_ARHU_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart Ridgeholt_Mart_ARHU_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
Ridgeholt_Mart_ARHU_Pokemart:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_SUPER_REPEL
	pokemartlistend

Ridgeholt_Mart_ARHU_EventScript_Woman::
	msgbox Ridgeholt_Mart_ARHU_Text_Woman, MSGBOX_NPC
	end

Ridgeholt_Mart_ARHU_EventScript_Boy::
	msgbox Ridgeholt_Mart_ARHU_Text_Boy, MSGBOX_NPC
	end

Ridgeholt_Mart_ARHU_Text_Woman:
	.string "Everything up here comes on a mule\n"
	.string "from IKPEE VALLEY. Twice a month.\p"
	.string "With the trails blocked, it's been\n"
	.string "once. Buy what you need, not what you\l"
	.string "want. ABRAMS' rule works in here too.$"

Ridgeholt_Mart_ARHU_Text_Boy:
	.string "REVIVES, HYPER POTIONS...\p"
	.string "I'm buying one of everything and\n"
	.string "walking into that yard like a tank!$"
