@ EARNEST's POKéMON FAN CLUB: the president rates the lead POKéMON's friendship, and a member
@ gives a SOOTHE BELL to a trainer whose POKéMON already loves them.
Earnest_PokemonFanClub_ARHU_MapScripts::
	.byte 0

Earnest_PokemonFanClub_ARHU_EventScript_President::
	lock
	faceplayer
	msgbox Earnest_PokemonFanClub_ARHU_Text_PresidentIntro, MSGBOX_DEFAULT
	specialvar VAR_RESULT, GetLeadMonFriendshipScore
	switch VAR_RESULT
	case FRIENDSHIP_NONE, Earnest_PokemonFanClub_ARHU_EventScript_RankDetests
	case FRIENDSHIP_1_TO_49, Earnest_PokemonFanClub_ARHU_EventScript_RankWary
	case FRIENDSHIP_50_TO_99, Earnest_PokemonFanClub_ARHU_EventScript_RankNotUsed
	case FRIENDSHIP_100_TO_149, Earnest_PokemonFanClub_ARHU_EventScript_RankGettingUsed
	case FRIENDSHIP_150_TO_199, Earnest_PokemonFanClub_ARHU_EventScript_RankLikesYou
	case FRIENDSHIP_200_TO_254, Earnest_PokemonFanClub_ARHU_EventScript_RankVeryHappy
	case FRIENDSHIP_MAX, Earnest_PokemonFanClub_ARHU_EventScript_RankAdores
	release
	end

Earnest_PokemonFanClub_ARHU_EventScript_RankDetests::
	msgbox Earnest_PokemonFanClub_ARHU_Text_RankDetests, MSGBOX_DEFAULT
	release
	end

Earnest_PokemonFanClub_ARHU_EventScript_RankWary::
	msgbox Earnest_PokemonFanClub_ARHU_Text_RankWary, MSGBOX_DEFAULT
	release
	end

Earnest_PokemonFanClub_ARHU_EventScript_RankNotUsed::
	msgbox Earnest_PokemonFanClub_ARHU_Text_RankNotUsed, MSGBOX_DEFAULT
	release
	end

Earnest_PokemonFanClub_ARHU_EventScript_RankGettingUsed::
	msgbox Earnest_PokemonFanClub_ARHU_Text_RankGettingUsed, MSGBOX_DEFAULT
	release
	end

Earnest_PokemonFanClub_ARHU_EventScript_RankLikesYou::
	msgbox Earnest_PokemonFanClub_ARHU_Text_RankLikesYou, MSGBOX_DEFAULT
	release
	end

Earnest_PokemonFanClub_ARHU_EventScript_RankVeryHappy::
	msgbox Earnest_PokemonFanClub_ARHU_Text_RankVeryHappy, MSGBOX_DEFAULT
	release
	end

Earnest_PokemonFanClub_ARHU_EventScript_RankAdores::
	msgbox Earnest_PokemonFanClub_ARHU_Text_RankAdores, MSGBOX_DEFAULT
	release
	end

Earnest_PokemonFanClub_ARHU_EventScript_SootheBellWoman::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_SOOTHE_BELL, Earnest_PokemonFanClub_ARHU_EventScript_HasSootheBell
	msgbox Earnest_PokemonFanClub_ARHU_Text_ShowMeLove, MSGBOX_DEFAULT
	specialvar VAR_RESULT, GetLeadMonFriendshipScore
	goto_if_ge VAR_RESULT, FRIENDSHIP_150_TO_199, Earnest_PokemonFanClub_ARHU_EventScript_GiveSootheBell
	release
	end

Earnest_PokemonFanClub_ARHU_EventScript_GiveSootheBell::
	playse SE_PIN
	applymovement VAR_LAST_TALKED, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox Earnest_PokemonFanClub_ARHU_Text_ItLovesYou, MSGBOX_DEFAULT
	giveitem ITEM_SOOTHE_BELL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_SOOTHE_BELL
	msgbox Earnest_PokemonFanClub_ARHU_Text_SootheBellExplain, MSGBOX_DEFAULT
	release
	end

Earnest_PokemonFanClub_ARHU_EventScript_HasSootheBell::
	msgbox Earnest_PokemonFanClub_ARHU_Text_SootheBellExplain, MSGBOX_DEFAULT
	release
	end

Earnest_PokemonFanClub_ARHU_EventScript_Twin::
	msgbox Earnest_PokemonFanClub_ARHU_Text_Twin, MSGBOX_NPC
	end

Earnest_PokemonFanClub_ARHU_EventScript_Member::
	msgbox Earnest_PokemonFanClub_ARHU_Text_Member, MSGBOX_NPC
	end

Earnest_PokemonFanClub_ARHU_EventScript_Skitty::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SKITTY, CRY_MODE_NORMAL
	msgbox Earnest_PokemonFanClub_ARHU_Text_Skitty, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Earnest_PokemonFanClub_ARHU_EventScript_Azumarill::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_AZUMARILL, CRY_MODE_NORMAL
	msgbox Earnest_PokemonFanClub_ARHU_Text_Azumarill, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Earnest_PokemonFanClub_ARHU_Text_PresidentIntro:
	.string "Welcome to the EARNEST POKéMON\n"
	.string "FAN CLUB! I'm the president.\p"
	.string "Let me see your lead POKéMON.\n"
	.string "I can tell how it feels about you.\p"
	.string "Hmm…$"

Earnest_PokemonFanClub_ARHU_Text_ShowMeLove:
	.string "Show me a POKéMON that truly loves\n"
	.string "its TRAINER, and I'll give you\l"
	.string "something special.$"

Earnest_PokemonFanClub_ARHU_Text_ItLovesYou:
	.string "Oh, look at the way it looks at you!\n"
	.string "Here, you've earned this.$"

Earnest_PokemonFanClub_ARHU_Text_SootheBellExplain:
	.string "A POKéMON holding a SOOTHE BELL\n"
	.string "grows fond of its TRAINER faster.\p"
	.string "Treat them kindly, always.$"

Earnest_PokemonFanClub_ARHU_Text_Twin:
	.string "My SKITTY sleeps on my pillow.\n"
	.string "I sleep on the floor. It's fine.$"

Earnest_PokemonFanClub_ARHU_Text_Member:
	.string "Walking with your POKéMON and\n"
	.string "winning battles together makes it\l"
	.string "like you more.\p"
	.string "Fainting does the opposite. Poor\n"
	.string "things.$"

Earnest_PokemonFanClub_ARHU_Text_Skitty:
	.string "SKITTY: Nyaa!$"

Earnest_PokemonFanClub_ARHU_Text_Azumarill:
	.string "AZUMARILL: Ruriri!$"

Earnest_PokemonFanClub_ARHU_Text_RankDetests:
	.string "It… really doesn't like you.\n"
	.string "That breaks my heart.$"

Earnest_PokemonFanClub_ARHU_Text_RankWary:
	.string "It's very wary of you.\n"
	.string "Give it time and kindness.$"

Earnest_PokemonFanClub_ARHU_Text_RankNotUsed:
	.string "It's not used to you yet.\n"
	.string "Spend more time together!$"

Earnest_PokemonFanClub_ARHU_Text_RankGettingUsed:
	.string "It's getting used to you.\n"
	.string "You two are on the right track.$"

Earnest_PokemonFanClub_ARHU_Text_RankLikesYou:
	.string "It likes you quite a lot!\n"
	.string "I can see it in its eyes.$"

Earnest_PokemonFanClub_ARHU_Text_RankVeryHappy:
	.string "It's very happy with you.\n"
	.string "It obviously likes you a whole lot.$"

Earnest_PokemonFanClub_ARHU_Text_RankAdores:
	.string "It adores you! It couldn't possibly\n"
	.string "love you any more. How wonderful!$"
